---
title: "MinCostFlow"
description: "Editorial em português de MinCostFlow, do AtCoder Library Practice Contest, problema E."
problema: https://atcoder.jp/contests/practice2/tasks/practice2_e
---

# MinCostFlow

<!-- editorial:problema -->

## Enunciado resumido

Um tabuleiro $N \times N$ tem um número $A_{i,j} \ge 0$ em cada casa. Escolha casas de modo que cada linha e cada coluna tenha no máximo $K$ escolhidas e que a soma dos números seja a maior possível. Mostre a soma e uma escolha (`X` para as escolhidas e `.` para as outras).

**Limites:** $1 \le K \le N \le 50$ e $0 \le A_{i,j} \le 10^9$. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada casa escolhida gasta uma vaga da linha e uma vaga da coluna. Que modelo tem vagas limitadas dos dois lados?

??? dica "Dica 2"

    Faça uma unidade de fluxo passar por uma linha e por uma coluna. Que aresta representa a casa?

??? dica "Dica 3"

    O algoritmo de fluxo procura o menor custo, e queremos a maior soma. O que fazer com o sinal?

## Solução

**Por que pegar sempre o maior número falha.** Com $K = 1$ e o tabuleiro

$$
\begin{pmatrix} 10 & 9 \\ 9 & 1 \end{pmatrix},
$$

o guloso pega o 10 e sobra o 1: 11. A melhor escolha são os dois 9: 18.

**O modelo.** Crie um vértice por linha e um por coluna, mais uma origem e um destino:

| Aresta | Capacidade | Custo | Significado |
|---|---:|---:|---|
| origem → linha $i$ | $K$ | 0 | até $K$ casas na linha |
| linha $i$ → coluna $j$ | 1 | $-A_{i,j}$ | escolher a casa |
| coluna $j$ → destino | $K$ | 0 | até $K$ casas na coluna |

Cada unidade de fluxo é uma casa escolhida. Com o custo **negativo**, o menor custo é a maior soma.

**Quando parar.** Repita: ache o caminho mais barato e mande uma unidade. Cada caminho tem custo maior ou igual ao do anterior. Assim que o custo deixa de ser negativo, mais casas não aumentam a soma, e paramos. Também paramos se não há mais caminho.

!!! exemplo "Exemplo: o tabuleiro $2 \times 2$ acima, com $K = 1$"

    | Passo | Caminho | Ganho | Soma |
    |---:|---|---:|---:|
    | 1 | linha 1, coluna 1 | 10 | 10 |
    | 2 | linha 2, coluna 1, linha 1, coluna 2 | $9 - 10 + 9 = 8$ | 18 |

    No segundo passo, o caminho usa a **volta** da aresta entre a linha 1 e a coluna 1: a casa com 10 é desmarcada, e as duas com 9 são marcadas.

**A escolha.** No fim, a casa $(i, j)$ foi escolhida se a aresta dela ficou sem capacidade.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N K \cdot V E}$

**Memória:** $\bigO{N^2}$

</div>

São até $N \cdot K = 2500$ caminhos, em um grafo com $V = 2N + 2$ vértices e $E = N^2 + 2N$ arestas. O fator $V E$ é o pior caso de cada busca. Na prática ela é muito mais rápida: todos os nossos testes levaram menos de 0,05 s.

## Código

```cpp title="MinCostFlow"
--8<-- "editoriais/problemas/practice2-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int` na soma, que chega a $2{,}5 \cdot 10^{12}$.

    -   Esquecer as arestas de volta. O algoritmo ficaria preso na primeira escolha.

    -   Usar Dijkstra direto com os custos negativos.

    -   Exigir exatamente $K$ casas por linha. O limite é **no máximo** $K$ (aqui, como não há números negativos, usar mais casas nunca atrapalha).

**No guia:** [Seção 9.6](../../09-fluxo-e-emparelhamento/custo-minimo.md) (fluxo de custo mínimo) e [Seção 9.8](../../09-fluxo-e-emparelhamento/modelagem.md) (modelagem com fluxo).

**Testes:** os 2 casos oficiais, 300 tabuleiros de até $4 \times 4$ contra uma DP que testa todas as escolhas e 6 tabuleiros de $50 \times 50$ (0,04 s). Um verificador conferiu os limites e a soma de cada resposta. Sem envio ao juiz.

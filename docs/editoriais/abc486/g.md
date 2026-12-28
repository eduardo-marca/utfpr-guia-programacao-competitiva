---
title: "Automaton Testing"
description: "Editorial em português de Automaton Testing, do AtCoder Beginner Contest 486."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Automaton Testing

<!-- editorial:abc486/g -->

## Enunciado resumido

Um grafo dirigido tem $N$ vértices. De cada vértice $i$ saem duas arestas: a de letra `a` vai para $A_i$ e a de letra `b` vai para $B_i$. Uma string de letras `a` e `b` descreve um passeio que começa no vértice $1$ e segue, a cada letra, a aresta correspondente.

Ache o menor tamanho de uma string que passa por **todas as $2N$ arestas** pelo menos uma vez, ou imprima $-1$ se não existir. São $T$ casos de teste por entrada.

**Limites:** $1 \le T, N \le 2000$, com soma dos $N$ até $2000$; $1 \le A_i, B_i \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se fosse possível passar por cada aresta exatamente uma vez, que tipo de passeio seria esse? Que condição ele impõe aos graus?

??? dica "Dica 2"

    Quando a condição falha, algumas arestas têm de ser repetidas. Imagine que repetir é criar uma cópia da aresta. Quais cópias consertam os graus?

??? dica "Dica 3"

    Chegadas sobrando em um vértice precisam virar saídas sobrando em outro. Isso é um transporte, com custo $1$ por aresta usada.

## Solução

As letras não importam: de cada vértice podemos seguir qualquer uma das duas arestas. Queremos o menor passeio, a partir do vértice $1$, que cobre todas as arestas. É uma versão dirigida do *problema do carteiro chinês*, com o final livre.

**Passo 1: do passeio às cópias.** Seja $x_e \ge 1$ o número de vezes que o passeio usa a aresta $e$. O tamanho dele é $\sum x_e$. Se trocarmos cada aresta por $x_e$ cópias, o passeio vira um **caminho euleriano**: usa cada cópia uma vez. Então basta escolher os $x_e$ de menor soma para os quais existe um caminho euleriano que começa em $1$.

**Passo 2: a condição dos graus.** Um caminho euleriano de $1$ até $t$ existe quando:

-   em cada vértice, as chegadas são iguais às saídas, se contarmos o começo do passeio como uma chegada extra em $1$ e o fim como uma saída extra em $t$;

-   as arestas formam um grafo conexo.

Todo vértice tem arestas de saída, então todos precisam ser visitados. Se algum não é alcançável a partir de $1$, a resposta é $-1$. Se todos são, o grafo é conexo, e só falta acertar os graus.

**Passo 3: o fluxo.** Comece com $x_e = 1$ em todas as arestas. Como de cada vértice saem duas, a diferença é

$$
\mathit{sobra}[v] = (\text{arestas que chegam em } v) - 2 + [v = 1].
$$

Se $\mathit{sobra}[v] > 0$, o passeio chega a $v$ mais vezes do que sai, e precisa sair mais $\mathit{sobra}[v]$ vezes por arestas repetidas. Se é negativa, precisa chegar mais vezes. Cada repetição da aresta $v \to w$ leva uma unidade de sobra de $v$ para $w$ e custa $1$. É um fluxo de custo mínimo:

-   da fonte para $v$, com capacidade $\mathit{sobra}[v]$ e custo $0$, quando ela é positiva;

-   de $v$ para o sumidouro, com capacidade $-\mathit{sobra}[v]$ e custo $0$, quando ela é negativa;

-   cada aresta do grafo, com capacidade infinita e custo $1$;

-   de todo $v$ para um vértice *fim*, com custo $0$, e de *fim* para o sumidouro com capacidade $1$: o passeio termina em um único vértice, à nossa escolha.

A soma das sobras é $2N - 2N + 1 = 1$, e essa unidade a mais é a que vai para *fim*. Se o fluxo máximo escoa todas as sobras positivas, a resposta é $2N$ mais o custo mínimo. Se não escoa, nenhuma escolha de repetições equilibra os graus, e a resposta é $-1$.

**Não é preciso achar as componentes fortemente conexas.** Um grafo em que o passeio teria de voltar de uma componente para outra já é recusado pelo fluxo: a sobra fica presa, sem caminho até onde ela falta.

**Por que a ideia ingênua falha.** Uma busca em largura precisaria lembrar quais arestas já foram usadas. São $N \cdot 2^{2N}$ estados, o que só serve para conferir casos com $N$ até uns $5$. O fluxo funciona porque esquece a ordem do passeio e guarda só *quantas vezes* cada aresta é usada. O teorema de Euler garante que a ordem existe.

!!! exemplo "Exemplo: terceiro caso do enunciado"

    $N = 2$, com $1 \to 2$, $1 \to 1$ e duas arestas $2 \to 1$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc486/g-1.svg){ .diagrama }
    </figure>

    Em destaque, a única aresta que precisa ser repetida.

    Das duas unidades que sobram no vértice $1$, uma vai para o vértice $2$ pela aresta `a`, com custo $1$. A outra vai para *fim*: o passeio termina no próprio $1$. A resposta é $4 + 1 = 5$. Uma string possível é `baaab`, que faz $1 \to 1 \to 2 \to 1 \to 2 \to 1$ e usa duas vezes a aresta `a` do vértice $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2 \log N}$

**Memória:** $\bigO{N}$

</div>

O fluxo total é menor que $2N$, e cada Dijkstra percorre um grafo com $\bigO{N}$ arestas.

## Código

```cpp title="Automaton Testing"
--8<-- "editoriais/abc486/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Obrigar o passeio a voltar para o vértice $1$. Com $N = 2$, $A = (1, 2)$ e $B = (2, 2)$, não dá para voltar, mas a resposta é $4$, com a string `abab`.

    -   Esquecer a chegada extra no vértice $1$. As sobras passam a somar $0$, e o fluxo resolve o problema do passeio fechado.

    -   Não testar se todos os vértices são alcançáveis. O fluxo sozinho não percebe um ciclo isolado, com os graus já equilibrados.

    -   Dar capacidade $1$ às arestas do grafo. A mesma aresta pode ser repetida muitas vezes.

**No guia:** [Seção 9.8.2](../../09-fluxo-e-emparelhamento/modelagem.md#carteiro) (problema do carteiro chinês), [Seção 7.10](../../07-grafos/euler.md) (condição dos graus) e [Seção 9.6](../../09-fluxo-e-emparelhamento/custo-minimo.md) (o algoritmo usado aqui). Para outras construções parecidas, [Seção 9.8](../../09-fluxo-e-emparelhamento/modelagem.md).

**Testes:** o exemplo oficial (3 casos), 5000 casos aleatórios com $N \le 5$ contra a busca em largura com o conjunto de arestas usadas, um caso com $N = 2000$ de resposta conhecida e dois aleatórios do mesmo tamanho. Sem envio ao juiz.

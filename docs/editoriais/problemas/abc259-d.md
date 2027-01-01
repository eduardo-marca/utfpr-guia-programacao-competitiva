---
title: "Circumferences"
description: "Editorial em português de Circumferences, do AtCoder Beginner Contest 259, problema D."
problema: https://atcoder.jp/contests/abc259/tasks/abc259_d
---

# Circumferences

<!-- editorial:problema -->

## Enunciado resumido

São dadas $N$ circunferências e dois pontos, $S$ e $T$, cada um sobre pelo menos uma delas. É possível ir de $S$ a $T$ andando só sobre as circunferências?

**Limites:** $1 \le N \le 3000$, coordenadas de $-10^9$ a $10^9$ e raios de 1 a $10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Não é preciso saber os pontos por onde passar. Basta saber de quais circunferências se pode mudar para quais.

??? dica "Dica 2"

    Quando duas circunferências têm um ponto em comum? E quando uma está dentro da outra?

??? dica "Dica 3"

    Como comparar distâncias sem calcular raiz quadrada?

## Solução

**O grafo.** Sobre uma circunferência, dá para chegar a qualquer ponto dela. O que importa é em quais é possível passar de uma para outra. Cada circunferência é um vértice, e há uma aresta entre duas que têm um ponto em comum.

A resposta é `Yes` se, das que contêm $S$, dá para chegar a alguma que contém $T$. Uma BFS resolve.

**Quando se tocam.** Seja $d$ a distância entre os centros:

- se $d > r_1 + r_2$, uma está longe da outra;
- se $d < |r_1 - r_2|$, uma está dentro da outra, sem encostar;
- senão, há pelo menos um ponto em comum.

**Sem raiz.** Todos os lados são positivos ou zero, então a comparação vale para os quadrados:

$$(r_1 - r_2)^2 \le d^2 \le (r_1 + r_2)^2$$

Tudo é inteiro e exato. O maior valor é $d^2 = 2 \cdot (2 \cdot 10^9)^2 = 8 \cdot 10^{18}$, que ainda cabe em `long long`, cujo limite é cerca de $9{,}2 \cdot 10^{18}$.

Um ponto está sobre a circunferência quando o quadrado da distância até o centro é igual a $r^2$.

<figure class="figura" markdown="span">
![Quatro circunferências. O início está na 1, que cruza a 2; a 2 encosta na 3, onde está o fim. A 4 também cruza a 1.](../../assets/figuras/editoriais/problemas/abc259-d.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: o primeiro caso oficial"

    | Par | $d^2$ | $(r_1 - r_2)^2$ | $(r_1 + r_2)^2$ | Tocam? |
    |---|---:|---:|---:|---|
    | 1 e 2 | 4 | 0 | 16 | sim |
    | 1 e 3 | 13 | 1 | 9 | não |
    | 2 e 3 | 9 | 1 | 9 | sim, em um ponto |

    $S = (0, -2)$ está na 1, e $T = (3, 3)$ está na 3. O caminho 1 → 2 → 3 existe: `Yes`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N}$

</div>

As arestas não precisam ser guardadas. Ao tirar uma circunferência da fila, teste todas as outras.

## Código

```cpp title="Circumferences"
--8<-- "editoriais/problemas/abc259-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o caso de uma dentro da outra.

    -   Comparar distâncias em `double`. Quando elas só encostam, o arredondamento decide errado.

    -   Considerar o círculo cheio. Só se pode andar na borda.

    -   Parar na primeira circunferência que contém $S$. Pode haver várias.

**No guia:** [Seção 15.12](../../15-geometria/circulos.md) (círculos) e [Seção 7.2](../../07-grafos/bfs.md) (busca em largura).

**Testes:** os 2 casos oficiais, 300 casos aleatórios contra um teste que percorre pontos de cada borda (191 com resposta `Yes`) e dois casos com $N = 3000$ (0,01 s). Sem envio ao juiz.

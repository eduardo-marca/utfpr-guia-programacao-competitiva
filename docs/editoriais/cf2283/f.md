---
title: "Minimize the Graph"
description: "Editorial em português de Minimize the Graph, do Educational Codeforces Round 196."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Minimize the Graph

<!-- editorial:cf2283/f -->

## Enunciado resumido

Um grafo dirigido tem vértices de $1$ a $n$. Para cada vértice $i \ge 2$ é dado um intervalo $[l_i, r_i]$, com $1 \le l_i \le r_i < i$, e há uma aresta $j \to i$ para cada $j$ nesse intervalo. Não há outras arestas.

Queremos outro grafo dirigido, com os mesmos vértices e a mesma alcançabilidade: para todo par $x \ne y$, existe caminho de $x$ a $y$ em um se e somente se existe no outro. Calcule o menor número de arestas dele.

**Limites:** até $10^4$ casos de teste; $2 \le n \le 3 \cdot 10^5$, e a soma dos $n$ também; tempo limite de 3 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O grafo é acíclico. Quando a aresta $j \to i$ pode ser apagada sem mudar a alcançabilidade?

??? dica "Dica 2"

    As origens das arestas que chegam em $i$ formam um intervalo. Se $j$ alcança algum outro vértice desse intervalo, o que dá para dizer do *primeiro* passo do caminho?

??? dica "Dica 3"

    Para cada $j$, basta saber um número: o menor vértice que recebe uma aresta de $j$. A resposta vira uma contagem em intervalos, que pode ser feita offline.

## Solução

**Quais arestas são obrigatórias.** Toda aresta vai de um número menor para um maior, então o grafo é um DAG. Diga que $y$ é *sucessor imediato* de $x$ se $x$ alcança $y$ e não há outro vértice no meio de um caminho de $x$ a $y$.

-   Se $y$ é sucessor imediato de $x$, todo grafo com a mesma alcançabilidade precisa da aresta $x \to y$: qualquer caminho mais longo teria um vértice no meio.

-   Essas arestas bastam. Se $x$ alcança $y$ e há alguém no meio, dividimos o caminho em dois e repetimos. O processo acaba, porque os números crescem ao longo do caminho.

O grafo mínimo é, portanto, formado pelos pares de sucessão imediata. Ele se chama **redução transitiva**. Todo par desses já é uma aresta do grafo original. Basta contar as arestas $j \to i$ que *não* têm um caminho alternativo de $j$ a $i$.

**Usando os intervalos.** Um caminho alternativo de $j$ a $i$ entra em $i$ por outro vértice $j'$ de $[l_i, r_i]$. Como $j$ alcança $j'$, temos $j < j' \le r_i$. Seja $w$ o primeiro vértice depois de $j$ nesse caminho. Então $j < w \le j' \le r_i$, e o próprio $w$ está em $[l_i, r_i]$. Assim, há um caminho alternativo exatamente quando $j$ tem uma aresta para algum $w \le r_i$.

!!! ideia "Ideia principal"

    Seja $p_j$ o menor vértice que recebe uma aresta de $j$ (ou $\infty$, se não há). A aresta $j \to i$ é mantida se e somente se $p_j > r_i$.

A resposta é a soma, para $i$ de $2$ a $n$, da quantidade de $j$ em $[l_i, r_i]$ com $p_j > r_i$.

**Contagem offline.** Percorremos $v$ de $1$ a $n$ e chamamos $j$ de *livre* se $p_j > v$. No começo, todos são livres. No passo $v$:

1.  os vértices ainda livres de $[l_v, r_v]$ recebem $p_j = v$ e deixam de ser livres;

2.  para cada $i$ com $r_i = v$, somamos o número de livres em $[l_i, v]$.

Uma Fenwick tree conta os livres em um intervalo. Para achar os livres de $[l_v, r_v]$ sem reler os que já saíram, usamos um DSU que aponta de cada vértice para o próximo livre. Cada vértice deixa de ser livre uma vez só, e o passo 1 custa $\bigO{n \log n}$ no total.

**Por que as ideias ingênuas falham.** O grafo pode ter da ordem de $n^2/2$ arestas, e nem listá-las é possível. Também é errado apagar $j \to i$ só porque $j$ tem *alguma* aresta para um número menor que $i$: esse vértice precisa estar no intervalo de $i$, isto é, ser no máximo $r_i$.

!!! exemplo "Exemplo: quinto caso do enunciado"

    Os intervalos dos vértices de $2$ a $6$ são $[1,1]$, $[1,2]$, $[1,1]$, $[2,4]$ e $[3,5]$. As linhas tracejadas são as arestas redundantes:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/cf2283/f-1.svg){ .diagrama }
    </figure>

    Os primeiros destinos são $p_1 = 2$, $p_2 = 3$, $p_3 = p_4 = 5$ e $p_5 = 6$.

    | $i$ | $[l_i, r_i]$ | mantidos ($p_j > r_i$) | redundantes |
    |---|---|---|---|
    | $2$ | $[1, 1]$ | $1$ |  |
    | $3$ | $[1, 2]$ | $2$ | $1$, pois $p_1 = 2$ |
    | $4$ | $[1, 1]$ | $1$ |  |
    | $5$ | $[2, 4]$ | $3, 4$ | $2$, pois $p_2 = 3$ |
    | $6$ | $[3, 5]$ | $5$ | $3$ e $4$, pois $p_3 = p_4 = 5$ |

    São $6$ arestas mantidas. Note que $1 \to 4$ fica, embora $1$ tenha arestas para $2$ e $3$: nenhum dos dois está no intervalo de $4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Minimize the Graph"
--8<-- "editoriais/cf2283/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Guardar a resposta em `int`. Com $l_i = r_i = 1$ até $n/2$ e o intervalo $[2, n/2]$ no resto, ela chega a cerca de $2{,}25 \cdot 10^{10}$.

    -   Comparar $p_j$ com $i$ em vez de $r_i$. O vértice $p_j$ pode estar entre $r_i$ e $i$, e aí não cria um caminho alternativo até $i$.

    -   Responder as consultas de $r_i = v$ antes de processar as arestas que chegam em $v$: um $j$ com $p_j = v$ já é redundante.

    -   Deixar o DSU sair do vetor: a posição $n + 1$ precisa existir, como sentinela.

**No guia:** [Seção 7.4.2](../../07-grafos/topologica.md#reducao-transitiva) (redução transitiva), [Seção 7.4](../../07-grafos/topologica.md) (DAGs), [Seção 16.2](../../16-topicos-adicionais/offline.md), [Seção 5.4](../../05-estruturas-de-dados/fenwick.md) e [Seção 5.2](../../05-estruturas-de-dados/dsu.md).

**Testes:** o exemplo oficial; todas as entradas com $n \le 6$ e $1500$ aleatórias com $n \le 26$ contra o fecho transitivo; para $n \le 4$, também contra todos os grafos dirigidos possíveis; e $n = 3 \cdot 10^5$ com a resposta $22499999999$, calculada à mão. Sem envio ao juiz.

---
title: "Gridoland Power Gauge"
description: "Editorial em português de Gridoland Power Gauge, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Gridoland Power Gauge

<!-- editorial:final2025/g -->

## Enunciado resumido

Numa grade $N \times M$, a célula $(i, j)$ deixa passar até $C_{ij} + t R_{ij}$ de corrente no minuto $t$. Há $P$ cabos, sem limite de corrente, entre células vizinhas por um lado. A energia entra na célula $(1, 1)$ e é consumida na $(N, M)$. Qual é o maior fluxo possível num minuto inteiro $t$ de $0$ a $K$? Nenhuma capacidade fica negativa nesse período. **Limites:** $N, M \le 300$, $K, C_{ij} \le 10^{12}$ e $|R_{ij}| \le 10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Troque o fluxo máximo pelo corte mínimo. Para um corte fixo, como a capacidade depende de $t$? E o mínimo entre todos os cortes?

??? dica "Dica 2"

    A grade é um grafo planar. Desenhe um conjunto de células que separa os dois cantos: ele forma uma linha. De onde ela sai, aonde chega, e quando pode passar de uma célula para outra?

??? dica "Dica 3"

    Pense nas faces, os espaços entre as células. O que acontece com duas faces separadas por um cabo quando esse cabo não existe?

## Solução

**O melhor instante.** Pelo teorema do corte mínimo, o fluxo em $t$ é a menor capacidade de um conjunto de células que separa os dois cantos. Para um conjunto fixo, essa capacidade é uma função linear de $t$, com inclinação igual à soma dos $R_{ij}$. O mínimo de funções lineares é uma função **côncava**, então dá para fazer busca binária. Em cada $t$, olhe a inclinação do corte mínimo encontrado:

-   se é positiva, nenhum instante anterior é melhor, porque esse mesmo corte já limita o fluxo deles. Vá para a direita;

-   se é negativa, vá para a esquerda;

-   se é zero, nenhum instante passa deste valor. Pare.

São no máximo $40$ cortes mínimos. Com $90\,000$ células de capacidades enormes, um algoritmo geral de fluxo por passo é arriscado.

**Um corte é um caminho.** Desenhe cada célula como um ponto e cada cabo como um traço. O desenho não tem cruzamentos: o grafo é planar. Os traços dividem o plano em *faces*. Um conjunto de células separa os dois cantos quando existe uma linha que

-   sai da borda de cima ou da direita e chega à borda da esquerda ou de baixo;

-   só atravessa células do conjunto, nunca um cabo.

Entre duas células, a linha anda dentro de uma face. O corte mínimo é, portanto, um **caminho mínimo entre faces**: passar por uma célula leva de qualquer face que ela toca a qualquer outra, e custa a capacidade dela.

**As faces.** Com todos os cabos, cada célula toca quatro faces, uma em cada quina. Numere as $(N + 1)(M + 1)$ quinas da grade e junte com uma DSU:

-   as quinas da borda de cima e da direita, que formam a face de partida;

-   as quinas da borda da esquerda e de baixo, que formam a de chegada;

-   para cada cabo que *não* existe, as duas quinas que ele separaria.

Os dois cantos externos, junto a $(1, 1)$ e a $(N, M)$, ficam fora das duas bordas: é ali que a parte de fora se divide. Se os cabos não ligam os dois cantos, a partida e a chegada acabam na mesma face, e o corte custa zero.

**O Dijkstra.** Os vértices são as faces. Ao retirar a face mais próxima, percorra as células que ela toca e, em cada uma, atualize as outras faces. Cada célula só precisa ser usada uma vez, porque a primeira face que chega a ela é a mais próxima. Junto com a distância, carregue a soma dos $R_{ij}$, que é a inclinação do corte.

**Cuidado com o tamanho.** Uma capacidade chega a cerca de $10^{18}$, e a soma de um caminho qualquer não cabe em 64 bits. Mas a célula $(1, 1)$ sozinha já é um corte. Começar todas as distâncias com a capacidade dela descarta o que passa disso, e nenhuma soma chega a $3 \cdot 10^{18}$.

**No segundo exemplo.** Há dois caminhos separados, um por cada linha. Em $t = 6$, o gargalo de cima é $12$ (a célula $(1, 3)$, com $18 - t$) e o de baixo é $2$: total $14$. Em $t = 5$ e em $t = 7$, o total é $13$. A resposta está no meio do intervalo, e olhar só $t = 0$ e $t = K$ não basta.

<div class="complexidade" markdown>

**Tempo:** $\bigO{NM \log(NM) \log K}$

**Memória:** $\bigO{NM}$

</div>

## Código

```cpp title="Gridoland Power Gauge"
--8<-- "editoriais/final2025/g.cpp"
```

**No guia:** Seções [9.4](../../09-fluxo-e-emparelhamento/corte-minimo.md), [7.5](../../07-grafos/menor-caminho.md) e [5.2](../../05-estruturas-de-dados/dsu.md).

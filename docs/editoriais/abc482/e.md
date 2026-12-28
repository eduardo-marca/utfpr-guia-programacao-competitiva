---
title: "Diameter Endpoint Colors"
description: "Editorial em português de Diameter Endpoint Colors, do AtCoder Beginner Contest 482."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Diameter Endpoint Colors

<!-- editorial:abc482/e -->

## Enunciado resumido

É dada uma árvore com $N$ vértices, em que o vértice $v$ tem a cor $C_v$. Conte os pares $u < v$ de vértices da mesma cor cuja distância é igual ao diâmetro da árvore, isto é, à maior distância entre dois vértices.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le C_v \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma árvore pode ter muitos diâmetros. O que todos eles têm em comum?

??? dica "Dica 2"

    Suponha que o meio de todos os diâmetros é um vértice $c$. A que distância de $c$ ficam as pontas? Quando duas dessas pontas formam um diâmetro?

??? dica "Dica 3"

    Contar pares em ramos *diferentes* é incômodo. E contar os pares no mesmo ramo?

## Solução

**Observação 1: todos os diâmetros têm o mesmo meio.** Se dois diâmetros tivessem meios diferentes, daria para ligar uma metade de um a uma metade do outro, passando pelo trecho entre os meios, e o caminho seria mais longo que o diâmetro. Esse ponto comum é o *centro* da árvore.

**Um truque para o centro ser sempre um vértice.** Quando o diâmetro tem um número ímpar de arestas, o centro cai no meio de uma aresta. Para não tratar dois casos, colocamos um vértice novo no meio de *cada* aresta. Todas as distâncias dobram, o diâmetro passa a ser $2D$ e o centro $c$ é sempre um vértice, a distância $D$ das pontas. Os vértices novos têm dois vizinhos, então nunca são pontas de um diâmetro.

**Observação 2: quem forma par com quem.** Chame de *pontas* os vértices a distância $D$ de $c$, e de *ramo* cada uma das partes em que a árvore se divide sem o $c$. Nenhum vértice está mais longe que $D$.

-   Duas pontas em ramos diferentes se ligam passando por $c$. A distância é $D + D = 2D$, e elas formam um diâmetro.

-   Duas pontas no mesmo ramo se encontram antes de $c$, e a distância é menor que $2D$.

-   Um par com alguém que não é ponta tem distância menor que $2D$.

Resta contar pares de pontas com a mesma cor e em ramos diferentes. Pelo complemento:

$$
\unicode{35}(\text{mesma cor}) - \unicode{35}(\text{mesma cor e mesmo ramo}).
$$

As duas parcelas são o mesmo problema: contar pares iguais numa lista. Na primeira, a lista tem as cores das pontas. Na segunda, tem os pares (cor, ramo). Depois de ordenar, os iguais ficam juntos.

**Como achar o centro.** Uma BFS de qualquer vértice acaba numa ponta $a$ de um diâmetro. Outra BFS, a partir de $a$, acaba na outra ponta. Subimos metade do caminho pelos pais e chegamos a $c$. Uma terceira BFS, a partir de $c$, dá as distâncias e o ramo de cada vértice.

**Por que a ideia ingênua falha.** Calcular a distância de todos os pares é $\bigO{N^2}$, e numa estrela há quase $2 \cdot 10^{10}$ pares que servem. Eles precisam ser contados em grupo.

!!! exemplo "Exemplo: segundo exemplo do enunciado"

    As cores estão ao lado dos vértices, e os vértices novos são os pontos pretos.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc482/e-1.svg){ .diagrama }
    </figure>

    O diâmetro original é $D = 4$, e o centro é o vértice $8$. As pontas são $6$, $4$, $3$ e $7$, em três ramos. Há dois pares da mesma cor, $(3, 6)$ e $(4, 7)$. Nenhum deles está num ramo só, e a resposta é $2 - 0 = 2$. As pontas $3$ e $7$ estão no mesmo ramo: se tivessem a mesma cor, o par entraria na primeira parcela e sairia na segunda.

    No primeiro exemplo, o diâmetro é $3$, e o centro é o vértice novo entre $2$ e $4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Diameter Endpoint Colors"
--8<-- "editoriais/abc482/e.cpp"
```

Em `main`, a variável `raio` é a distância do centro às pontas na árvore dobrada, ou seja, o próprio $D$. Só pontas têm a cor consultada, e elas são sempre vértices originais.

!!! cuidado "Erros comuns"

    -   Contar só os pares com uma ponta fixa. Uma árvore pode ter muitos diâmetros, sem ponta em comum.

    -   Tratar todo par de pontas como um diâmetro, sem descontar os que estão no mesmo ramo.

    -   Guardar a resposta em `int`. Numa estrela de uma cor só, ela é $19999700001$.

    -   Usar uma DFS recursiva: num caminho, a árvore dobrada tem profundidade de quase $4 \cdot 10^5$.

**No guia:** [Seção 8.1](../../08-arvores/propriedades.md), com diâmetro e centro.

**Testes:** os 3 exemplos oficiais, 5000 árvores aleatórias com $N \le 12$ contra as distâncias entre todos os pares e casos com $N = 2 \cdot 10^5$ (estrela e caminho). Sem envio ao juiz.

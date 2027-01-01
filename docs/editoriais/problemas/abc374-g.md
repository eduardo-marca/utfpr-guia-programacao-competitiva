---
title: "Only One Product Name"
description: "Editorial em português de Only One Product Name, do AtCoder Beginner Contest 374, problema G."
problema: https://atcoder.jp/contests/abc374/tasks/abc374_g
---

# Only One Product Name

<!-- editorial:problema -->

## Enunciado resumido

São dados $N$ nomes de duas letras maiúsculas. Monte uma lista com o menor número possível de textos, de modo que cada nome apareça dentro de algum texto e que todo par de letras vizinhas em qualquer texto seja um dos nomes dados. Nomes podem se repetir.

**Limites:** $1 \le N \le 26^2$, com nomes distintos. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    No texto `ABCD`, os nomes são `AB`, `BC` e `CD`. Quando um nome pode vir logo depois de outro?

??? dica "Dica 2"

    Um texto é um passeio em um grafo. O que são os vértices? O que o problema pede?

??? dica "Dica 3"

    Os passeios podem repetir vértices. O que fazer com os ciclos? E com dois passeios que precisam cruzar o mesmo vértice?

## Solução

**O grafo.** Cada nome é um vértice. Há uma aresta do nome $u$ para o nome $v$ quando a última letra de $u$ é a primeira de $v$. Um texto é um passeio nesse grafo. Queremos o menor número de passeios que visitam todos os vértices, e vértices podem se repetir.

**Juntar os ciclos.** Se dá para ir de $u$ a $v$ e voltar, um passeio que passa por um pode visitar o outro sem custo. Então todos os vértices que se alcançam nos dois sentidos viram um só. O que sobra é um grafo sem ciclos.

**Repetir vértices.** Em um grafo sem ciclos, a cobertura com o menor número de caminhos **sem** repetição sai de um emparelhamento. Aqui, um caminho pode passar por um vértice que já é de outro. Para permitir isso, troque "há uma aresta" por "é possível chegar". Passar por cima de um vértice já visitado equivale a pular direto para o seguinte.

Calcule o alcance entre todos os pares com a ideia de Floyd-Warshall. Com `bitset`, cada linha é combinada de uma vez só.

**Do emparelhamento aos caminhos.** No começo, cada grupo é um caminho sozinho. Escolher que $v$ vem logo depois de $u$ junta dois caminhos e economiza um. Cada grupo pode ter no máximo um seguinte e um anterior. É um emparelhamento bipartido, com os grupos como "anterior" de um lado e como "seguinte" do outro:

$$\text{resposta} = \text{grupos} - \text{emparelhamento máximo}$$

<figure class="figura" markdown="span">
![Grafo do primeiro caso: o grupo AB, BC, CA leva a CD, que leva a DE e DF; XX fica isolado. Os pares escolhidos ligam o grupo a CD e CD a DE.](../../assets/figuras/editoriais/problemas/abc374-g.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: AB, BC, CA, CD, DE, DF e XX"

    1. AB, BC e CA formam um ciclo e viram um grupo. Ficam 5 grupos: o ciclo, CD, DE, DF e XX.
    2. O ciclo alcança CD, DE e DF. CD alcança DE e DF.
    3. O emparelhamento máximo tem 2 pares: o ciclo seguido de CD, e CD seguido de DE. Ninguém sai de DE, de DF nem de XX.
    4. A resposta é $5 - 2 = 3$: por exemplo, `CABCDE`, `DF` e `XX`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^3}$

**Memória:** $\bigO{N^2}$

</div>

O `bitset` divide por 64 o custo de calcular o alcance. O emparelhamento de Kuhn também é $N^3$ no pior caso, mas na prática termina muito antes.

## Código

```cpp title="Only One Product Name"
--8<-- "editoriais/problemas/abc374-g.cpp"
```

!!! cuidado "Erros comuns"

    -   Fazer o emparelhamento direto, sem juntar os ciclos. Em um ciclo, todo vértice teria um seguinte, e a conta daria 0 textos.

    -   Usar só as arestas diretas. No segundo caso oficial, os dois textos passam por CD, e é preciso permitir a repetição.

    -   Ligar um nome a ele mesmo no emparelhamento. `XX` alcança `XX`, mas isso não economiza nada.

**No guia:** [Seção 9.5](../../09-fluxo-e-emparelhamento/emparelhamento.md) (emparelhamento bipartido) e [Seção 7.7](../../07-grafos/scc.md) (componentes fortemente conexas).

**Testes:** os 3 casos oficiais, 300 listas com até 7 nomes contra uma busca por todos os passeios e três casos maiores, como os 676 nomes possíveis (0,01 s). Sem envio ao juiz.

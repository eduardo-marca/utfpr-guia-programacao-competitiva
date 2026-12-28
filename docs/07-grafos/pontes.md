# Pontes, pontos de articulação e biconexão

<!-- animacao:pontes antes:"## Componentes biconexas" -->

<!-- apostila:inicio -->

**Problema.** Numa rede (grafo não dirigido e conexo), quais conexões, se removidas, a desconectam (CSES *Necessary Roads*)? E quais vértices (CSES *Necessary Cities*)?

!!! definicao "Definição 7.9"

    Uma **ponte** é uma aresta cuja remoção aumenta o número de componentes conexas. Um **ponto de articulação** (vértice de corte) é um vértice com a mesma propriedade.

Numa DFS de grafo não dirigido, toda aresta que não está na árvore liga um vértice a um *ancestral* (aresta de retorno). Definimos

$$
low[u] = \min\big(tin[u],\ \min \{ tin[w] : \text{há aresta de retorno
da subárvore de } u \text{ para } w\}\big).
$$

Assim, $low[u]$ diz o quão alto se consegue subir a partir da subárvore de $u$ sem usar a aresta da árvore que entra em $u$.

!!! teorema "Teorema 7.10"

    Seja $v$ filho de $u$ na árvore da DFS.

    -   A aresta $(u, v)$ é ponte se e somente se $low[v] > tin[u]$.

    -   Se $u$ não é a raiz, $u$ é articulação se e somente se existe um filho $v$ com $low[v] \ge tin[u]$. A raiz é articulação se e somente se tem dois ou mais filhos na árvore.

??? prova "Ideia da prova"

    Se $low[v] > tin[u]$, nada na subárvore de $v$ alcança $u$ ou acima sem passar por $(u, v)$: removê-la isola a subárvore. Se $low[v] \le tin[u]$, há uma aresta de retorno que contorna $(u, v)$. Para articulações o raciocínio é o mesmo com $\ge$: a subárvore de $v$ pode chegar a $u$, mas não acima dele, então sem $u$ ela fica isolada. A raiz não tem nada acima; ela separa as subárvores dos seus filhos exatamente quando tem mais de um.

## Componentes biconexas e árvore de blocos

As arestas de um grafo se dividem em **componentes biconexas** (*blocos*): duas arestas ficam no mesmo bloco se e somente se estão num ciclo simples comum. Uma ponte forma um bloco sozinha, e os pontos de articulação são exatamente os vértices que pertencem a mais de um bloco. Para obtê-los, empilhamos as arestas à medida que a DFS as percorre; quando um filho $v$ de $u$ satisfaz $low[v] \ge tin[u]$, desempilhamos até a aresta $(u, v)$, e essas arestas formam um bloco.

Ligando cada bloco aos seus vértices obtemos a **árvore bloco-vértice** (*block-cut tree*), que o código também constrói e que a [Seção 7.8.2](#block-cut) explora.

<a id="cod-pontes" class="ancora"></a>

```cpp title="Código 7.17 · Pontes, articulações, blocos e árvore bloco-vértice"
--8<-- "07-grafos/pontes.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

!!! cuidado "Cuidado"

    -   Com arestas paralelas, “não voltar ao pai” está errado: duas arestas entre $u$ e $v$ nunca são ponte. Por isso o código ignora apenas a *mesma aresta* (pelo identificador), não o vértice pai.

    -   A DFS é recursiva: num grafo em forma de caminho com $10^5$ vértices, ela pode estourar a pilha padrão ([Seção 2.1](../02-cpp-e-stl/recursos.md)).

!!! exemplo "Exemplo: Orientação de arestas"

    Um grafo conexo pode ter as arestas orientadas de modo a ficar fortemente conexo se e somente se não tem pontes (CF *Bertown roads*). A orientação: arestas da árvore da DFS apontam para baixo e as de retorno, para cima.

## Block-cut tree e árvore de pontes { #block-cut }

**Problema.** Dado um grafo conexo, responda muitas perguntas “é possível ir de $a$ até $b$ sem passar pela cidade $c$?” (CSES *Forbidden Cities*). Rodar uma busca por pergunta custa $\bigO{n + m}$ cada; queremos algo bem mais rápido.

!!! ideia "Ideia principal"

    Comprima cada bloco num nó. A **block-cut tree** tem um nó para cada vértice e um para cada bloco, e liga cada bloco aos seus vértices. Ela é uma árvore (uma floresta, se o grafo for desconexo), e $c$ separa $a$ de $b$ no grafo se e somente se $c$ está no caminho entre $a$ e $b$ na árvore.

Na árvore, os vértices que não são articulação são folhas (pertencem a um único bloco), as articulações têm grau pelo menos 2, e vértices e blocos se alternam ao longo de qualquer caminho ([Figura 7.5](#fig-block-cut)). Há no máximo $n$ blocos, então a árvore tem menos de $2n$ nós.

<figure class="figura" markdown="span" id="fig-block-cut">
![Um grafo (à esquerda) e a sua block-cut tree (à direita). Os blocos são B_0 = 0, 1, 2, B_1 = 2, 3, 4 e as pontes B_2 = 4, 5 e B_3 = 5, 6; as articulações 2, 4 e 5 estão em destaque. Todo caminho de 0 até 6 passa por 2, 4 e 5, e nenhum precisa passar por 3.](../assets/figuras/07-grafos/block-cut.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 7.5.</strong> Um grafo (à esquerda) e a sua block-cut tree (à direita). Os blocos são $B_0 = \{0, 1, 2\}$, $B_1 = \{2, 3, 4\}$ e as pontes $B_2 = \{4, 5\}$ e $B_3 = \{5, 6\}$; as articulações 2, 4 e 5 estão em destaque. Todo caminho de 0 até 6 passa por 2, 4 e 5, e nenhum precisa passar por 3.</figcaption>
</figure>

!!! teorema "Lema 7.11"

    Sejam $a$, $b$ e $c$ vértices distintos, com $a$ e $b$ na mesma componente. Todo caminho de $a$ até $b$ passa por $c$ se e somente se $c$ está no caminho entre $a$ e $b$ na block-cut tree.

??? prova "Ideia da prova"

    Sejam $a = x_0, B_1, x_1, B_2, \ldots, B_k, x_k = b$ os nós do caminho na árvore. Se $c$ não é nenhum $x_i$, ligamos cada $x_{i-1}$ a $x_i$ dentro do bloco $B_i$ sem passar por $c$: num bloco com três ou mais vértices há dois caminhos entre quaisquer dois vértices que só se tocam nas pontas (é o que significa não ter articulação interna), e um bloco de dois vértices é uma aresta. Se $c = x_i$, todo caminho de $a$ até $b$ no grafo percorre blocos que formam um passeio na árvore de $a$ até $b$, e esse passeio passa pelo nó $x_i$, ou seja, pelo vértice $c$.

Para responder sem LCA, enraizamos a árvore e numeramos os nós em pré-ordem ($tin$, $tout$, como no Euler tour da [Seção 8.2](../08-arvores/euler-tour.md)). Removido $c$, a árvore se parte nas subárvores dos filhos de $c$ e no “resto”. O lado de um nó $x$ é o filho de $c$ cuja subárvore contém $x$ (o último filho com $tin \le tin[x]$, achado por busca binária) ou o resto, se $c$ não é ancestral de $x$. Então $c$ separa $a$ de $b$ se e somente se os dois lados diferem.

<a id="cod-block-cut" class="ancora"></a>

```cpp title="Código 7.18 · Block-cut tree e componentes 2-aresta-conexas"
--8<-- "07-grafos/block-cut.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m} \text{ de construção}, \bigO{\log n} \text{ por consulta}$

**Memória:** $\bigO{n + m}$

</div>

!!! exemplo "Exemplo: Forbidden Cities na [Figura 7.5](#fig-block-cut)"

    Com $a = 0$ e $b = 6$, o caminho na árvore é $0, B_0, 2, B_1, 4, B_2, 5, B_3, 6$. Proibir a cidade 4 separa os dois (resposta “não”); proibir a 3 não separa, pois 3 está fora do caminho: o grafo ainda tem a rota $0 \to 2 \to 4 \to 5 \to 6$.

**Árvore de pontes.** A versão para arestas é mais simples. Removendo as pontes, as componentes conexas que sobram são as **componentes 2-aresta-conexas**: dentro de cada uma, nenhuma aresta sozinha desconecta dois vértices. Contraindo cada componente num nó, as pontes formam uma floresta, a **árvore de pontes**. Uma aresta $e$ está em todo caminho de $a$ até $b$ se e somente se $e$ é ponte e está no caminho entre as componentes de $a$ e $b$ nessa árvore; o número dessas arestas é a distância entre as componentes, calculada com LCA ([Seção 8.3](../08-arvores/lca.md)). A função `comp_2ac` do [Código 7.18](#cod-block-cut) rotula as componentes; para cada ponte $(u, v)$, ligue `comp[u]` a `comp[v]`.

!!! dica "Dica"

    Para que um grafo conexo fique sem pontes, o menor número de arestas a acrescentar é $\ceil{f / 2}$, em que $f$ é o número de folhas da árvore de pontes (se ela tiver mais de um nó). Uma construção: liste as folhas na ordem de uma DFS e ligue a $i$-ésima à $(i + \floor{f/2})$-ésima; com $f$ ímpar, a última sobra e é ligada a qualquer outra folha.

<!-- apostila:fim -->

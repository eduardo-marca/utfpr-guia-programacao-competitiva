# Árvore geradora mínima

<!-- animacao:kruskal antes:cod-kruskal -->
<!-- animacao:prim antes:cod-prim -->

<!-- apostila:inicio -->

**Problema.** Há $n$ cidades e uma lista de estradas que podem ser reformadas, cada uma com um custo. Qual o menor custo para que todas as cidades fiquem conectadas? Um conjunto de arestas que conecta todos os vértices sem formar ciclos é uma **árvore geradora**; a de menor peso total é a **árvore geradora mínima** (AGM, ou MST em inglês). Para *contar* as árvores geradoras de um grafo, veja o teorema de Kirchhoff ([Seção 12.3](../12-matrizes-e-polinomios/kirchhoff.md)).

!!! teorema "Lema 7.5 (Propriedade do corte)"

    Divida os vértices em dois grupos $S$ e $V \setminus S$. Uma aresta de peso mínimo entre os dois grupos pertence a alguma AGM.

??? prova "Demonstração"

    Seja $e$ essa aresta e $T$ uma AGM sem $e$. Somar $e$ a $T$ cria um ciclo, que cruza o corte pelo menos duas vezes; seja $f \ne e$ outra aresta do ciclo que cruza o corte. Trocar $f$ por $e$ mantém a árvore conexa e não aumenta o peso, pois $w(e) \le w(f)$. Logo $T - f + e$ é uma AGM que contém $e$.

**Kruskal.** Ordene as arestas por peso e percorra-as da mais leve à mais pesada; adicione cada aresta que liga duas componentes diferentes (as que formam ciclo são descartadas). Pela propriedade do corte (com $S$ = componente de um dos extremos), cada aresta adicionada é segura. As componentes são mantidas com Union-Find ([Código 5.2](../05-estruturas-de-dados/dsu.md#cod-dsu)); para que o código não dependa de outro arquivo, o [Código 7.13](#cod-kruskal) traz uma versão mínima embutida.

<a id="cod-kruskal" class="ancora"></a>

```cpp title="Código 7.13 · Kruskal"
--8<-- "07-grafos/kruskal.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{m \log m}$

**Memória:** $\bigO{n + m}$

</div>

**Prim.** Comece com um vértice e, a cada passo, adicione a aresta mais leve que sai da árvore atual (de novo, a propriedade do corte, com $S$ = vértices da árvore). A implementação é quase igual à de Dijkstra, mas a chave da fila é o peso da aresta, não a distância acumulada.

<a id="cod-prim" class="ancora"></a>

```cpp title="Código 7.14 · Prim"
--8<-- "07-grafos/prim.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + m) \log n}$

**Memória:** $\bigO{n + m}$

</div>

!!! exemplo "Exemplo: Kruskal no grafo da [Figura 7.1](conceitos.md#fig-exemplo)"

    Arestas em ordem: $0\text{--}2\ (1)$, $1\text{--}2\ (2)$, $3\text{--}4\ (3)$, $0\text{--}1\ (4)$ (forma ciclo, descartada), $1\text{--}3\ (5)$, $2\text{--}3\ (8)$ (descartada). Custo: $1 + 2 + 3 + 5 = 11$.

!!! dica "Dica"

    -   Kruskal é o mais usado em prova: curto, e a lista de arestas é a entrada comum. Prim é melhor em grafos densos dados por matriz (com a versão $\bigO{n^2}$ sem fila).

    -   **Árvore geradora máxima**: ordene as arestas em ordem decrescente (ou troque os sinais dos pesos).

    -   Se o grafo for desconexo, Kruskal devolve menos de $n - 1$ arestas: confira o tamanho para imprimir “IMPOSSIBLE”.

    -   A AGM também minimiza a maior aresta do caminho entre quaisquer dois vértices (*minimax*): para “qual o menor peso máximo num caminho de $u$ a $v$?”, use Kruskal até $u$ e $v$ ficarem conectados. Com muitas consultas, guarde a história das uniões numa árvore ([Seção 8.4](../08-arvores/reconstrucao-kruskal.md)).

A *segunda melhor AGM* (a árvore geradora de menor custo diferente da AGM) é obtida trocando uma única aresta; para isso precisamos da maior aresta no caminho entre dois vértices da AGM, que calculamos com binary lifting no [Capítulo 8](../08-arvores/index.md) ([Código 8.6](../08-arvores/lca.md#cod-segunda-agm)).

<!-- apostila:fim -->

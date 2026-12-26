# Conceitos e representação

<!-- apostila:inicio -->

Um **grafo** $G = (V, E)$ é formado por um conjunto de **vértices** $V$ e um conjunto de **arestas** $E$, cada uma ligando dois vértices. Usamos $n = |V|$ e $m = |E|$, e numeramos os vértices de $0$ a $n - 1$.

!!! definicao "Definição 7.1 (Vocabulário básico)"

    -   Num grafo **dirigido**, cada aresta $u \to v$ tem sentido; num **não dirigido**, $\{u, v\}$ pode ser percorrida nos dois sentidos.

    -   Num grafo **ponderado**, cada aresta tem um **peso** (comprimento, custo, tempo).

    -   O **grau** de $v$ é o número de arestas incidentes a $v$; em grafos dirigidos, distinguimos grau de entrada e de saída. A soma dos graus é $2m$.

    -   Um **caminho** é uma sequência de vértices ligados por arestas; é *simples* se não repete vértices. Um **ciclo** é um caminho que volta ao início.

    -   Um grafo não dirigido é **conexo** se há caminho entre quaisquer dois vértices. Uma **componente conexa** é um conjunto maximal de vértices conectados entre si.

    -   Uma **árvore** é um grafo conexo sem ciclos (equivalentemente, conexo com $n - 1$ arestas). Um grafo dirigido sem ciclos é um **DAG** (*Directed Acyclic Graph*).

## Representações

<figure class="figura" markdown="span" id="fig-exemplo">
![Grafo não dirigido ponderado e sua lista de adjacência (pares vizinho, peso). Ele é usado nos exemplos deste capítulo.](../assets/figuras/07-grafos/exemplo.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 7.1.</strong> Grafo não dirigido ponderado e sua lista de adjacência (pares {vizinho, peso}). Ele é usado nos exemplos deste capítulo.</figcaption>
</figure>

-   **Lista de adjacência** (`vector<vi> adj(n)`): para cada vértice, a lista dos vizinhos (ou de pares {vizinho, peso}). Usa $\bigO{n + m}$ de memória e percorre os vizinhos de $u$ em $\bigO{\deg u}$. É a representação padrão.

-   **Matriz de adjacência** ($n \times n$): `g[u][v]` indica a aresta (ou o seu peso). Testa uma aresta em $\bigO{1}$, mas usa $\bigO{n^2}$ de memória; serve para $n$ até alguns milhares e é a entrada natural de Floyd-Warshall.

-   **Lista de arestas** (`vector<tuple<...>>`): todas as arestas num vetor. É o que Kruskal e Bellman-Ford precisam.

```cpp title="Leitura típica de um grafo não dirigido ponderado"
int n, m;
cin >> n >> m;
vector<vector<pair<int, ll>>> adj(n);
for (int i = 0; i < m; i++) {
    int u, v; ll w;
    cin >> u >> v >> w;
    u--, v--;                         // entrada indexada a partir de 1
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});         // omita se o grafo for dirigido
}
```

**Grades como grafos.** Muitos problemas dão um mapa (labirinto, tabuleiro). Cada célula livre é um vértice, ligado às vizinhas nas 4 (ou 8) direções. Não é preciso construir o grafo: os vizinhos são gerados na hora com vetores de direção ([Código 7.2](bfs.md#cod-bfs-grid)). Esse é um exemplo de **grafo implícito**; outro comum é o grafo de estados de um quebra-cabeça.

!!! cuidado "Cuidado"

    Confira se os vértices da entrada começam em 0 ou em 1, se pode haver arestas repetidas ou laços ($u = v$), e se o grafo é conexo. Com $n = 10^5$ ou mais, a matriz de adjacência não cabe na memória.

<!-- apostila:fim -->

## Exemplos e detalhes

### Vocabulário

- **Vértices (ou nós)**: Os elementos individuais do grafo.
- **Arestas**: As conexões entre os vértices. Uma aresta pode ser direcionada (indicando uma direção) ou não direcionada (sem direção específica).
- **Grau de um vértice**: O número de arestas conectadas a um vértice. Em grafos direcionados, distinguimos entre grau de entrada (número de arestas que chegam ao vértice) e grau de saída (número de arestas que saem do vértice).
- **Caminho**: Uma sequência de vértices conectados por arestas. Um caminho pode ser simples (sem vértices repetidos) ou pode ter vértices repetidos.
- **Ciclo**: Um caminho que começa e termina no mesmo vértice, sem repetir arestas. Um ciclo simples não repete vértices, exceto o vértice inicial/final.
- **Subgrafo**: Um subconjunto de vértices e arestas de um grafo maior. Todo grafo é subgrafo de si mesmo.

### Conectividade

Um grafo é considerado conectado (ou conexo) se houver um caminho entre qualquer par de vértices. Caso contrário, ele é chamado de desconectado (ou desconexo).

As partes conectadas de um grafo desconectado são chamadas de componentes conectadas, componentes conexas ou simplesmente componentes.

![Grafo conexo e grafo com várias componentes](../assets/imagens/connected-graph.svg){ .diagrama }

### Árvores

Uma árvore é um tipo especial de grafo que é conexo e não possui ciclos. Em outras palavras, uma árvore é um grafo acíclico e conexo. As árvores têm várias propriedades importantes, como:

- Uma árvore com $n$ vértices tem exatamente $n-1$ arestas.
- Um caminho entre dois vértices em uma árvore é sempre único.

Essas propriedades das árvores fazem com que existam muitos algoritmos próprios para árvores e que só funcionam com árvores.

Também é comum definir uma hierarquia entre os vértices de uma árvore, onde um vértice é dito ser a raiz da árvore, e à todo vértice (com exceção da raiz) pode ser atribuído um único outro vértice conectado a ele, dito ser o pai do vértice. Dois vértices não podem ser pais um do outro. Essa terminologia é utilizada em alguns algoritmos envolvendo árvores.

![Árvore enraizada](../assets/imagens/tree.svg){ .diagrama }

!!! nota "Nota"
    Na prática, qualquer vértice de uma árvore pode ser definido como a raiz da árvore.

### Grafos dirigidos e não dirigidos

Em um grafo direcionado (ou dígrafo), as arestas têm uma direção associada, indicando a relação de um vértice para outro. As arestas são representadas como pares ordenados (u, v), onde u é o vértice de origem e v é o vértice de destino. Grafos direcionados são úteis para modelar relações assimétricas, como fluxos de tráfego ou dependências entre tarefas.

Grafos que não possuem arestas com uma direção associada são chamados de não direcionados. Grafos não direcionados podem ser modelados como grafos direcionados onde cada aresta $(A, B)$ se torna duas arestas $(A, B)$ e $(B, A)$.

![Grafo dirigido e grafo não dirigido](../assets/imagens/undirected.svg){ .diagrama }

### Grafos com pesos

Em alguns casos, as arestas de um grafo podem ter pesos associados a elas, representando custos, distâncias ou capacidades. Esses grafos são chamados de grafos ponderados. Alguns algoritmos, como o algoritmo de Dijkstra, são projetados para encontrar o caminho mais curto em grafos ponderados.

![Grafo com pesos nas arestas](../assets/imagens/weighted.svg){ .diagrama }

### Grafos simples

Um grafo é considerado simples se não possui laços (arestas que conectam um vértice a si mesmo) e não possui múltiplas arestas entre o mesmo par de vértices. Grafos simples são frequentemente usados em teoria dos grafos devido à sua simplicidade e clareza.

![Grafo simples e grafo com laço e arestas múltiplas](../assets/imagens/simple.svg){ .diagrama }

### As três representações do mesmo grafo

Existem várias maneiras de representar grafos em um computador, sendo as mais comuns a matriz de adjacência, lista de adjacência e a lista de arestas.

Como exemplo usaremos o seguinte grafo para as representações.

![Grafo usado nas três representações](../assets/imagens/graph-reference.svg){ .diagrama }

#### Lista de Adjacência

O grafo é representado por uma lista de vértices, onde cada vértice contém uma lista de seus vizinhos.

É a forma mais popular de representar grafos, especialmente quando o grafo é esparso (ou seja, possui poucas arestas em relação ao número de vértices).

Pode ser implementada usando um array de `vector` ou um `vector` de `vector`:

```cpp
vector<int> adj[N];
vector<vector<int>> adj(N);
```

Se o grafo for direcionado, cada aresta (u, v) é adicionada apenas à lista de adjacência do vértice u. Se o grafo for não direcionado, a aresta (u, v) é adicionada à lista de adjacência de ambos os vértices u e v.

Se o grafo for ponderado, cada aresta (u, v) pode ser armazenada como um par (v, peso) na lista de adjacência do vértice u.

```cpp
vector<pair<int, int>> adj[N]; // (v, peso)
```

Com a lista de adjacência, é fácil percorrer os vizinhos de um vértice e realizar operações como busca em profundidade (DFS) ou busca em largura (BFS).

```cpp
for(auto u : adj[v]) {
    // processa o vizinho u
}
```

![Lista de adjacência do grafo](../assets/imagens/adj-list.svg){ .diagrama }

#### Matriz de Adjacência

A matriz de adjacência é uma representação de grafos usando uma matriz bidimensional. Cada célula da matriz indica se existe uma aresta entre dois vértices. Se o grafo for ponderado, a célula pode armazenar o peso da aresta.

A matriz de adjacência é útil para grafos densos (ou seja, grafos com muitas arestas em relação ao número de vértices), mas pode ser ineficiente em termos de espaço para grafos esparsos, pois requer $O(V^2)$ espaço, onde V é o número de vértices.

![Matriz de adjacência do grafo](../assets/imagens/adj-matrix.svg){ .diagrama }

#### Lista de Arestas

A lista de arestas é uma representação de grafos onde todas as arestas do grafo são armazenadas como uma lista de pares de vértices (u, v) em alguma ordem. Esta representação é útil para algoritmos que precisam processar todas as arestas do grafo.

A lista de arestas pode ser implementada com um `vector`:

```cpp
vector<pair<int, int>> edges;
```

Em um grafo ponderado, cada aresta (u, v) pode ser armazenada como um triplo (u, v, peso):

```cpp
vector<tuple<int, int, int>> edges; // (u, v, peso)
```

![Lista de arestas do grafo](../assets/imagens/edge-list.svg){ .diagrama }

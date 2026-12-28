# Busca em profundidade (DFS)

<!-- animacao:dfs antes:cod-dfs -->

<!-- apostila:inicio -->

A **busca em profundidade** (DFS, *Depth-First Search*) segue um caminho o mais longe possível e só volta (*backtracking*) quando não há vizinhos novos. A implementação recursiva é curta: marque $u$ como visitado e chame a DFS para cada vizinho não visitado. Cada vértice e cada aresta são examinados uma vez: $\bigO{n + m}$.

A DFS não encontra caminhos mínimos, mas a ordem em que visita os vértices revela a estrutura do grafo, e é a base de muitos algoritmos (ordenação topológica, componentes fortemente conexas, pontes).

**Componentes conexas.** Percorra os vértices; cada vez que um não visitado é encontrado, uma DFS a partir dele marca toda a sua componente com um novo número. Também seria possível usar a BFS ou o Union-Find ([Seção 5.2](../05-estruturas-de-dados/dsu.md)).

**Tempos de entrada e saída.** Anotando um contador quando a DFS entra em $u$ ($\mathit{tin}[u]$) e quando sai ($\mathit{tout}[u]$), os intervalos $[\mathit{tin}, \mathit{tout}]$ ficam aninhados ou disjuntos. Em árvores, isso dá um teste $\bigO{1}$ para “$u$ é ancestral de $v$?” ($\mathit{tin}[u] \le \mathit{tin}[v]$ e $\mathit{tout}[v] \le \mathit{tout}[u]$), usado no [Capítulo 8](../08-arvores/index.md).

**Bipartição.** Um grafo é **bipartido** se os vértices podem ser pintados com duas cores de modo que toda aresta ligue cores diferentes. Isso acontece se e somente se o grafo não tem ciclo de tamanho ímpar. Para testar, pinte a origem de cada componente com a cor 0 e cada vizinho com a cor oposta; se alguma aresta ligar dois vértices da mesma cor, não é bipartido.

**Ciclos em grafos dirigidos.** Use três cores: 0 (não visitado), 1 (na pilha da recursão, ainda em processamento) e 2 (terminado). Uma aresta para um vértice de cor 1 é uma **aresta de retorno** e fecha um ciclo. Arestas para vértices de cor 2 não indicam ciclo, pois o vértice já terminou sem voltar a $u$. Em grafos *não dirigidos*, basta encontrar uma aresta para um vértice visitado que não seja o pai.

<a id="cod-dfs" class="ancora"></a>

```cpp title="Código 7.5 · DFS: componentes, tempos, versão iterativa, bipartição e ciclos"
--8<-- "07-grafos/dfs.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n}$

</div>

!!! cuidado "Cuidado"

    A recursão da DFS pode chegar a profundidade $n$ (por exemplo, num grafo que é um caminho). Com $n = 10^6$, isso pode estourar a pilha ([Seção 2.1](../02-cpp-e-stl/recursos.md)). Use a versão iterativa (com pilha explícita) ou aumente o limite da pilha quando permitido.

<!-- apostila:fim -->

## Exemplos e detalhes

### A DFS em figuras

Considere o seguinte grafo:

![Grafo de exemplo com 10 vértices](../assets/imagens/dfs-bfs-reference.svg){ .diagrama }

Um algoritmo de DFS começaria a partir do vértice 0, visitando um vizinho não visitado (por exemplo, 1), e continuaria a explorar os vizinhos de 1 (como 2 e 3) antes de retroceder para explorar outros vizinhos de 0 (como 4 e 5). O percurso resultante poderia ser algo como: 0 → 1 → 4 → 7 → 2 → 3 → 5 → 8 → 6 → 9.

![Ordem de visita da DFS, ramo por ramo](../assets/imagens/dfs-example.svg){ .diagrama }

Perceba que a ordem que visitamos os vizinhos de um vértice pode variar dependendo da implementação, mas a característica principal da DFS é que ela explora profundamente cada caminho antes de retroceder.

### Coloração e grafos bipartidos

A coloração de grafos é um problema em que se deseja atribuir cores aos vértices de um grafo de forma que vértices adjacentes não compartilhem a mesma cor. A coloração de grafos tem aplicações em problemas de alocação de recursos, como agendamento de tarefas e design de circuitos.

Um grafo é chamado de bipartido se é possível colorir seus vértices com apenas duas cores, de forma que vértices adjacentes tenham cores diferentes. Grafos bipartidos têm propriedades especiais e são frequentemente usados em problemas de correspondência e fluxo.

![Coloração de um grafo com cores diferentes em vértices vizinhos](../assets/imagens/color.svg){ .diagrama }

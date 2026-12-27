# Árvores

<!-- apostila:inicio -->

Árvores são os grafos mais comuns em problemas de maratona. Por não terem ciclos, há exatamente um caminho entre cada par de vértices, e isso permite técnicas muito mais eficientes do que em grafos gerais: DPs que combinam subárvores, consultas em caminhos em $\bigO{\log n}$ e decomposições que transformam a árvore num vetor.

Começamos pelas propriedades básicas (enraizamento, diâmetro, centro) e pelo *Euler tour*, que reduz consultas em subárvores a consultas em intervalos. Em seguida vêm o menor ancestral comum (LCA), base de toda consulta em caminhos, a árvore de reconstrução de Kruskal, a árvore virtual e o algoritmo de Mo em árvores, que respondem consultas sobre conjuntos de vértices e caminhos, e duas técnicas de DP e de mesclagem: *rerooting* e *small to large*. As decomposições *heavy-light* e em centroides vêm em seguida, e o capítulo termina com a comparação de árvores: isomorfismo e a busca de uma árvore dentro de outra.

**Pré-requisitos:** BFS e DFS (Seções [7.2](../07-grafos/bfs.md) e [7.3](../07-grafos/dfs.md)), DP em árvores ([Seção 6.7](../06-programacao-dinamica/arvores.md)), Fenwick, sparse table e segment tree ([Capítulo 5](../05-estruturas-de-dados/index.md)) e o binary lifting de grafos funcionais ([Seção 7.11](../07-grafos/funcionais.md)).

<!-- apostila:fim -->

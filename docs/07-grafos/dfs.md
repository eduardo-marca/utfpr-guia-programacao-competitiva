# Busca em profundidade (DFS)

<!-- animacao:dfs antes:cod-dfs -->

<!-- apostila:inicio -->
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

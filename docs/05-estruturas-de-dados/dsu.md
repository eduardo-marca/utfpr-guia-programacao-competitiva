# Union-Find (DSU)

<!-- animacao:dsu antes:cod-dsu -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Simulação passo a passo

Considere seis cidades, inicialmente sem estradas.

Adicionaremos as seguintes conexões, nessa ordem:

```text
(1, 2)
(2, 3)
(4, 5)
(3, 5)
(2, 5)
(5, 6)
```

Vamos acompanhar os conjuntos existentes após cada operação.

| Operação | Conjuntos | Componentes | Maior tamanho |
|---|---|---:|---:|
| Inicial | {1}, {2}, {3}, {4}, {5}, {6} | 6 | 1 |
| unite(1, 2) | {1,2}, {3}, {4}, {5}, {6} | 5 | 2 |
| unite(2, 3) | {1,2,3}, {4}, {5}, {6} | 4 | 3 |
| unite(4, 5) | {1,2,3}, {4,5}, {6} | 3 | 3 |
| unite(3, 5) | {1,2,3,4,5}, {6} | 2 | 5 |
| unite(2, 5) | {1,2,3,4,5}, {6} | 2 | 5 |
| unite(5, 6) | {1,2,3,4,5,6} | 1 | 6 |

Observe dois detalhes importantes:

1. Ao executar `unite(3, 5)`, unimos conjuntos inteiros, e não apenas os elementos `3` e `5`.
2. A operação `unite(2, 5)` não altera os conjuntos, pois esses elementos já estão conectados.

Esse comportamento torna a DSU ideal para manter a conectividade de um grafo enquanto novas arestas são adicionadas.

### Remoções: processe de trás para frente

A DSU é especialmente eficiente para unir conjuntos, mas não oferece suporte direto à separação de conjuntos.

Em alguns problemas envolvendo remoção de arestas, podemos processar as operações em ordem inversa.

Assim, as remoções se tornam adições, permitindo utilizar a DSU normalmente.

Essa técnica é importante em problemas de conectividade offline.

### Quando não usar DSU

Apesar de eficiente, a DSU não resolve todos os problemas de conectividade.

A estrutura tradicional não é adequada quando precisamos:

- Remover arestas arbitrariamente e atualizar a conectividade online.
- Encontrar o menor caminho entre dois vértices.
- Recuperar o caminho entre dois elementos.
- Trabalhar diretamente com conectividade forte em grafos direcionados.

Nesses casos, outras estruturas e algoritmos podem ser necessários, como DFS, BFS, Dijkstra ou técnicas mais avançadas de conectividade dinâmica.

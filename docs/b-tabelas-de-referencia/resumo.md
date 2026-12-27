# Resumo de complexidades

<!-- apostila:inicio -->

A tabela abaixo lista os principais algoritmos e estruturas deste guia, na ordem dos capítulos, com o tempo de execução e um link para o código. Os tempos são os do caso principal; variações, memória e constantes estão no texto de cada seção. Para encontrar um algoritmo pelo nome, use também a busca do site.

<a id="tab-resumo-complexidades" class="ancora"></a>**Tabela B.11.** Algoritmos e estruturas do guia: tempo e onde estão.
{ .legenda }

| **Algoritmo / estrutura** | **Tempo** | **Código** |
|---|---|---|
| **Técnicas fundamentais** |  |  |
| Ordenação por contagem | $\bigO{n + M}$ | [3.3](../03-tecnicas-fundamentais/ordenacao.md#cod-counting-sort) |
| Compressão de coordenadas | $\bigO{n \log n}$ | [3.4](../03-tecnicas-fundamentais/ordenacao.md#cod-compressao) |
| Somas de prefixos 1D e 2D | $\bigO{n}; \bigO{1} \text{ por consulta}$ | [3.5](../03-tecnicas-fundamentais/prefixos.md#cod-prefixos) |
| Dois ponteiros; janela deslizante | $\bigO{n}$ | [3.6](../03-tecnicas-fundamentais/dois-ponteiros.md#cod-dois-ponteiros) |
| Busca binária (na resposta) | $\bigO{\log n} \text{ testes}$ | [3.9](../03-tecnicas-fundamentais/busca-binaria.md#cod-busca-binaria) |
| Busca ternária | $\bigO{\log n} \text{ avaliações}$ | [3.10](../03-tecnicas-fundamentais/busca-ternaria.md#cod-busca-ternaria) |
| **Paradigmas** |  |  |
| Subconjuntos; permutações | $\bigO{2^n n}; \bigO{n!\, n}$ | [4.1](../04-paradigmas/busca-completa.md#cod-subconjuntos) |
| Meet in the middle | $\bigO{2^{n/2} n}$ | [4.4](../04-paradigmas/meet-in-the-middle.md#cod-meet-in-the-middle) |
| Merge sort e inversões | $\bigO{n \log n}$ | [4.7](../04-paradigmas/divisao-conquista.md#cod-merge-sort) |
| Exponenciação rápida | $\bigO{\log e}$ | [4.8](../04-paradigmas/divisao-conquista.md#cod-exponenciacao) |
| **Estruturas de dados** |  |  |
| Pilha e fila monotônicas | $\bigO{n}$ | [5.1](../05-estruturas-de-dados/monotonica.md#cod-monotonica) |
| Union-Find (DSU) | $\bigO{\alpha(n)} \text{ amortizado}$ | [5.2](../05-estruturas-de-dados/dsu.md#cod-dsu) |
| DSU com rollback | $\bigO{\log n}$ | [5.4](../05-estruturas-de-dados/dsu.md#cod-dsu-rollback) |
| Conectividade dinâmica offline | $\bigO{(n + q) \log q \log n}$ | [5.5](../05-estruturas-de-dados/dsu.md#cod-conectividade-offline) |
| Sparse table (RMQ) | $\bigO{n \log n}; \bigO{1} \text{ por consulta}$ | [5.6](../05-estruturas-de-dados/sparse-table.md#cod-sparse-table) |
| Fenwick tree (BIT) | $\bigO{\log n}$ | [5.7](../05-estruturas-de-dados/fenwick.md#cod-fenwick) |
| Segment tree (iterativa, recursiva) | $\bigO{\log n}$ | [5.11](../05-estruturas-de-dados/segtree.md#cod-segtree-iterativa) |
| Segment tree com lazy propagation | $\bigO{\log n}$ | [5.13](../05-estruturas-de-dados/segtree-lazy.md#cod-segtree-lazy) |
| Segment tree genérica (nó e marca) | $\bigO{\log n}$ | [5.17](../05-estruturas-de-dados/segtree-adaptar.md#cod-segtree-generica) |
| Segment tree dinâmica | $\bigO{\log C}$ | [5.20](../05-estruturas-de-dados/segtree-avancada.md#cod-segtree-dinamica) |
| Segment tree persistente | $\bigO{\log n}$ | [5.21](../05-estruturas-de-dados/segtree-avancada.md#cod-segtree-persistente) |
| Merge sort tree | $\bigO{\log^2 n} \text{ por consulta}$ | [5.23](../05-estruturas-de-dados/segtree-avancada.md#cod-merge-sort-tree) |
| Segment tree beats | $\bigO{\log n} \text{ amortizado}$ | [5.24](../05-estruturas-de-dados/segtree-avancada.md#cod-segtree-beats) |
| Decomposição em raiz | $\bigO{\sqrt n}$ | [5.25](../05-estruturas-de-dados/sqrt.md#cod-sqrt) |
| Algoritmo de Mo | $\bigO{(n + q) \sqrt n}$ | [5.27](../05-estruturas-de-dados/sqrt.md#cod-mo) |
| Treap; treap implícita | $\bigO{\log n} \text{ esperado}$ | [5.29](../05-estruturas-de-dados/treap.md#cod-treap) |
| **Programação dinâmica** |  |  |
| LIS | $\bigO{n \log n}$ | [6.3](../06-programacao-dinamica/classicos.md#cod-lis) |
| LCS; distância de edição | $\bigO{n m}$ | [6.4](../06-programacao-dinamica/classicos.md#cod-lcs) |
| Mochila 0/1 e soma de subconjuntos | $\bigO{n W}$ | [6.7](../06-programacao-dinamica/mochila.md#cod-mochila) |
| DP em intervalos (cadeia de matrizes) | $\bigO{n^3}$ | [6.8](../06-programacao-dinamica/intervalos.md#cod-cadeia-matrizes) |
| Caixeiro-viajante (bitmask) | $\bigO{2^n n^2}$ | [6.10](../06-programacao-dinamica/bitmask.md#cod-tsp) |
| DP sobre perfis | $\bigO{n m 2^n}$ | [6.11](../06-programacao-dinamica/bitmask.md#cod-perfil) |
| DP em dígitos | $\bigO{L \cdot 10^2}$ | [6.12](../06-programacao-dinamica/digitos.md#cod-digitos) |
| DP em árvores | $\bigO{n}$ | [6.18](../06-programacao-dinamica/arvores.md#cod-dp-arvore) |
| SOS DP | $\bigO{n 2^n}$ | [6.20](../06-programacao-dinamica/sos.md#cod-sos) |
| Convex Hull Trick (monotônico) | $\bigO{n} \text{ amortizado}$ | [6.21](../06-programacao-dinamica/otimizacoes.md#cod-cht) |
| Li Chao tree | $\bigO{\log C}$ | [6.22](../06-programacao-dinamica/otimizacoes.md#cod-li-chao) |
| Otimização por divisão e conquista | $\bigO{k n \log n}$ | [6.23](../06-programacao-dinamica/otimizacoes.md#cod-dc-opt) |
| Otimização de Knuth | $\bigO{n^2}$ | [6.24](../06-programacao-dinamica/otimizacoes.md#cod-knuth) |
| Truque de Aliens | $\bigO{T \log C}$ | [6.25](../06-programacao-dinamica/otimizacoes.md#cod-aliens) |
| **Grafos** |  |  |
| BFS; BFS 0-1; DFS | $\bigO{n + m}$ | [7.1](../07-grafos/bfs.md#cod-bfs) |
| Ordenação topológica | $\bigO{n + m}$ | [7.6](../07-grafos/topologica.md#cod-topologica) |
| Dijkstra | $\bigO{(n + m) \log n}$ | [7.8](../07-grafos/menor-caminho.md#cod-dijkstra) |
| Bellman-Ford | $\bigO{n m}$ | [7.11](../07-grafos/menor-caminho.md#cod-bellman-ford) |
| Floyd-Warshall | $\bigO{n^3}$ | [7.12](../07-grafos/menor-caminho.md#cod-floyd) |
| Kruskal; Prim | $\bigO{m \log m}$ | [7.13](../07-grafos/agm.md#cod-kruskal) |
| SCC (Tarjan, Kosaraju) | $\bigO{n + m}$ | [7.15](../07-grafos/scc.md#cod-scc) |
| Pontes e articulações | $\bigO{n + m}$ | [7.17](../07-grafos/pontes.md#cod-pontes) |
| Block-cut tree (separação por vértice) | $\bigO{\log n} \text{ por consulta}$ | [7.18](../07-grafos/pontes.md#cod-block-cut) |
| 2-SAT | $\bigO{n + m}$ | [7.19](../07-grafos/2sat.md#cod-2sat) |
| Caminho euleriano (Hierholzer) | $\bigO{n + m}$ | [7.20](../07-grafos/euler.md#cod-euler) |
| Grafo funcional (binary lifting) | $\bigO{\log K} \text{ por consulta}$ | [7.21](../07-grafos/funcionais.md#cod-funcional) |
| **Árvores** |  |  |
| Diâmetro e centro | $\bigO{n}$ | [8.1](../08-arvores/propriedades.md#cod-arvore) |
| Euler tour | $\bigO{n}$ | [8.2](../08-arvores/euler-tour.md#cod-euler-tour) |
| LCA (binary lifting) | $\bigO{\log n} \text{ por consulta}$ | [8.3](../08-arvores/lca.md#cod-lca) |
| LCA (Euler tour + sparse table) | $\bigO{1} \text{ por consulta}$ | [8.4](../08-arvores/lca.md#cod-lca-rmq) |
| Árvore virtual | $\bigO{k \log n}$ | [8.8](../08-arvores/virtual.md#cod-arvore-virtual) |
| Mo em árvores | $\bigO{(n + q) \sqrt n}$ | [8.10](../08-arvores/mo.md#cod-mo-arvore) |
| Rerooting | $\bigO{n}$ | [8.11](../08-arvores/rerooting.md#cod-rerooting) |
| Small to large | $\bigO{n \log^2 n}$ | [8.12](../08-arvores/small-to-large.md#cod-small-to-large) |
| Heavy-light (HLD) | $\bigO{\log^2 n} \text{ por operação}$ | [8.13](../08-arvores/hld.md#cod-hld) |
| Decomposição em centroides | $\bigO{n \log n}$ | [8.15](../08-arvores/centroide.md#cod-centroide) |
| **Fluxo e emparelhamento** |  |  |
| Edmonds-Karp | $\bigO{V E^2}$ | [9.1](../09-fluxo-e-emparelhamento/edmonds-karp.md#cod-edmonds-karp) |
| Dinic | $\bigO{V^2 E}$ | [9.2](../09-fluxo-e-emparelhamento/dinic.md#cod-dinic) |
| Kuhn | $\bigO{V E}$ | [9.4](../09-fluxo-e-emparelhamento/emparelhamento.md#cod-kuhn) |
| Hopcroft-Karp | $\bigO{E \sqrt V}$ | [9.5](../09-fluxo-e-emparelhamento/emparelhamento.md#cod-hopcroft-karp) |
| Fluxo de custo mínimo | $\bigO{F \cdot E \log V}$ | [9.8](../09-fluxo-e-emparelhamento/custo-minimo.md#cod-mcmf) |
| Algoritmo húngaro | $\bigO{n^2 m}$ | [9.9](../09-fluxo-e-emparelhamento/hungaro.md#cod-hungaro) |
| Fluxo com demandas | $\text{um fluxo máximo}$ | [9.10](../09-fluxo-e-emparelhamento/modelagem.md#cod-demandas) |
| **Teoria dos números** |  |  |
| MDC; Euclides estendido | $\bigO{\log \min(a, b)}$ | [10.2](../10-teoria-dos-numeros/euclides-estendido.md#cod-euclides-estendido) |
| Inverso modular | $\bigO{\log m}$ | [10.3](../10-teoria-dos-numeros/modular.md#cod-inverso) |
| Crivo de Eratóstenes; crivo linear | $\bigO{n \log \log n}; \bigO{n}$ | [10.5](../10-teoria-dos-numeros/crivo.md#cod-crivo) |
| Crivo segmentado | $\bigO{(R - L) \log \log R + \sqrt R}$ | [10.6](../10-teoria-dos-numeros/crivo.md#cod-crivo-segmentado) |
| Fatoração por tentativa | $\bigO{\sqrt n}$ | [10.7](../10-teoria-dos-numeros/fatoracao.md#cod-fatoracao) |
| Phi de Euler | $\bigO{\sqrt n}$ | [10.8](../10-teoria-dos-numeros/phi.md#cod-phi) |
| Teorema chinês do resto | $\bigO{k \log M}$ | [10.9](../10-teoria-dos-numeros/crt.md#cod-crt) |
| Miller-Rabin | $\bigO{\log n} \text{ (7 bases)}$ | [10.10](../10-teoria-dos-numeros/primalidade.md#cod-miller-rabin) |
| Rho de Pollard | $\bigO{n^{1/4}} \text{ esperado}$ | [10.11](../10-teoria-dos-numeros/primalidade.md#cod-pollard) |
| Logaritmo discreto (BSGS) | $\bigO{\sqrt m}$ | [10.12](../10-teoria-dos-numeros/log-discreto.md#cod-log-discreto) |
| Raiz primitiva | $\bigO{\sqrt m}$ | [10.13](../10-teoria-dos-numeros/log-discreto.md#cod-raiz-primitiva) |
| Möbius; blocos de $\lfloor n/i \rfloor$ | $\bigO{n}; \bigO{\sqrt n}$ | [10.14](../10-teoria-dos-numeros/multiplicativas.md#cod-mobius) |
| **Combinatória** |  |  |
| Binomiais módulo primo | $\bigO{N}; \bigO{1} \text{ por consulta}$ | [11.2](../11-combinatoria-e-probabilidade/binomiais.md#cod-binomial) |
| Teorema de Lucas | $\bigO{p}; \bigO{\log_p n}$ | [11.3](../11-combinatoria-e-probabilidade/binomiais.md#cod-lucas) |
| Inclusão-exclusão | $\bigO{2^k k}$ | [11.4](../11-combinatoria-e-probabilidade/inclusao-exclusao.md#cod-inclusao-exclusao) |
| Catalan, Stirling, Bell | $\bigO{n^2}$ | [11.5](../11-combinatoria-e-probabilidade/sequencias.md#cod-sequencias) |
| Código de Prüfer | $\bigO{n}$ | [11.6](../11-combinatoria-e-probabilidade/sequencias.md#cod-prufer) |
| Lema de Burnside | $\bigO{\vert G\vert  \cdot n}$ | [11.7](../11-combinatoria-e-probabilidade/burnside.md#cod-burnside) |
| **Matrizes e polinômios** |  |  |
| Exponenciação de matrizes | $\bigO{k^3 \log n}$ | [12.1](../12-matrizes-e-polinomios/matrizes.md#cod-matriz) |
| Eliminação gaussiana | $\bigO{n^3}$ | [12.4](../12-matrizes-e-polinomios/gauss.md#cod-gauss-mod) |
| Kirchhoff (árvores geradoras) | $\bigO{n^3}$ | [12.5](../12-matrizes-e-polinomios/kirchhoff.md#cod-kirchhoff) |
| Base XOR | $\bigO{B} \text{ por inserção}$ | [12.6](../12-matrizes-e-polinomios/base-xor.md#cod-base-xor) |
| Interpolação de Lagrange | $\bigO{n^2}; \bigO{n} \text{ (pontos consecutivos)}$ | [12.7](../12-matrizes-e-polinomios/lagrange.md#cod-lagrange) |
| FFT; NTT | $\bigO{n \log n}$ | [12.8](../12-matrizes-e-polinomios/fft.md#cod-fft) |
| Multiplicação com módulo qualquer | $\bigO{n \log n}$ | [12.10](../12-matrizes-e-polinomios/ntt.md#cod-multiplica-mod) |
| **Teoria dos jogos** |  |  |
| Nim; Sprague-Grundy | $\bigO{n \cdot k}$ | [13.3](../13-teoria-dos-jogos/sprague-grundy.md#cod-grundy) |
| Jogos octais (Kayles) | $\bigO{n^2}$ | [13.5](../13-teoria-dos-jogos/classicos.md#cod-retirar-dividir) |
| Wythoff | $\bigO{\log^2 x}$ | [13.6](../13-teoria-dos-jogos/classicos.md#cod-wythoff) |
| Green Hackenbush | $\bigO{n + m}$ | [13.10](../13-teoria-dos-jogos/classicos.md#cod-hackenbush) |
| Minimax com poda alfa-beta | $\bigO{b^d}$ | [13.13](../13-teoria-dos-jogos/minimax.md#cod-minimax) |
| Retroanálise | $\bigO{n + m}$ | [13.14](../13-teoria-dos-jogos/minimax.md#cod-retroanalise) |
| **Strings** |  |  |
| Hashing | $\bigO{n}; \bigO{1} \text{ por substring}$ | [14.1](../14-strings/hashing.md#cod-hashing) |
| KMP (função de prefixo) | $\bigO{n + m}$ | [14.2](../14-strings/kmp.md#cod-kmp) |
| Função Z | $\bigO{n}$ | [14.5](../14-strings/z.md#cod-z) |
| Trie | $\bigO{L} \text{ por operação}$ | [14.6](../14-strings/trie.md#cod-trie) |
| Aho-Corasick | $\bigO{L \Sigma + \vert T\vert }$ | [14.7](../14-strings/aho-corasick.md#cod-aho-corasick) |
| Suffix array e LCP | $\bigO{n \log n}$ | [14.8](../14-strings/suffix-array.md#cod-suffix-array) |
| Autômato de sufixos | $\bigO{n \Sigma}$ | [14.9](../14-strings/suffix-automaton.md#cod-suffix-automaton) |
| Manacher | $\bigO{n}$ | [14.10](../14-strings/palindromos.md#cod-manacher) |
| Árvore de palíndromos | $\bigO{n}$ | [14.11](../14-strings/palindromos.md#cod-eertree) |
| Lyndon (Duval); rotação mínima | $\bigO{n}$ | [14.12](../14-strings/outros.md#cod-lyndon) |
| **Geometria** |  |  |
| Polígono: área, ponto dentro | $\bigO{n}$ | [15.6](../15-geometria/poligonos.md#cod-poligono) |
| Fecho convexo (Andrew) | $\bigO{n \log n}$ | [15.7](../15-geometria/fecho-convexo.md#cod-fecho) |
| Rotating calipers | $\bigO{n}$ | [15.8](../15-geometria/calipers.md#cod-calipers) |
| Par de pontos mais próximo | $\bigO{n \log n}$ | [15.10](../15-geometria/par-mais-proximo.md#cod-par-proximo) |
| Interseção de segmentos (varredura) | $\bigO{n \log n}$ | [15.11](../15-geometria/varredura.md#cod-intersecao-segmentos) |
| Área da união de retângulos | $\bigO{n \log n}$ | [15.13](../15-geometria/varredura.md#cod-uniao-retangulos) |
| Círculo mínimo (Welzl) | $\bigO{n} \text{ esperado}$ | [15.15](../15-geometria/circulos.md#cod-circulo-minimo) |
| Interseção de semiplanos | $\bigO{n \log n}$ | [15.16](../15-geometria/semiplanos.md#cod-semiplanos) |
| **Tópicos adicionais** |  |  |
| Busca binária paralela | $\bigO{(m + q) \log m}$ | [16.4](../16-topicos-adicionais/offline.md#cod-busca-paralela) |
| CDQ | $\bigO{n \log^2 n}$ | [16.5](../16-topicos-adicionais/offline.md#cod-cdq) |
| Quickselect | $\bigO{n} \text{ esperado}$ | [16.6](../16-topicos-adicionais/aleatorizacao.md#cod-aleatorio) |
| XOR hashing (paridades, cortes) | $\bigO{n + m}$ | [16.8](../16-topicos-adicionais/aleatorizacao.md#cod-xor-hash) |
| Freivalds | $\bigO{k n^2}$ | [16.9](../16-topicos-adicionais/aleatorizacao.md#cod-freivalds) |
| Bitset (soma de subconjuntos) | $\bigO{n S / 64}$ | [16.10](../16-topicos-adicionais/bitset.md#cod-bitset) |

<!-- apostila:fim -->

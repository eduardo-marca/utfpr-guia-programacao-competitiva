# Histórico de versões

O que entrou em cada versão da apostila e dos cadernos. O roteiro das
próximas está em [PLANO.md](PLANO.md). As tags das versões até a 2.3 (`v0.1`,
`v1.0`...) ficaram no repositório antigo da apostila; a release `pdfs`
sempre traz os PDFs do
último commit da `main`.

## 2.6 — 02/01/2027

### Apostila
- Quatro seções que só existiam no site, reescritas e com código testado (e
  no caderno completo): primeiros passos em C++ (2.1), consulta rápida da STL
  (2.10), Fibonacci e resultados clássicos (10.12) e geometria espacial
  (15.14). As outras seções do capítulo 2 andaram um número: a antiga 2.1 é a
  2.2, e assim por diante.

### Livro de exercícios
- Doze problemas novos nas listas dos capítulos 2, 10 e 15.

## 2.5 — 01/01/2027

### Apostila
- Caixa "Pratique esta seção" nas seções dos capítulos 5 a 16, com
  problemas que treinam cada técnica apresentada. No site, as trilhas usam
  os mesmos problemas.
- Mais de cinquenta exemplos com números e 43 figuras nas seções que só tinham
  texto e código.

### Livro de exercícios
- Sessenta e quatro problemas novos nas listas dos capítulos 5 a 16.

## 2.4 — 01/01/2027

### Apostila
- Capítulos 1 a 4 revistos para quem está começando: explicações mais
  completas, dezenas de exemplos passo a passo com números e vinte
  figuras novas, entre elas as das somas de prefixo em duas dimensões.
- Caixa "Pratique esta seção" no fim das seções desses capítulos: cada
  problema usa só o que já foi ensinado e diz qual técnica treina. A lista
  do fim do capítulo continua podendo exigir mais. No site, as trilhas usam
  os mesmos problemas.
- Códigos novos, com teste (e no caderno completo): fila de espera (Cap. 1);
  parênteses e emendar cordas (2); último verdadeiro na busca binária (3);
  busca completa, backtracking básico e menor número de pontos (4).
- Correção: o comentário do código de dois ponteiros dizia que as três
  funções são lineares; o 3SUM é quadrático.

### Livro de exercícios
- Quarenta e sete problemas novos nas listas dos capítulos 1 a 4.

## 2.3 — 26/12/2026

### Apostila
- Dez tópicos novos, com código testado (e no caderno completo): soma dos
  `k` maiores e mediana da janela, código de Gray (Cap. 3); mediana e soma
  de distâncias (4); dois caminhos simultâneos na DP (6); flood fill,
  Dijkstra com dois rótulos, arestas para tornar um grafo fortemente
  conexo (7); teorema de Hall (9); rotação de 45 graus e soma de Minkowski
  (15).
- Oito tópicos médios: blocos de raiz sobre as operações e merge de segment
  trees (Cap. 5); redução transitiva (7); árvore dentro de outra (8);
  carteiro chinês (9); soma de pisos (10); recorrência linear pelo
  polinômio característico (12); construção de subconjuntos (14).
- Slope trick (Cap. 6); árvore de reconstrução de Kruskal e isomorfismo de
  árvores, por hash e exato (8); convoluções XOR, AND e OR (12).

### Livro de exercícios
- Dez exercícios comentados: SBC 2022 N (Cap. 3), ABC 217 H (6), CSES *New
  Flight Routes* (7), Final 2022 F, CSES *Tree Isomorphism II* e Codeforces
  1416D (8), ACL *Floor Sum* (10), SBC 2022 K e ABC 212 H (12) e Final 2022
  G (15). Dezenove problemas novos nas listas por nível.

## 2.2 — 26/12/2026

### Livro de exercícios
- Primeira fase da Maratona SBC de 2026 comentada: ordem de ataque e
  solução testada dos 14 problemas.
- Finais Brasileiras de 2023 a 2026 comentadas: solução de 48 dos 50
  problemas e a ideia dos outros dois.
- Tabela "O que cai na Maratona": capítulo × prova, com os 102 problemas de
  2023 a 2026, e a comparação com a classificação dos 27 de 2022.
- Soluções das primeiras fases de 2023 a 2025 conferidas com os testes
  oficiais. Corrigido o G de 2024 (*Geografia dos Rios*), que errava
  alguns empates.

## 2.1 — 26/12/2026

### Apostila
- 14 figuras novas, em nove capítulos: intervalos e árvore de recursão
  (Cap. 4), Fenwick (5), BFS e Dijkstra (7), LCA e heavy-light (8), corte
  mínimo (9), crivo (10), princípio da reflexão (11), função de prefixo e
  Aho-Corasick (14), fecho convexo e varredura (15).
- Cap. 11: código de Prüfer, da árvore à sequência e de volta
  (`prufer.cpp`, também no caderno completo).
- Apêndice C: glossário português-inglês e expressões de enunciados.

### Processo
- `make ortografia`: verificação ortográfica dos textos e comentários,
  com dicionário do projeto; no CI, só como aviso.

## 2.0 — 22/12/2026

### Livro de exercícios: *Prática Comentada* (`pratica.pdf`)
- Volume novo, só para treino, com a numeração de capítulos da
  apostila. Cada um dos 16 capítulos traz um roteiro para reconhecer a
  técnica, problemas resolvidos com as ideias que falham, exercícios
  com dicas e soluções, exercícios de papel e a lista por nível.
- Trilhas de treino, do iniciante à Final Brasileira.
- Cinco simulados sem a técnica indicada, com gabarito separado.
- Primeiras fases da Maratona SBC de 2023, 2024 e 2025 comentadas:
  ordem de ataque e solução testada de 36 dos 38 problemas.
- Checklist de *upsolving*, com fichas para imprimir.

### Apostila
- Cada capítulo fica só com os problemas essenciais e aponta para a
  lista completa no livro de exercícios.
- Prefácio com o papel de cada um dos cinco PDFs.

## 1.2 — 13/12/2026

### Conteúdo
- Cap. 5: seção "Como adaptar a segment tree a um problema", com a
  receita do nó (junção, neutro, folha) e da marca (aplicação,
  composição, identidade), a segment tree genérica com lazy
  (`segtree-generica.cpp`, também no caderno compacto, no lugar da
  lazy de soma e atribuição), cinco exemplos (maior soma de subvetor,
  parênteses, hash com trocas, funções afins, mínimo com contagem) e a
  tabela de receitas, também no caderno completo.
- Cap. 13: seção "Jogos clássicos" (Kayles e jogos octais, Nim de
  Lasker, Wythoff exato até $10^{18}$, Fibonacci Nim, jogo de Euclides,
  Chomp, Green Hackenbush em grafos, Mock Turtles), Poker Nim e jogo de
  Northcott, seção de jogos partidários (Red-Blue Hackenbush), duas
  figuras e tabela de resultados (também no caderno completo).
- Cap. 7: block-cut tree enraizada ("todo caminho de a até b passa por
  c?" sem LCA), componentes 2-aresta-conexas e árvore de pontes.
- Cap. 8: árvore virtual (com o exemplo Kingdom and its Cities) e Mo em
  árvores (caminhos, pela sequência de entradas e saídas).
- Cap. 12: teorema de Kirchhoff (árvores geradoras e arborescências) e
  interpolação de Lagrange (geral e com pontos consecutivos, em O(n)).
- Cap. 11: fórmula de Cayley e variações; Cap. 7 aponta para Kirchhoff.
- Cap. 16: XOR hashing (subvetores com contagens pares, pontes e pares
  de arestas de corte) e o exemplo das subpermutações.

### Caderno e referência
- Tabela de armadilhas comuns (overflow, índices e bordas, ponto
  flutuante, STL) no Apêndice B e no fim do caderno compacto, que
  continua com 25 páginas.
- Resumo de complexidades do Apêndice B com as implementações novas;
  todas também no caderno completo.
- Índice remissivo com os termos novos (e entradas pelos nomes mais
  procurados: Wythoff, Lagrange, contagem de árvores geradoras).

### Processo
- `INSTRUCOES.md` enxugado (de ~500 para ~300 linhas): só as regras de
  escrita e de código; compilação rápida, cache e CI foram para o
  `README.md`, e o status por capítulo saiu (o `PLANO.md` acompanha o
  progresso).
- O CI compila e publica quatro PDFs: a versão de trabalho
  (`apostila.pdf`, com as caixas `\pendente`) só é gerada localmente.
- Este `CHANGELOG.md`.

## 1.1 — 13/12/2026

- Explicação das versões dos PDFs (README e prefácio): o que é cada uma
  e qual levar a cada fase.
- Figuras TikZ padronizadas (`config/figuras.tex`), legíveis em preto e
  branco; figuras existentes convertidas.
- Cap. 6: DP em dígitos ampliada (soma, versão iterativa, $k$-ésimo,
  blocos, dígitos binários, dois números).
- Apêndice B: fórmulas matemáticas (somas, contagem, álgebra, geometria,
  trigonometria), também nos dois cadernos.
- Cap. 15: representações e conversões de retas e círculos;
  trigonometria sem erros de sinal.
- `make verificar` compila todos os PDFs.

## 1.0 — 13/12/2026

- Revisão técnica de todos os capítulos (conteúdo e código).
- Problemas recomendados em todos os capítulos, incluindo problemas da
  Maratona SBC no beecrowd.
- Cap. 16: problemas ad hoc e construtivos.
- Apêndice B completo: números úteis e resumo de complexidades.
- Índice remissivo revisado; prefácio.
- Cadernos revisados: título nunca separado do código; compacto dentro
  das 25 páginas.

## 0.4 — 13/12/2026 (Fase 4: avançado)

- Estruturas de dados: segment tree persistente e dinâmica, merge sort
  tree, segment tree beats, treap e treap implícita.
- DP: SOS, Convex Hull Trick e Li Chao, D&C optimization, Knuth, Aliens
  trick.
- Árvores: HLD e decomposição em centroides.
- Fluxo: custo mínimo, húngaro, fluxo com demandas.
- Teoria dos números: Pollard rho, logaritmo discreto, raízes
  primitivas, Möbius.
- Combinatória: Burnside/Pólya. Polinômios: FFT e NTT.
- Strings: autômato de sufixos, eertree, rotação mínima e Lyndon.
- Geometria: semiplanos, círculo mínimo, união de retângulos.
- Tópicos adicionais: técnicas offline (busca binária paralela, CDQ) e
  otimizações de constante.
- Caderno completo, com todas as implementações; compilação incremental
  (testes só do que mudou, capítulo isolado, CI com cache).

## 0.3 — 13/12/2026 (Fase 3: intermediário)

- Estruturas de dados: lazy propagation, descida na segment tree,
  sqrt decomposition e Mo, DSU com rollback.
- DP em intervalos, bitmask, dígitos, árvores, probabilidade e
  esperança.
- Grafos: SCC, pontes e articulações, 2-SAT, caminho euleriano, grafos
  funcionais e binary lifting.
- Árvores: propriedades, diâmetro, Euler tour, LCA, rerooting, small to
  large.
- Fluxo máximo, corte mínimo, emparelhamento bipartido, König.
- Phi de Euler, CRT, Miller-Rabin; inclusão-exclusão, Catalan/Stirling,
  Lucas, valor esperado.
- Matrizes: exponenciação, eliminação gaussiana, base XOR.
- Strings: trie, Aho-Corasick, suffix array + LCP, Manacher.
- Geometria: rotating calipers, par mais próximo, varredura, ordenação
  angular, círculos.
- Jogos: variações de Nim, simetria, minimax e retroanálise.
- Tópicos adicionais: interativos, aleatorização, bitset.

## 0.2 — 12/12/2026 (Fase 2: núcleo da maratona)

- Estruturas de dados essenciais: pilha/fila monotônica, DSU, sparse
  table, Fenwick, segment tree.
- DP essencial (LIS, LCS, edição, troco, mochila).
- Grafos essenciais: BFS (e 0-1 BFS), DFS, ordenação topológica,
  Dijkstra, Bellman-Ford, Floyd-Warshall, Kruskal e Prim.
- Teoria dos números, combinatória, strings (hashing, KMP, Z),
  geometria básica e teoria dos jogos (Nim, Sprague-Grundy).
- Códigos copiados do PDF sem números de linha e anexados ao PDF.

## 0.1 — 12/12/2026 (Fases 0 e 1: fundamentos)

- Estrutura LaTeX, caderno de consulta, variações do PDF, índice
  remissivo e CI com publicação dos PDFs.
- Apêndice A (template, compilação, stress test) e Apêndice B (limites
  de complexidade e de tipos).
- Caps. 1 a 4: introdução, C++ e STL, técnicas fundamentais e
  paradigmas.

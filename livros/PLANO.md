# Plano do projeto

Roteiro de escrita da apostila, do caderno de consulta e do livro de
exercícios. As regras de *como* escrever estão em
[INSTRUCOES.md](INSTRUCOES.md); este arquivo diz *o que* fazer e *em que
ordem*. Marque `[x]` ao concluir um item (seção escrita,
códigos testados, `\pendente` removido, termos indexados).

## Princípios da ordem

1. **Valor para a prova primeiro.** Os tópicos que mais aparecem em maratonas
   vêm antes dos raros, para que a apostila e o caderno fiquem úteis cedo.
2. **Pré-requisitos antes.** Nada é usado antes de ser apresentado (ex.: DSU
   antes de Kruskal, segment tree antes de HLD, BFS antes de Dinic).
3. **Cada fase termina com uma versão utilizável**: PDF limpo, caderno
   atualizado e uma tag de versão (`v0.N`).

Prioridade dos tópicos: **P1** essencial (cai com frequência) · **P2**
importante · **P3** avançado (aparece em problemas mais difíceis).

---

## Fase 0 — Infraestrutura e decisões ✅

- [x] Estrutura LaTeX, capítulos em esqueleto, códigos testados (`make codigos`)
- [x] Caderno de consulta, variações do PDF e índice remissivo
- [x] GitHub Actions: testes, PDFs e release `ultima-versao`
- [x] PDFs dos livros em `referencias/livros/`, registrados no README da
      pasta e em `bibliografia.bib` (CP Handbook, CP4 livros 1 e 2,
      Almanaque BRUTE UDESC, Almanaque CPP)
- [x] Autores, equipe (PPCI) e instituição (UTFPR-TD) em `config/metadados.tex`
- [x] Regulamento da Maratona SBC 2026 lido e anotado em `INSTRUCOES.md`:
      material impresso livre nas fases brasileiras; **25 páginas** nas
      fases internacionais (limite do caderno, verificado por `make caderno`)
- [ ] ~~Licença do repositório~~ — **adiada** (decisão em 12/12/2026: sem
      licença por enquanto). O repositório ficou público em 30/12/2026, com
      a decisão ainda pendente. Enquanto isso, ver as restrições de fontes em
      `INSTRUCOES.md` (item 6).

## Fase 1 — Fundamentos → `v0.1` ✅

Objetivo: quem nunca competiu consegue começar a treinar com a apostila.

- [x] **Apêndice A — Ambiente de prova** (P1): explicação do template,
      script de compilação, script de *stress test* + gerador aleatório
- [x] **Cap. 1 — Introdução** (P1): todas as seções
- [x] **Cap. 2 — C++ e STL** (P1): todas as seções
- [x] **Cap. 3 — Técnicas fundamentais** (P1): complexidade, ordenação,
      prefixos, dois ponteiros, janela, busca binária e ternária, bits
- [x] **Cap. 4 — Paradigmas** (P1): busca completa, backtracking, gulosos,
      divisão e conquista; meet in the middle (P2)
- [x] **Apêndice B** — tabela de limites de complexidade e de tipos (P1)
- [x] Caderno: template, stress test, tabela de limites

## Fase 2 — Núcleo da maratona → `v0.2` ✅

Objetivo: cobrir o que resolve a maior parte dos problemas de uma regional.
Ao fim desta fase o **caderno já deve ser utilizável numa prova real**.

- [x] **Estruturas de dados** (P1): pilha/fila monotônica, DSU, sparse table,
      Fenwick, segment tree (recursiva e iterativa)
- [x] **Programação dinâmica** (P1): fundamentos, clássicos (LIS, LCS,
      edição, troco), mochila
- [x] **Grafos** (P1): representação, BFS (incl. 0-1 BFS), DFS, ordenação
      topológica e DP em DAG, Dijkstra, Bellman-Ford, Floyd-Warshall,
      Kruskal/Prim
- [x] **Teoria dos números** (P1): MDC/MMC, Euclides estendido, aritmética
      modular (exp. rápida, inverso, struct `Mint`), crivo, fatoração e divisores
- [x] **Combinatória** (P1): princípios de contagem, binomiais com fatoriais
      pré-calculados, stars and bars
- [x] **Strings** (P1): hashing, função de prefixo/KMP, função Z
- [x] **Geometria** (P1): precisão, ponto/vetor, orientação, retas e
      segmentos, área de polígono, ponto em polígono, fecho convexo
- [x] **Teoria dos jogos** (P1): posições P/N, Nim, Sprague-Grundy

## Fase 3 — Intermediário → `v0.3` ✅

- [x] **Estruturas de dados** (P2): lazy propagation, descida na segtree,
      sqrt decomposition e Mo, DSU com rollback
- [x] **DP** (P2): intervalos, bitmask, dígitos, DP em árvores, probabilidade
      e esperança
- [x] **Grafos** (P2): SCC (Tarjan/Kosaraju), pontes e articulações, 2-SAT,
      caminho euleriano, grafos funcionais e binary lifting
- [x] **Árvores** (P2): propriedades, diâmetro, Euler tour, LCA, rerooting,
      small to large
- [x] **Fluxo** (P2): conceitos, Dinic, corte mínimo, emparelhamento
      bipartido (Kuhn/Hopcroft-Karp), König
- [x] **Teoria dos números** (P2): phi de Euler, CRT, Miller-Rabin
- [x] **Combinatória** (P2): inclusão-exclusão, Catalan/Stirling, Lucas,
      valor esperado
- [x] **Matrizes** (P2): exponenciação de matrizes, eliminação gaussiana,
      base XOR
- [x] **Strings** (P2): trie, Aho-Corasick, suffix array + LCP, Manacher
- [x] **Geometria** (P2): rotating calipers, par mais próximo, varredura,
      ordenação angular, círculos
- [x] **Tópicos adicionais** (P2): interativos, aleatorização, bitset
- [x] **Jogos** (P2): variações de Nim, simetria, minimax/retroanálise

## Fase 4 — Avançado → `v0.4` ✅

- [x] **Estruturas de dados** (P3): segment tree persistente e dinâmica,
      merge sort tree, segment tree beats, treap e treap implícita
- [x] **DP** (P3): SOS, Convex Hull Trick / Li Chao, D&C optimization,
      Knuth, Aliens trick
- [x] **Árvores** (P3): HLD, decomposição em centroides
- [x] **Fluxo** (P3): min-cost max-flow, húngaro, fluxo com demandas
- [x] **Teoria dos números** (P3): Pollard rho, logaritmo discreto, raízes
      primitivas, Möbius
- [x] **Combinatória** (P3): Burnside/Pólya
- [x] **Polinômios** (P3): FFT, NTT
- [x] **Strings** (P3): suffix automaton, eertree, rotação mínima e
      fatoração de Lyndon (Duval)
- [x] **Geometria** (P3): interseção de semiplanos, círculo mínimo, união
      de retângulos
- [x] **Tópicos adicionais** (P3): técnicas offline (busca binária
      paralela, CDQ), otimizações de constante

## Fase 5 — Revisão e versão 1.0 → `v1.0`

- [x] Revisão técnica de cada capítulo por outra pessoa (conteúdo e código)
- [x] Problemas recomendados completos em todos os capítulos (incluindo
      problemas de maratonas SBC anteriores no beecrowd)
- [x] Apêndice B completo (números úteis, resumo de complexidades)
- [x] Cap. 16: seção de problemas ad hoc e construtivos (observação de
      padrões, invariantes, construções, simulação)
- [x] Caderno final revisado, dentro do limite de páginas do regulamento
- [x] Caderno completo revisado (títulos, ordem, quebras de código)
- [x] Imprimir um teste da apostila e dos dois cadernos e revisar no papel
      (legibilidade em preto e branco, quebras de página de código)
- [x] Índice remissivo revisado (termos faltando, sinônimos)
- [x] Prefácio escrito
- [x] Versão `1.0` em `config/metadados.tex` (depois da revisão e do teste
      impresso)

## Versão 1.1 → `v1.1`

- [x] Explicação das versões dos PDFs (README e prefácio): o que é cada
      uma, quando usar e qual levar a cada fase
- [x] Figuras TikZ padronizadas (`config/figuras.tex`), documentadas em
      `INSTRUCOES.md`; figuras existentes convertidas
- [x] Cap. 6: DP em dígitos ampliada (soma, iterativa com string,
      k-ésimo, blocos, dígitos binários, dois números)
- [x] Apêndice B: fórmulas matemáticas (somas, contagens, álgebra,
      geometria, trigonometria), também nos dois cadernos
- [x] Cap. 15: representações e conversões (reta e círculo) e
      trigonometria sem erros de sinal
- [x] Versão `1.1` em `config/metadados.tex`

## Versão 1.2 → `v1.2`

Ordem: processo primeiro (agiliza o resto), depois os pedidos de conteúdo,
os extras, o caderno e a release. Cada grupo vira um commit (ou PR).

### 1. Processo e instruções de agentes

- [x] **Enxugar e dividir `INSTRUCOES.md`**: ele fica só com regras
      (objetivo, requisitos de conteúdo, estrutura, padrões de escrita e
      código, figuras, macros, checklist). Os detalhes de compilação
      rápida, cache e CI (itens 4 e 8) vão para o `README.md`; o status
      por capítulo (item 11) sai, porque este arquivo já acompanha o
      progresso. Feito: de 497 para 306 linhas (de 30 KB para 16 KB),
      já que o `CLAUDE.md` carrega o arquivo inteiro em toda sessão.
- [x] Corrigir o que está desatualizado: item 12 (fala em "fases", todas
      concluídas → "item da versão atual do PLANO"), contagens fixas que
      envelhecem (78 códigos, 190 implementações, 53 páginas), licença
      explicada em dois lugares, comentário "Remova cada `\pendente`" no
      topo dos 16 `capitulo.tex` (não há mais nenhum `\pendente`)
- [x] Conferir que `AGENTS.md` e `CLAUDE.md` continuam só apontando para
      `INSTRUCOES.md` e que todo script, alvo do Makefile e pasta citados
      existem
- [ ] `.claude/settings.json` do projeto liberando os comandos de rotina
      (`make …`, `bash scripts/…`, `git status/diff/log`), para menos
      confirmações durante a escrita
      (adiado: permissões são escolha de quem escreve; no Claude Code, o
      comando `/fewer-permission-prompts` gera a lista)
- [x] CI e release: publicar 4 PDFs (sai o `apostila.pdf`, igual ao
      `apostila-limpo.pdf` sem pendências; continua no `make` local para
      quem escreve); ajustar README e prefácio
- [x] `CHANGELOG.md` de `v0.1` a `v1.2` (a partir das tags e deste plano)

### 2. Cap. 5 — Como adaptar a segment tree

- [x] Seção nova `sec:ed:segtree-adaptar`, depois da lazy e antes de
      "Variações": a receita (o que o nó guarda; `junta` associativa e a
      ordem dos operandos; elemento neutro; folha) e, com lazy, o que a
      marca representa, como ela age num nó agregado (precisa do
      tamanho?), composição fechada e marca identidade. Segment tree
      sobre índices × sobre valores (contagem, $k$-ésimo, compressão)
- [x] `segtree-generica.cpp`: lazy genérica parametrizada por `No` e
      `Marca` com `junta`/`aplica`/`compoe` (inspirada na ACL, CC0, com
      crédito). **Substitui a `segtree-lazy` no caderno compacto** (ela
      passa para `\codigocompleto`); conferir as 25 páginas
- [x] Exemplos, cada um com `.test.cpp` contra força bruta: maior soma de
      subvetor (nó com 4 campos), mínimo e quantidade de mínimos,
      parênteses (maior subsequência correta num intervalo), função afim
      $a x + b$ com soma (validar no *Range Affine Range Sum* do Library
      Checker), hash polinomial com atualização (palíndromo em
      intervalo); referência ao *Polynomial Queries* já existente.
      Feito sem enviar ao Library Checker: o teste roda o afim com
      $n = q = 5 \cdot 10^5$ localmente (0,4 s)
- [x] Tabela-resumo "problema → nó → junta → marca → composição" (também
      como resumo no caderno completo) e caixa `cuidado` com as
      armadilhas

### 3. Cap. 13 — Jogos clássicos

- [x] Fontes registradas em `bibliografia.bib` e `links.md` (só estudo):
      notas *Game Theory* de T. Ferguson (gratuitas), *Winning Ways*
      (Berlekamp, Conway e Guy), *Combinatorial Game Theory* (Siegel);
      CP4 livro 2 para o *Euclid's game*
- [x] Seção nova "Jogos clássicos", entre "Variações de Nim" e
      "Estratégias de simetria", com os itens abaixo
- [x] **Retirar e dividir**: Kayles (Grundy com divisão; período 12 para
      $n$ grande), Dawson's Kayles, Lasker's Nim (fórmula por $n \bmod
      4$) e `octal.cpp`, que calcula o Grundy de qualquer jogo octal pelo
      código (Kayles = 0.77). Dar o nome de Kayles ao "jogo dos pinos" da
      seção de simetria
- [x] **Wythoff**: P-posições $(\lfloor k\varphi \rfloor, \lfloor
      k\varphi^2 \rfloor)$, sequências de Beatty, jogada vencedora; código
      exato até $10^{18}$ (sem ponto flutuante); figura do tabuleiro
- [x] **Fibonacci Nim** (representação de Zeckendorf) e **Euclid's game**
- [x] **Northcott e Poker Nim**: subseções curtas em "Variações de Nim"
      (reduções a Nim)
- [x] **Chomp**: força bruta por diagramas de Young para tabuleiros
      pequenos e os casos resolvidos ($n \times n$, $2 \times n$); o roubo
      de estratégia continua na seção de estratégias, com referência
      cruzada
- [x] **Green Hackenbush**: bambus = Nim; árvores pelo princípio dos
      dois-pontos (Grundy = XOR de (filho + 1)); grafos pelo princípio da
      fusão, usando pontes (Cap. 7). `hackenbush.cpp` e figura
- [x] (P3) **Jogos partidários**, seção curta: Red-Blue Hackenbush e
      valores diádicos, com código para bambus vermelho-azuis
- [x] (P3) **Jogos de virar moedas**: Mock Turtles
- [x] Resumo `caderno/resumos/jogos.tex` (jogo → posições perdedoras ou
      Grundy); códigos e resumo no caderno completo; problemas
      recomendados novos

### 4. Extras — árvores e grafos (P2)

- [x] Block-cut tree (Cap. 7, depois de pontes e articulações)
- [x] Árvore virtual (Cap. 8, depois de LCA; usa a ordem do Euler tour)
- [x] Mo em árvores (Cap. 8, com referência ao Mo do Cap. 5)

### 5. Extras — matemática (P2)

- [x] Interpolação de Lagrange (Cap. 12): $O(n^2)$ no caso geral e $O(n)$
      com os pontos $0, 1, \ldots, n$ (somas de potências)
- [x] Teorema de Kirchhoff (Cap. 12, depois de Gauss; usa o determinante
      de `gauss-mod.cpp`; referências a partir dos Caps. 7 e 11)
- [x] XOR hashing (Cap. 16, em aleatorização; referência ao hashing do
      Cap. 14)

### 6. Caderno e fechamento

- [x] Resumo de armadilhas comuns no caderno
      (`caderno/resumos/armadilhas.tex`: *overflow*, indexação, precisão,
      casos de borda)
- [x] Todas as implementações novas em `caderno/conteudo.tex`; compacto
      com no máximo 25 páginas
- [x] Índice remissivo com os termos novos
- [x] Versão `1.2` em `config/metadados.tex`
- [x] Tag `v1.2` (no commit de fechamento, `72af379`)

## Versão 2.0 — Livro de exercícios → `v2.0`

Um terceiro volume, separado da apostila, só para **treino**: problemas
resolvidos e comentados, dicas em níveis e listas por dificuldade. A
apostila continua sendo a referência (teoria, código, um exemplo por
tópico) e o livro de exercícios pode ter explicações longas sem inchá-la.
Não vai para a prova: os cadernos de consulta não mudam.

Decisões já tomadas:
- **Os exemplos da apostila ficam** (o item 6 de `INSTRUCOES.md` exige um
  exemplo por tópico). Saem da apostila só os problemas resolvidos longos
  e as listas extensas de problemas (hoje são cerca de 440).
- **Nome sem "caderno"**, que já é o nome dos PDFs de consulta. Proposta:
  *Prática Comentada*, arquivo `pratica.tex` → `pratica.pdf`.
- **Enunciados resumidos com palavras próprias**, com link e ID (ex.:
  `CSES 1671`, `CF 1234D`); soluções escritas do zero, sem copiar
  editoriais (mesmas regras de fontes da apostila).
- **Sem teoria repetida nem código de biblioteca duplicado**: o livro
  aponta para a seção ou o código da apostila.

### 1. Infraestrutura

- [x] `pratica.tex` com o mesmo `config/` (estilos, caixas, figuras,
      `\codigo`) e as macros próprias em `config/pratica.tex`; alvo
      `make pratica` (pasta `build/pratica/`), incluído em `make todos`
      / `make verificar`, no CI e na release (`pratica.pdf`, marcado como
      em construção)
- [x] Pastas `pratica/NN-tema/` com a numeração dos capítulos;
      `problemas/<id>.tex` (um arquivo por problema) e `codigos/<id>.cpp`
      com `.in`/`.out` (`codigos/`, e não `solucoes/`, para o mesmo
      script de testes valer)
- [x] Formato do problema: `\dadosproblema{...}` e os blocos `enunciado`,
      `dicas` e `solucao` no mesmo arquivo, lido mais de uma vez com o
      pacote `comment` ligando ou desligando cada bloco: `\resolvido`
      (enunciado e solução no lugar) e `\exercicio` (enunciado no corpo;
      dicas e solução em `\dicasesolucoes`, no fim do capítulo, com as
      páginas de ida e volta). Sem `-shell-escape`
- [x] Soluções que usam uma estrutura da apostila trazem o comentário
      "Cole aqui …" e `#include "capitulos/.../dsu.cpp"` (o script de
      testes compila com `-iquote .`). `make codigos` cobre `pratica/`
- [x] Referências para a apostila com `\apostila{...}`: o pacote `xr` lê
      os rótulos da última compilação da apostila, juntados por
      `scripts/rotulos_apostila.sh`. Sem link para o outro PDF (o
      `xr-hyper` com o nome do arquivo estragava os rótulos do
      `cleveref`). Os capítulos herdam o número do capítulo da apostila
- [x] `\nivel{1..4}` (estrelas cheias e vazias) e `listaproblemas` /
      `\problemalista` com juiz, nível e técnica (vazia nas listas mistas)
- [x] Introdução "Como usar este livro" (estrutura, níveis, como usar as
      dicas) e Cap. 5 de exemplo com dois problemas de DSU (CSES 1666
      resolvido e 1676 como exercício) e uma lista curta
- [x] Regras do livro em `INSTRUCOES.md` (itens 3, 4, 5 e 8);
      compilação, CI e estrutura no `README.md`

### 2. Piloto: um capítulo completo

- [x] Cap. 6 (DP) com tudo do item 4: "Como reconhecer uma DP" (tabela
      sinal → suspeita → seção da apostila e receita do estado), 3
      resolvidos (CSES 1746, 1093, 1140), 4 exercícios com dicas (CSES
      1637, 1744, 2413 e Codeforces 455A), 2 exercícios de papel e a
      lista por nível com os outros 51 problemas do Cap. 6 da apostila.
      Os 7 códigos têm `.in`/`.out` e `.test.cpp` contra força bruta
- [x] Avaliar. Resultado:
      - **Tamanho:** 15 páginas para o capítulo (cerca de 700 linhas de
        LaTeX e 360 de C++). Resolvido: ~1,5 página; exercício: ~0,3
        página de enunciado e dicas mais ~0,8 de solução; lista de 51
        problemas: ~1,7 página. Com 16 capítulos neste formato, o livro
        teria cerca de 250 páginas
      - **Formato:** aprovado; enunciado em caixa, solução com "ideia que
        não funciona", estado, transição, exemplo, detalhes e código.
        Os exercícios de papel usam o mesmo formato (sem fonte)
      - **Ajustes feitos no modelo:** `scripts/teste_solucao.hpp` roda o
        `main` de uma solução com uma entrada dada (para os `.test.cpp`
        contra força bruta); `\apostila*` sem "da apostila", para tabelas
      - **Lições para os próximos capítulos:** (1) todo número do texto
        (exemplo, contraexemplo de guloso) é conferido por código: um
        contraexemplo escrito de cabeça estava errado e virou um
        `assert` no teste; (2) não repetir problemas que a apostila já
        resolve como exemplo; (3) conferir enunciado e limites no juiz
        (feito em 22/12/2026 para os do Codeforces; ver item 5); (4) o
        nível dos juízes sem *rating* (CSES, AtCoder, beecrowd) é
        estimado e o texto avisa
      - **Decidido na migração:** as listas por nível ficam no fim de
        cada capítulo, como no piloto. **Ainda a decidir:** se o livro
        ganha um índice de problemas por técnica

### 3. Migração das listas de problemas

- [x] Levar as listas de "Problemas recomendados" dos 16 capítulos para o
      livro, com nível, técnica e juiz: 439 problemas em
      `pratica/NN-nome/lista.tex` (os 14 capítulos que faltavam foram
      criados só com a lista). Ficam de fora os problemas usados como
      resolvido ou exercício no próprio capítulo. Níveis pelo *rating*
      do Codeforces; nos outros juízes, estimados
- [x] Na apostila, cada capítulo fica com 8 a 10 problemas essenciais
      (148 no total); a caixa `problemas` termina sozinha com a nota
      "mais problemas … no Capítulo N da *Prática Comentada*". Item 6 de
      `INSTRUCOES.md` atualizado

### 4. Conteúdo de cada capítulo (na ordem das fases da apostila)

- [x] **Como reconhecer**: sinais no enunciado e nos limites ($n \le 20$
      → bitmask; "menor $x$ tal que…" → busca binária na resposta)
- [x] **Problemas resolvidos comentados** (3 a 6): resumo e link,
      observações-chave, raciocínio com as **ideias erradas e por que
      falham**, solução, complexidade, código testado, variações
- [x] **Problemas com dicas em níveis**
- [x] **Exercícios de papel** com respostas (simular Dijkstra, calcular
      valores de Grundy, preencher a tabela de uma DP)
- [x] **Lista por nível** (★ a ★★★★), marcada com técnica e juiz

Capítulos (um por vez; o formato é o do piloto):
- [x] Cap. 6 — DP (piloto)
- [x] Cap. 3 — Técnicas fundamentais: "Como reconhecer a técnica"
      (tabela sinal → técnica e receita da busca binária na resposta), 3
      resolvidos (CSES 1084, 1662, 1085), 4 exercícios (Codeforces 276C,
      1398C, 371C, 578C), 2 de papel (prefixos à mão; "passa no
      tempo?"). Os 7 códigos têm `.test.cpp` contra força bruta, e os
      números dos exercícios de papel são conferidos em
      `papel-*.test.cpp`. Enunciados do Codeforces: ver item 5
- [x] Cap. 4 — Paradigmas: "Como escolher o paradigma" (tabela e
      roteiro para provar ou derrubar um guloso), 3 resolvidos (CSES
      2183, 1632 e Codeforces 888E), 4 exercícios (CSES 1074, 2205 e
      Codeforces 1201C, 1029C), 2 de papel (derrubar gulosos;
      recorrências à mão). Contraexemplos dos gulosos errados achados
      por busca e conferidos nos testes
- [x] Cap. 1 — Introdução: "Roteiro para ler um problema" (cinco
      perguntas e tabela de riscos), 3 resolvidos (CSES 1068, 1070,
      1071), 4 exercícios (CSES 1083 e Codeforces 4A, 1A, 71A), 2 de
      papel (vereditos; entradas que derrubam soluções erradas). A
      lista ganhou 6 problemas introdutórios (CSES e Codeforces). O
      beecrowd recusa acesso automático (Cachorros-Quentes ficou na
      lista)
- [x] Cap. 2 — C++ e STL: "Qual contêiner usar" (tabela "preciso de
      … uso …" e armadilhas), 3 resolvidos (CSES 1091, 1163, 2163), 4
      exercícios (Codeforces 1520D, 4C e CSES 1141, 1073), 2 de papel
      (o que o trecho imprime; custo escondido das operações). A lista
      ganhou 6 problemas do CSES. A solução comum do 4C com só um
      contador erra quando um nome sugerido é pedido literalmente; a
      do livro consulta o banco
- [x] Cap. 5 — Estruturas de dados: roteiro "Qual estrutura usar"
      (sinal → suspeita) e os truques de compressão e consultas
      offline, 4 resolvidos (CSES 1142, 1666, 1144, 1734), 5 exercícios
      (CSES 1676, 1651, 1749 e Codeforces 61E, 339D), 2 de papel
      (Fenwick à mão; qual estrutura)
- [x] Cap. 7 — Grafos: roteiro "Como modelar" (sinal → suspeita) e
      grafo de estados, 3 resolvidos (CSES 1194, 1195, 1673), 4
      exercícios (CSES 1668, 1669, 1202, 2076), 2 de papel (Dijkstra e
      pesos negativos; qual algoritmo de caminho mínimo). Problemas que
      aceitam qualquer resposta são testados com verificadores
- [x] Cap. 10 — Teoria dos números: roteiro (sinal → suspeita), 3
      resolvidos (CSES 1713, 1712, 2417), 4 exercícios (CSES 1095, 1081,
      2182 e Codeforces 1295D), 2 de papel (aritmética modular; contar
      divisores)
- [x] Cap. 11 — Combinatória e probabilidade: roteiro "Como contar", 3
      resolvidos (CSES 1716, 1717, 2064), 4 exercícios (CSES 1079, 1715,
      2185 e Codeforces 1312D), 2 de papel (contagem; esperança)
- [x] Cap. 13 — Teoria dos jogos: roteiro "Como atacar um jogo" e as
      três propriedades para verificar um palpite, 3 resolvidos (CSES
      1729, 1098, 1099), 4 exercícios (CSES 1730, 2208 e Codeforces
      1194D, 1537D), 2 de papel (Nim; Grundy à mão). Padrões conferidos
      contra a DP das posições
- [x] Cap. 14 — Strings: roteiro "Qual ferramenta" e os fatos de bordas
      e períodos, 3 resolvidos (CSES 1732, 1731, 1111), 4 exercícios
      (CSES 1753, 1733, 1110 e Codeforces 126B), 2 de papel (prefixo e
      Z à mão; colisões de hash)
- [x] Cap. 15 — Geometria: roteiro e checklist de casos degenerados, 3
      resolvidos (CSES 2192, 2193, 2195), 4 exercícios (CSES 2189, 2191,
      2194 e Codeforces 227A), 2 de papel (orientação; precisão). Tudo
      com inteiros; fecho com pontos colineares testado com verificador
- [x] Cap. 8 — Árvores: roteiro "subárvore, caminho ou todas as raízes",
      3 resolvidos (CSES 1136, 1138, 1133), 4 exercícios (CSES 1674,
      1131, 1688, 1139), 2 de papel (Euler tour; binary lifting). Sem
      recursão; gerador de árvores comum aos testes
- [x] Cap. 9 — Fluxo e emparelhamento: roteiro "Como modelar", 3
      resolvidos (CSES 1696, 1711, 2129), 2 exercícios (CSES 2130 e
      Codeforces 498C), 2 de papel (corte mínimo; König). Respostas
      livres testadas com verificadores e um fluxo de força bruta
- [x] Cap. 12 — Matrizes e polinômios: roteiro "Quando é álgebra", 3
      resolvidos (CSES 1722, 1723, 1724), 2 exercícios (Codeforces 185A,
      895C), 2 de papel (montar a matriz; base XOR)
- [x] Cap. 16 — Tópicos adicionais: roteiro "Quando nada se encaixa", 3
      resolvidos (CSES 1092, 1745, 2138), 4 exercícios (CSES 1754, 2162
      e Codeforces 1365B, 577B), 2 de papel (contar perguntas; achar o
      ciclo)

### 5. Partes gerais

- [x] **Listas mistas sem a técnica indicada** (como na prova): 5
      simulados (aquecimento, duas primeiras fases, duas finais) com
      problemas das listas dos capítulos, em ordem alfabética e com
      gabarito separado (`pratica/A-listas-mistas/`)
- [x] **Provas anteriores da Maratona SBC comentadas**: primeiras fases
      de 2023, 2024 e 2025, com ordem de ataque e solução testada de 36
      dos 38 problemas (`pratica/B-provas-sbc/`). Os que faltavam
      (2023 J, 2025 E, Final 2024 C e Final 2025 G) entraram em 30/12/2026,
      junto com dicas para todos os problemas
- [x] Conferir com o site os 26 enunciados do Codeforces escritos de
      memória: 24 conferidos em 22/12/2026, sem diferenças
- [x] Conferir com o site os 84 enunciados do CSES: feito em 22/12/2026.
      Corrigidos 4: 1666 (limite de $m$), 1723 (arestas repetidas), 2193
      (coordenadas até $10^9$) e 2194 (pontos distintos)
- [x] Conferir à mão os dois que o site não deixou ler: 4A (Cap. 1) e
      185A (Cap. 12). Conferidos pelo Eduardo em 26/12/2026, sem
      diferenças
- [x] **Trilhas de treino**: do iniciante à Final Brasileira, em cinco
      etapas com critério de saída, semana de treino e plano de oito
      semanas (`pratica/00-introducao/trilhas.tex`)
- [x] **Checklist de upsolving**: roteiro, códigos de motivo, ficha da
      prova e progresso por capítulo (`pratica/C-upsolving/`)
- [x] Versão `2.0` em `config/metadados.tex`, `CHANGELOG.md`, prefácio e
      README (o que é cada PDF)
- [x] Tag `v2.0` (no commit do merge, `f0bfa87`)

## Próximas versões: visão geral

Ordem escolhida em 26/12/2026. Situação de partida: todo código da
apostila tem teste, direto ou por meio de outro; 9 dos 16 capítulos não
têm nenhuma figura; o caderno compacto está nas 25 páginas do limite; e,
dos 38 problemas das primeiras fases de 2023 a 2025, só 2 pediam teoria
que a apostila não cobre (2023 J e 2025 E).

| Versão | Foco | Tamanho |
|---|---|---|
| 2.1 | Leitura: ortografia, figuras, glossário | Médio |
| 2.2 | Provas: 2026 e finais brasileiras | Grande |
| 2.3 | Tópicos novos, escolhidos pelas provas | Médio |

A 2.1 e a 2.2 devem sair antes da primeira fase de 2027 (a de 2026 foi em
29/08; a data de 2027 ainda precisa ser confirmada). A 2.3 vem depois da
2.2 porque as provas dizem quais tópicos valem a pena.

## Versão 2.1 — Leitura → `v2.1`

- [x] Verificação ortográfica (`make ortografia`): `aspell` pt_BR sobre os
      textos e os comentários dos códigos, com `scripts/dicionario.txt`
      para nomes, siglas e termos da área. No CI, só como aviso.
      Corrigidos `centróide` → "centroide" (Acordo de 1990) e um
      comentário sem acento
- [x] Figuras nos capítulos em que o desenho ajuda: escalonamento de
      intervalos e árvore de recursão (4), blocos da Fenwick (5), BFS por
      camadas e árvore do Dijkstra (7), LCA e heavy-light (8), corte
      mínimo e residual (9), crivo (10), princípio da reflexão (11),
      função de prefixo e Aho-Corasick (14), fecho convexo e varredura
      (15). Os Caps. 1, 2, 12 e 16 continuam sem figura
- [x] Glossário português ↔ inglês (Apêndice C), com as expressões comuns
      de enunciados
- [x] Cap. 11: código de Prüfer implementado e testado (`prufer.cpp`)
- [x] Versão `2.1` em `config/metadados.tex` e no `CHANGELOG.md`
- [ ] Imprimir uma amostra das figuras em preto e branco e revisar
- [x] Tag `v2.1` (no commit do merge)

## Versão 2.2 — Provas → `v2.2`

- [x] Primeira fase de 2026 comentada, no formato das outras três: os 14
      problemas, com solução testada contra força bruta (gym 106679)
- [x] Finais Brasileiras de 2024 e 2025: tabela, ordem de ataque e
      solução de 22 dos 24 problemas (2024 C e 2025 G, só com a ideia)
- [x] Finais Brasileiras de 2023 e de 2026: solução dos 13 problemas de cada
- [x] Conferir as soluções das primeiras fases de 2023 a 2025 com os
      arquivos de teste oficiais, publicados em
      `scorelatam.naquadah.com.br`: 35 das 36 passaram, e o G de 2024 foi
      corrigido (desempate pelo número do rio, e não pelo nome)
- [x] Tabela "o que cai na Maratona": capítulo × prova, no apêndice de
      provas da *Prática Comentada*
- [x] Rever o caderno compacto com essa tabela: sem trocas. Os algoritmos
      que se repetiram já estão nele, e o Kuhn basta onde usamos
      Hopcroft-Karp (testes oficiais do D da Final de 2024)
- [x] Classificação das duas provas de 2022 (27 problemas, sem soluções)
      para testar as conclusões da tabela: grafos não são só da primeira fase
- [x] Versão `2.2` em `config/metadados.tex` e no `CHANGELOG.md`
- [x] Tag `v2.2` (no commit do merge)

### Quando a organização publicar

Não seguram nenhuma versão:

- [ ] Arquivos de teste oficiais de 2026: conferir as 14 soluções da primeira
      fase e as 13 da Final. Até lá, dá para enviar ao juiz, com a conta de
      uma pessoa
- [ ] Regras de material de 2027 (ainda não publicadas em dezembro de 2026):
      atualizar `INSTRUCOES.md`, o Cap. 1 e o prefácio

## Versão 2.3 — Tópicos novos → `v2.3`

Entram só no caderno completo, salvo se a tabela da 2.2 indicar o
contrário. Escolha provisória, a rever com ela: nenhum tópico dos dois
primeiros grupos apareceu nas oito provas comentadas, e dos longos só o
diagrama de Voronoi (2023 J). Em 2022, a soma de Minkowski resolvia o G da
Final.

- [x] Primeiro grupo, curto e reaproveitável: slope trick (6), árvore de
      reconstrução de Kruskal (7 e 8), isomorfismo de árvores por hash
      (8), convolução XOR/AND/OR (12). A soma de Minkowski (15), que
      também era deste grupo, já entrou
- [x] Tópicos curtos e médios da fila abaixo
- [x] Cada tópico do primeiro grupo tem um exercício comentado na
      *Prática Comentada* (vale também para os próximos)
- [x] Versão `2.3` em `config/metadados.tex` e no `CHANGELOG.md`
- [ ] Tag `v2.3` (no commit do merge)

## Versão 2.4 — Capítulos iniciais → `v2.4`

Pedido do Eduardo em 01/01/2027: os capítulos 1 a 4 são os mais importantes
para quem nunca participou de uma maratona.

- [x] Explicações, exemplos e figuras dos capítulos 1 a 4
- [x] Caixa "Pratique esta seção", com problemas que só usam o que a seção
      ensinou
- [ ] Problema de busca binária em reais para a seção 3.6 (falta um que use
      só isso)
- [x] Levar a caixa aos capítulos 5 em diante (versão 2.5)

## Versão 2.5 — Capítulos 5 a 16 → `v2.5`

Pedido do Eduardo em 01/01/2027: a caixa "Pratique esta seção" nos outros
capítulos e melhorias gerais como as da 2.4, mais leves.

- [x] Caixa nas seções dos capítulos 5 a 16
- [x] Exemplos com números e figuras nas seções que não tinham
- [ ] Problemas de treino para interseção de semiplanos (15.13) e um mais
      exigente de rotating calipers (15.8), num juiz que aceite envio

## Versão 2.6 — Seções que só existiam no site → `v2.6`

Pedido do Eduardo em 02/01/2027: levar à apostila as quatro seções sem número
do site.

- [x] Primeiros passos em C++ (2.1) e consulta rápida da STL (2.10), revistas
- [x] Fibonacci e resultados clássicos (10.12)
- [x] Geometria espacial (15.14)

### Adiados, sem versão marcada

Decisão de 26/12/2026: não seguram a 2.3 e entram se houver demanda.

- [ ] Berlekamp-Massey, wavelet tree, árvore de dominadores
- [ ] Longos e raros: link-cut tree, emparelhamento geral (blossom),
      diagrama de Voronoi (os dois últimos também estão na fila abaixo)

### Fila de tópicos das provas e dos editoriais

Técnicas usadas nas dez provas da Maratona (2022 a 2026) ou nos 105
problemas dos Editoriais Comentados (ABC 480 a 491,
Codeforces Rounds 1130 e 1131 e Educational 196) que ainda **não têm
explicação na apostila**, conferido na 2.2. "F" é a Final Brasileira. A
versão de cada tópico se decide ao planejar a 2.3; a ordem abaixo é uma
sugestão, dos curtos e mais úteis aos longos.

**Curtos: um parágrafo ou código pequeno numa seção que já existe**

- [x] Mediana como ponto de menor soma de distâncias (4): ABC 489 F,
      ABC 490 G e Round 1131 D. A *Prática* já resolve *Stick Lengths*
      (CSES 1074), mas falta a teoria
- [x] Soma dos $k$ maiores numa janela, com dois `multiset` (3): 2022 N e,
      com dois heaps, 2023 H. Vale também para a mediana da janela
- [x] *Flood fill* e contagem de regiões na grade (7): 2022 C. A BFS em
      grade já existe
- [x] Menor número de arestas para tornar o grafo fortemente conexo,
      pelas fontes e sumidouros da condensação (7): 2022 H
- [x] Dijkstra com dois rótulos por vértice (7): 2023 D
- [x] Rotação de 45 graus, de Manhattan para Chebyshev (15): F2023 G
- [x] Código de Gray (3): 2026 L
- [x] Dois caminhos ao mesmo tempo na DP (6): F2025 I
- [x] Teorema de Hall (9): ABC 487 G

**Médios: subseção com código próprio**

- [x] Blocos de raiz sobre as operações, e não sobre o vetor (5): F2024 H
- [x] Recorrência linear pelo polinômio característico (12): 2022 K. A
      apostila só tem a versão com matrizes; combina com Berlekamp-Massey
- [x] Soma de Minkowski (15): F2022 G. Já estava no primeiro grupo
- [x] Soma de pisos, *floor sum* (10): ABC 488 G
- [x] Merge de segment trees (5 e 8): ABC 489 G
- [x] Construção de subconjuntos: DP em que o estado é um conjunto de
      estados de um autômato (6 ou 14): ABC 484 G
- [x] Redução transitiva de um DAG (7): Educational 196 F
- [x] Problema do carteiro chinês (7 e 9): ABC 486 G, com fluxo de custo
      mínimo
- [x] Subárvore isomorfa, com DP e emparelhamento (8 e 9): F2022 F.
      Combina com o isomorfismo por hash do primeiro grupo
- [ ] Penalização de Lagrange (*alien trick*): trocar "no máximo $K$
      grupos" por uma multa por grupo, com busca binária na multa (6):
      ABC 491 G

**Longos e raros: só se houver demanda**

- [ ] Varredura para localizar pontos em regiões (15): F2026 I
- [ ] Emparelhamento geral (9): ABC 482 G. A matriz de Tutte dá só o
      tamanho, com código bem menor que o do blossom
- [ ] Diagrama de Voronoi (15): 2023 J. A solução comentada traz a
      triangulação de Delaunay completa e testada; falta a seção no capítulo

**Como a fila cresce:** ao comentar uma prova ou um editorial, toda técnica
sem explicação na apostila entra aqui, com o capítulo e o problema de
origem.

---

## Melhorias de processo sugeridas

| Ideia | Benefício | Esforço |
|---|---|---|
| Uma *issue* no GitHub por seção, com *milestones* por fase | Acompanhar o progresso e dividir o trabalho entre pessoas | Baixo |
| Um *pull request* por seção | O CI valida códigos e PDF antes de entrar na `main` | Baixo |
| Validar códigos no [Library Checker](https://judge.yosupo.jp) ou CSES | Garante correção e desempenho reais, além dos testes locais | Médio |
| `.test.cpp` comparando com força bruta em entradas aleatórias | Pega erros que exemplos fixos não pegam | Médio |

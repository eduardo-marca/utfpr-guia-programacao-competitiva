# Instruções dos livros

**Fonte única das regras** da apostila, dos cadernos, da Prática Comentada e
dos Editoriais Comentados, para pessoas e agentes de IA (`CLAUDE.md` e
`AGENTS.md` só apontam para cá). Os caminhos e comandos são a partir de
`livros/`; as regras do site estão em
[Conteúdo do site](../docs/contribuir/conteudo.md). Leia antes de escrever ou
alterar um capítulo. O que fazer e em que ordem está em
[PLANO.md](PLANO.md); detalhes de compilação, cache e CI, no
[README.md](README.md).

---

## 1. Objetivo

Uma apostila em LaTeX, em **português do Brasil**, com os assuntos
importantes de programação competitiva para **Maratonas de Programação**
(SBC/ICPC): ideias, conceitos, funcionamento dos algoritmos, exemplos e
implementações. Ela tem **dois usos**, e ambos guiam a escrita:

1. **Treinamento**: explicações completas e didáticas, exemplos e listas
   de problemas.
2. **Consulta impressa em provas presenciais**, inclusive a Maratona
   oficial. Regras de material da Maratona SBC 2026
   ([regras](https://maratona.sbc.org.br/sobre/regras.html); confira a
   cada ano):
   - **Primeira fase e Final Brasileira:** qualquer material impresso,
     sem limite de páginas (a apostila e o `caderno-completo.pdf`);
   - **Fases internacionais:** um único PDF impresso de **até 25
     páginas** (o `caderno.pdf`);
   - nenhum material digital; linguagens C, C++, Python, Java e Kotlin.
     O caderno da primeira fase de 2026 informa C++20; a apostila segue em
     C++17 (item 7), que compila igual nele.

Consequências:
- legível **impresso em preto e branco**: cor nunca é a única forma de
  transmitir informação;
- códigos **prontos para digitar na prova**: completos, testados, com
  cabeçalho de uso e sem dependências escondidas;
- fácil de **encontrar** um algoritmo (sumário, Lista de Códigos, índice,
  referências cruzadas, títulos claros), com código, complexidade e
  armadilhas juntos.

## 2. Requisitos de conteúdo (obrigatórios)

1. **Cada capítulo aborda um tema** e cobre todos os seus assuntos
   principais.
2. Cada assunto tem **ideias principais**, **conceitos**,
   **funcionamento do algoritmo** e **implementação**.
3. **Algoritmo mencionado tem implementação** (ou referência cruzada a
   ela).
4. Implementações **em C++**. Outra linguagem só com motivo forte (ex.:
   `BigInteger`), justificado no texto.
5. Explicações **didáticas** em **ordem lógica**: do simples ao
   complexo; nada usado antes de apresentado, salvo com referência
   explícita.
6. **Idioma:** texto em português. Nomes de algoritmos e estruturas
   (*segment tree*, *Dijkstra*) e identificadores no código podem ficar
   em inglês; **comentários no código em português**.
7. **Fontes:** livros de `referencias/livros/` (lista no README da
   pasta) e sites de `referencias/links.md`. Outras fontes de qualidade
   valem, registradas em `links.md` e/ou `bibliografia.bib`.

## 3. Estrutura do projeto

```
apostila.tex                 ordem dos capítulos (\include)
caderno.tex                  cadernos de consulta (compacto e completo)
config/                      metadados (versão), pacotes, estilo, cores,
                             código, caixas, macros, figuras TikZ, capa
capitulos/
  00-prefacio/prefacio.tex
  NN-nome/capitulo.tex       texto do capítulo
  NN-nome/codigos/X.cpp      implementações (incluídas no PDF)
  NN-nome/codigos/X.test.cpp testes (não vão para o PDF)
  NN-nome/codigos/X.in, X.out entrada/saída esperada de um programa X.cpp
  NN-nome/figuras/           figuras grandes (criar quando precisar)
  NN-nome/tabelas/           tabelas usadas também no caderno (\input)
apendices/                   A (ambiente de prova), B (tabelas), C (glossário)
caderno/conteudo.tex         o que entra em cada caderno, em que ordem
caderno/resumos/*.tex        resumos (fórmulas, tabelas) só do caderno
pratica.tex                  livro de exercícios (Prática Comentada)
pratica/NN-nome/             capitulo.tex, problemas/<id>.tex e
                             codigos/<id>.cpp (+ .in/.out) de cada problema
editoriais.tex               livro dos contests (Editoriais Comentados)
editoriais/<id>/             contest.tex, problemas/<letra>.tex,
                             codigos/<letra>.cpp e testes/ de cada contest
referencias/                 bibliografia.bib, links.md, livros/ (PDFs locais)
scripts/                     prelude.hpp, dicionario.txt e scripts de verificação
```

| # | Pasta | Tema |
|---|---|---|
| 1 | `01-introducao` | Introdução à programação competitiva e à maratona |
| 2 | `02-cpp-e-stl` | C++ e STL |
| 3 | `03-tecnicas-fundamentais` | Complexidade, ordenação, prefixos, dois ponteiros, busca binária, bits |
| 4 | `04-paradigmas` | Busca completa, backtracking, meet in the middle, gulosos, divisão e conquista |
| 5 | `05-estruturas-de-dados` | DSU, sparse table, BIT, segment tree, sqrt/Mo, treap |
| 6 | `06-programacao-dinamica` | DP clássica até otimizações (CHT, D&C, Knuth) |
| 7 | `07-grafos` | BFS/DFS, caminhos mínimos, AGM, SCC, pontes, 2-SAT, Euler |
| 8 | `08-arvores` | LCA, Euler tour, rerooting, small to large, HLD, centroide, isomorfismo |
| 9 | `09-fluxo-e-emparelhamento` | Fluxo máximo, corte mínimo, emparelhamento, MCMF, húngaro |
| 10 | `10-teoria-dos-numeros` | MDC, aritmética modular, crivo, phi, CRT, Miller-Rabin, Möbius |
| 11 | `11-combinatoria-e-probabilidade` | Contagem, binomiais, inclusão-exclusão, Burnside, esperança |
| 12 | `12-matrizes-e-polinomios` | Exponenciação de matrizes, Gauss, base XOR, FFT/NTT, convolução XOR |
| 13 | `13-teoria-dos-jogos` | Jogos imparciais, Nim, Sprague-Grundy, jogos clássicos (Wythoff, Hackenbush), minimax |
| 14 | `14-strings` | Hashing, KMP, Z, trie, Aho-Corasick, suffix array/automaton, Manacher |
| 15 | `15-geometria` | Vetores, segmentos, polígonos, fecho convexo, varredura, círculos |
| 16 | `16-topicos-adicionais` | Interativos, técnicas offline, aleatorização, bitset, ad hoc |
| A | `A-ambiente-de-prova` | Template, compilação, stress test |
| B | `B-tabelas-de-referencia` | Tabelas de consulta rápida |
| C | `C-glossario` | Glossário português-inglês e expressões de enunciados |

## 4. Compilação

Requisitos: TeX Live (`latexmk`, `pdflatex`, `biber`) e `g++`.

| Comando | Uso |
|---|---|
| `make capitulo CAP=14` | Só o(s) capítulo(s) pedido(s), em segundos: **use durante a escrita** (`CAP="14 15"`, `CAP=A`, `CAP=grafos`) |
| `bash scripts/testar_codigos.sh capitulos/NN-nome` | Testa só os códigos de uma pasta |
| `make codigos` | Compila e testa os códigos que mudaram e lista os que faltam no caderno completo |
| `make caderno` | Caderno compacto; avisa se passar de 25 páginas |
| `make pratica` | Livro de exercícios (usa os rótulos da última compilação da apostila) |
| `make editoriais` | Editoriais Comentados (idem) |
| `make` | Apostila inteira (versão de trabalho, com as caixas `\pendente`) |
| `make ortografia` | Confere a ortografia (aspell); palavra nova correta entra em `scripts/dicionario.txt` |
| `make verificar` | `codigos` + todos os PDFs: **rode antes de cada commit** |

As demais variações (`make limpo`, `impressao`, `caderno-completo`,
`todos`, `watch`) e os detalhes de cache estão no README. As variações
são definidas na linha de comando, sem alterar arquivos; se algo precisar
ser diferente no papel, use `\ifversaoimpressao ... \fi`. Não use pacotes
que exijam `-shell-escape` (como `minted`).

## 5. Como adicionar conteúdo

### Capítulo
Crie `capitulos/NN-nome/capitulo.tex` (copie o cabeçalho de outro) e
`codigos/`; no início, `\chapter{...}`, `\label{cap:<id>}` e
`\diretoriocapitulo{NN-nome}`; acrescente o `\include` em `apostila.tex`
na posição lógica e atualize a tabela do item 3. O número no PDF vem da
ordem dos `\include` (não é preciso renumerar pastas).

### Seção
`\section{...}` + `\label{sec:<capitulo>:<id>}`. Capítulo com mais de
~1500 linhas: divida em `capitulos/NN-nome/secoes/<id>.tex` com `\input`.

### Código
1. `capitulos/NN-nome/codigos/<nome>.cpp` (minúsculas, hífen ou
   sublinhado).
2. No texto: `\codigo[label=cod:<nome>]{<nome>.cpp}{Legenda}`.
3. Sempre que possível, `<nome>.test.cpp` com `#include "<nome>.cpp"`,
   `main` e `assert`s, de preferência contra uma força bruta.
4. Programa de exemplo (com `main` próprio): `<nome>.in` (pode ser vazio)
   e `<nome>.out`, comparados com `diff -b`.
5. Scripts `.sh` passam por `bash -n`; um `<nome>.test.sh` é executado.

### Cadernos de consulta
Os cadernos (A4 paisagem, duas colunas, só código e resumos)
**reaproveitam os mesmos `.cpp`** — nunca duplique código. As duas versões
saem da mesma lista, `caderno/conteudo.tex`, dentro do tema
(`\secaocaderno{Tema}`) e na ordem da apostila:

- **Toda implementação nova entra lá**: essencial para a prova com
  `\codigocaderno{capitulos/NN-nome/codigos/x.cpp}{Título}` (nos dois
  cadernos); as demais com `\codigocompleto{...}{...}` (só no completo).
  Idem `\resumocompleto` e `\secaocompleto`. Título curto (uma linha).
- Resumos curtos em `caderno/resumos/<nome>.tex`, com
  `\resumocaderno{<nome>}{Título}`; se a tabela também aparece na
  apostila, deixe-a num arquivo próprio (`capitulos/NN-nome/tabelas/` ou
  `apendices/B-tabelas-de-referencia/tabelas/`) e use `\input` nos dois
  lugares.
- O **compacto tem no máximo 25 páginas**. Perto do limite, passe os
  códigos menos usados para `\codigocompleto`.

### Livro de exercícios
Volume de **treino** (não vai para a prova), com a numeração de
capítulos da apostila. Não repete teoria nem código de biblioteca: cita
a apostila com `\apostila{sec:...}`.

- Capítulo: `pratica/NN-nome/capitulo.tex`, começando com
  `\capitulopratica{cap:<id da apostila>}{Título}` e
  `\diretoriopratica{NN-nome}`, mais o `\include` em `pratica.tex`.
  Seções: problemas resolvidos (`\resolvido{id}`, que mostra também as
  dicas; escreva de duas a quatro, que também vão para o site), exercícios
  (`\exercicio{id}`), lista por nível (`\input{\dirpratica/lista}`,
  com um `listaproblemas` por nível) e, no fim, `\dicasesolucoes`.
  A lista tem todos os problemas recomendados do capítulo, menos os
  usados como resolvido ou exercício no próprio capítulo.
- Problema: `problemas/<id>.tex`, com id `juiz-código` em minúsculas
  (`cses-1676`, `cf-1234d`, `beecrowd-1001`, `sbc2023-a`). Começa com
  `\dadosproblema{titulo=…, fonte=…, url=…, nivel=1..4, tecnicas=…,
  teoria=sec:…}` e tem os blocos `enunciado`, `dicas` (itens, da
  direção geral à observação central) e `solucao`. Cada `\begin` e
  `\end` desses blocos fica sozinho na linha, sem recuo.
- **Enunciado resumido com palavras próprias** (limites incluídos);
  solução escrita do zero, sem copiar editoriais. Na solução: as
  observações, as ideias que não funcionam e por quê, a complexidade e
  o código.
- Código: `codigos/<id>.cpp`, programa completo com `.in`/`.out` (testado
  por `make codigos`). Para usar uma estrutura da apostila, inclua-a pelo
  caminho desde a raiz, com o comentário "Cole aqui …":
  `#include "capitulos/05-estruturas-de-dados/codigos/dsu.cpp"`.
  Sempre que possível, `<id>.test.cpp` contra uma força bruta, usando
  `scripts/teste_solucao.hpp` (`roda(entrada)` executa o `main` da
  solução); para isso o `main` não tem `return 0;` nem estado global.
- **Todo número do texto é conferido por código** (exemplos,
  contraexemplos de gulosos, valores de tabelas): de preferência um
  `assert` no `.test.cpp`.
- Exercício de papel: `\exercicio{papel-<nome>}`, sem `fonte` nem `url`
  (o cabeçalho mostra "Exercício de papel").
- Partes gerais: trilhas em `pratica/00-introducao/trilhas.tex`;
  apêndices em `pratica/<letra>-nome/` (listas mistas, provas da SBC,
  *upsolving*). Um
  simulado é um arquivo só com `\problemamisto`, em ordem alfabética,
  com problemas que já estão nas listas por nível (mesmos dados).
- Prova comentada (`pratica/B-provas-sbc/`): uma seção por prova, com a
  tabela em ordem de aceitos no Codeforces, a ordem de ataque e as
  soluções. Ids `sbcAAAA-x` (primeira fase) e `finalAAAA-x` (Final
  Brasileira, em ordem de aceitos no dia); os exemplos `.in`/`.out` são os
  da prova. Quando a organização publica os testes oficiais
  (`referencias/links.md`), confira a solução com eles. Prova nova entra
  também na tabela "O que cai na Maratona" (`temas.tex`). Todo o apêndice
  vai para o site, com as soluções: cada prova vira uma página de
  editoriais. Por isso a prova segue o formato das outras (seção "Primeira
  fase de AAAA" ou "Final de AAAA", endereço do gym no começo do capítulo ou
  de "A Final Brasileira", tabela e um `\resolvido` por problema). Técnica
  que a apostila ainda não explica entra na fila de tópicos do `PLANO.md`.
- Nível: ★ até 1200 no Codeforces; ★★ 1300–1600; ★★★ 1700–2000;
  ★★★★ 2100 ou mais.

### Editoriais Comentados
Livro dos contests, também só de treino. Cita a apostila com
`\apostila{sec:...}`, como o livro de exercícios.

1. Só contests encerrados. Confira enunciados e limites no juiz.
2. Copie a estrutura de `editoriais/abc488/` e acrescente o `\include` em
   `editoriais.tex`.
3. Em cada problema, siga a ordem documentada em `config/editoriais.tex`:
   dados, enunciado resumido, dicas, solução, complexidade, código, erros
   comuns, seção da apostila e testes.
4. Escreva com palavras próprias. Se consultar o editorial oficial, dê
   crédito e link.
5. `codigos/<letra>.cpp` é o programa completo, com os `#include`. Os
   exemplos oficiais ficam em `testes/<letra>-N.in` e `.out`; se o problema
   aceita mais de uma resposta, não crie o `.out`: o
   `testes/<letra>.test.cpp`, contra uma força bruta, verifica a saída. O
   `main` segue a regra do livro de exercícios (sem `return 0;` nem estado
   global).
6. Técnica que a apostila ainda não explica entra na fila de tópicos do
   `PLANO.md`.

### Onde escrever a solução de um problema
| O que é | Onde |
|---|---|
| Problema de um contest comentado inteiro | `editoriais/<id>/` |
| Prova da Maratona | `pratica/B-provas-sbc/` |
| Resolvido ou exercício de um capítulo do livro | `pratica/NN-nome/problemas/` |
| Problema das listas, explicado só no site | `docs/editoriais/problemas/`, na raiz do repositório |

Antes de escrever, procure o problema nos outros lugares. Alguns têm texto
na Prática e também no site: um erro corrigido em um deve ser corrigido no
outro.

### Figuras
TikZ, **sempre com os estilos de `config/figuras.tex`** (iguais em toda a
apostila e legíveis em preto e branco):

- grafos: `[grafo]` na `tikzpicture`, nós `vertice`, arestas `aresta` ou
  `arco` (dirigida), pesos `node[peso]`, destaque `caminho`;
- árvores: `[arvore]` (com `sibling distance` por nível); nós
  retangulares `noarvore` (ex.: *segment tree*);
- vetores: `\celulas{nome}{(x,y)}{3,1,4}` (células `nome-0`, `nome-1`…,
  com índices);
- geometria: `ponto`, `vetor`, `auxiliar`, `\eixos{xmin}{xmax}{ymin}{ymax}`;
- `destaque` (fundo cinza e traço grosso) e `rotulo` (anotações). Nunca
  só cor para diferenciar elementos.

Ambiente `figure` com `\caption` e `\label{fig:<capitulo>:<id>}`, citado
com `\cref`. Figuras grandes ou reaproveitadas vão em
`capitulos/NN-nome/figuras/<id>.tex` (com `\input`). Estilo novo: crie-o
em `config/figuras.tex` e documente-o no item 8.

### Pendências
`\pendente{texto}` marca conteúdo a escrever (caixa laranja na versão de
trabalho). **Remova-o ao concluir a seção.**

## 6. Padrão de escrita

### Ordem dentro de cada tópico
1. **Motivação**: um problema concreto.
2. **Ideia principal** (caixa `ideia`), em poucas linhas.
3. **Conceitos e definições** (`definicao`).
4. **Funcionamento**: passo a passo; pseudocódigo ou figura quando ajudar.
5. **Correção** (`teorema`, `lema`, `proof`): rigor suficiente, sem
   exagero.
6. **Complexidade**: `\complexidade{tempo}{memória}`.
7. **Implementação** (`\codigo`) e comentários sobre indexação e bordas.
8. **Exemplo** (caixa `exemplo`): simulação pequena ou problema resolvido.
9. **Variações**, **dicas** (`dica`) e **armadilhas** (`cuidado`).

**Exercícios da seção** (ambiente `praticasecao`, no fim da seção, por
enquanto nos capítulos 1 a 4): de 1 a 5 problemas que saem **só com o que
já foi ensinado até ali** e que, juntos, cobrem as técnicas da seção. Cada
`\praticar` diz o que o problema treina. O problema precisa estar também em
uma lista do livro de exercícios (ou resolvido nele), de onde o site tira o
nível. Problema que mistura outros assuntos fica só na lista do capítulo.

Cada capítulo começa com uma introdução (conteúdo e pré-requisitos) e
termina com **Problemas recomendados** (ambiente `problemas`): de 6 a 10
problemas essenciais, em ordem crescente de dificuldade (CSES,
Codeforces, AtCoder, beecrowd, maratonas anteriores). A caixa avisa
sozinha que a **lista completa**, por nível, está no capítulo de mesmo
número do livro de exercícios (`pratica/NN-nome/lista.tex`): problema
novo entra lá, com nível e técnica.

### Estilo
- Tom didático, frases diretas, "nós" ou impessoal.
- Os capítulos 1 a 4 são lidos por quem nunca competiu: todo algoritmo tem
  um exemplo com números, passo a passo, e uma figura quando ela ajudar.
- Nomes em inglês em itálico quando não forem nomes próprios (*sweep
  line*, algoritmo de Dijkstra). Termo consagrado em português: indique o
  original na primeira vez com `\ingles{...}`. Seja consistente no
  capítulo.
- Termo definido: `\termo{...}`; veredito: `\veredito{TLE}`.
- Matemática em modo matemático; complexidade com `\bigO{n \log n}`.
- Referências cruzadas com `\cref` (labels `cap:`, `sec:`, `cod:`,
  `fig:`, `tab:`); fontes com `\cite{chave}`.

### Índice remissivo
Todo algoritmo, estrutura, técnica e conceito importante entra no índice:
- onde é definido/implementado: `\indexardef{Dijkstra}` ou
  `\termoindice{...}`; em outros usos relevantes: `\indexar{Dijkstra}`;
- variações como subentradas: `\indexar{segment tree!lazy propagation}`;
- com acento, chave sem acento:
  `\indexardef{arvore geradora minima@árvore geradora mínima}`;
- pelo nome mais procurado; com dois nomes comuns, as duas entradas ou
  `\index{BIT|see{Fenwick tree}}`. Grafia consistente entre capítulos.

### Fontes e licença
O repositório é público e ainda **não tem licença** (decisão adiada).
Enquanto isso:
- **não copie texto** de livros ou sites: entenda e reescreva, com
  exemplos próprios;
- códigos podem ser adaptados de fontes CC0 (KACTL, ACL), com crédito em
  comentário;
- **não adapte trechos do cp-algorithms** (CC BY-SA obrigaria a apostila
  a ser CC BY-SA): use-o só como estudo;
- livros (CP4, Handbook) e cadernos de outras equipes são só estudo:
  nada de copiar texto, figuras ou códigos;
- cite sempre as fontes consultadas.

## 7. Padrão de código

- **C++17** (`g++ -std=c++17`). C++20 só se indispensável, com aviso.
- Os arquivos **não repetem o template**: assumem `bits/stdc++.h`,
  `using namespace std;` e as abreviações (`ll`, `ld`, `pii`, `vi`, `all`,
  `sz`…). Os testes injetam `scripts/prelude.hpp`, que deve ficar igual
  ao template do Apêndice A.
- Cada arquivo começa com um comentário curto: o que faz, complexidade e
  como usar (indexação, parâmetros).
- `struct`s reutilizáveis e funções autocontidas; sem variáveis globais
  escondidas nem macros obscuras (`#define int long long` não).
- Linhas de até **~80 colunas**.
- Código correto antes de curto: ele será digitado a partir do papel.
- Deve passar em `make codigos` sem avisos relevantes.
- Números de linha não entram na cópia a partir do PDF, e cada arquivo
  incluído com as macros `\codigo…` fica anexado à versão digital:
  basta usar as macros.

## 8. Ambientes e macros

| Uso | Comando |
|---|---|
| Ideia principal | `\begin{ideia}[título opcional] ... \end{ideia}` |
| Dica de prova | `\begin{dica} ... \end{dica}` |
| Armadilha | `\begin{cuidado} ... \end{cuidado}` |
| Exemplo | `\begin{exemplo}[título] ... \end{exemplo}` |
| Observação | `\begin{nota} ... \end{nota}` |
| Teoremas | `definicao`, `teorema`, `lema`, `corolario`, `proposicao`, `observacao`, `proof` |
| Código de arquivo | `\codigo[label=cod:x]{arquivo.cpp}{Legenda}` |
| Código de outra pasta | `\codigoarquivo{caminho/desde/a/raiz.cpp}{Legenda}` |
| Script / Makefile / texto | `\codigoshell`, `\codigomake`, `\codigotexto` (mesmos argumentos de `\codigo`) |
| Trecho curto no .tex | `\begin{codigocpp}[title={...}] ... \end{codigocpp}` |
| Terminal | `\begin{terminal} g++ -O2 a.cpp \end{terminal}` |
| Código em linha | `\cpp|v.push_back(x)|` |
| Complexidade | `\complexidade{\bigO{n\log n}}{\bigO{n}}` |
| Notação | `\bigO{}`, `\bigTheta{}`, `\floor{}`, `\ceil{}`, `\abs{}`, `\mdc`, `\Mod{m}` |
| Exercícios da seção | `\begin{praticasecao} \praticar{Nome}{url}{Juiz}{O que treina} \end{praticasecao}` |
| Problemas | `\begin{problemas} \problema{Nome}{url}{Juiz} \end{problemas}` |
| Pendência | `\pendente{o que falta escrever}` |
| Índice | `\indexardef{termo}`, `\termoindice{termo}`, `\indexar{termo!subtermo}` |
| Pseudocódigo | `algorithm` + `algorithmic` (rótulos em português) |
| Figura: estilos | `grafo`, `vertice`, `aresta`, `arco`, `peso`, `caminho`, `arvore`, `noarvore`, `celula`, `indice`, `ponto`, `vetor`, `auxiliar`, `rotulo`, `destaque` |
| Figura: vetor / eixos | `\celulas[estilo]{nome}{(x,y)}{a,b,c}`, `\eixos{xmin}{xmax}{ymin}{ymax}` |
| Caderno: código | `\codigocaderno[estilo]{caminho/desde/a/raiz.cpp}{Título}` (estilos `caderno`, `cadernoshell`, `cadernomake`, `cadernotexto`) |
| Caderno: só no completo | `\codigocompleto`, `\resumocompleto`, `\secaocompleto` |
| Caderno: resumo / tema | `\resumocaderno{arquivo}{Título}`, `\secaocaderno{Tema}` |
| Editoriais | `\contest`, `\problemaeditorial{D}`, `\dadoseditorial{...}` e os blocos de `config/editoriais.tex` |
| Prática: capítulo | `\capitulopratica{cap:ed}{Título}`, `\diretoriopratica{NN-nome}` |
| Prática: problemas | `\resolvido{id}`, `\exercicio{id}`, `\dicasesolucoes`; no arquivo, `\dadosproblema{...}` e os blocos `enunciado`, `dicas`, `solucao` |
| Prática: outros | `\apostila{sec:x}` (cita a apostila; `\apostila*` sem "da apostila", para tabelas), `\nivel{1..4}`, `listaproblemas` com `\problemalista{Nome}{url}{Juiz}{nível}{técnicas}` |
| Prática: simulados | `\simulado{arquivo}{Título}{duração}`, `\gabaritosimulados`; no arquivo, `\problemamisto{Nome}{url}{Juiz}{nível}{cap:ed}{técnica}` |

Macros novas vão em `config/comandos.tex` (as do livro de exercícios, em
`config/pratica.tex`; as dos editoriais, em `config/editoriais.tex`; as dos
dois, em `config/referencias.tex`) e são documentadas aqui.

## 9. Checklist ao concluir uma seção

- [ ] Segue a ordem do item 6 e os requisitos do item 2.
- [ ] Todo algoritmo citado tem implementação ou referência cruzada.
- [ ] Códigos com cabeçalho e `.test.cpp` quando possível.
- [ ] Implementações em `caderno/conteudo.tex`; compacto ≤ 25 páginas.
- [ ] Termos indexados (`\indexardef`); nenhum `\pendente` restante.
- [ ] Fontes citadas e registradas em `referencias/`.
- [ ] Problemas recomendados atualizados.
- [ ] `make ortografia` sem palavras desconhecidas.
- [ ] `make verificar` passa, sem referências `??`.
- [ ] `python scripts/importar.py`, na raiz, roda sem avisos (é o site).
- [ ] Item marcado `[x]` no `PLANO.md`.

## 10. Notas para agentes de IA

- Trabalhe nos itens da versão atual do [PLANO.md](PLANO.md), **um item
  (ou seção) por vez**, e marque-os ao concluir.
- Durante a escrita, compile só o capítulo e teste só a pasta dele
  (item 4); `make verificar` fica para o fim.
- Antes de escrever, consulte as fontes de `referencias/`.
- Não altere `config/` sem necessidade; macro ou ambiente novo é
  documentado no item 8.
- Não versione PDFs (de livros ou gerados) nem `build/`.
- O repositório é público, e o site é gerado destes arquivos no mesmo pull
  request (`scripts/importar.py`, na raiz). Seção nova ou renomeada muda
  também o menu e `docs/data/topicos.yml`: rode o script e inclua essas
  mudanças no commit.
- O dono do projeto liberou a publicação de toda a Prática Comentada em
  dezembro de 2026. No site, têm página as soluções das provas da Maratona,
  as dos capítulos 1 a 16 que não têm editorial em
  `docs/editoriais/problemas/` e os exercícios de papel. O comentário do
  começo do `.test.cpp` de cada solução vira a linha "Testes" da página:
  comece com "Compara", "Confere" ou "Verifica".
- Mantenha este arquivo atualizado quando as convenções mudarem.

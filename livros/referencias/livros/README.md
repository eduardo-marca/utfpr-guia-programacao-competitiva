# Livros de referência

Coloque nesta pasta os PDFs de livros de programação competitiva usados
como fonte da apostila. Use nomes de arquivo sem espaços, no formato
`autor-titulo-curto.pdf` (ex.: `laaksonen-cp-handbook.pdf`).

> Os PDFs **não são versionados no git** (ver `.gitignore`): muitos têm
> direitos autorais e são arquivos grandes. Mantenha só esta lista no
> repositório e guarde os arquivos localmente.

Ao adicionar um livro:

1. Copie o PDF para esta pasta.
2. Acrescente uma linha na tabela abaixo.
3. Crie a entrada correspondente em `../bibliografia.bib` (para poder usar `\cite`).

| Arquivo | Livro | Chave `.bib` | Observações / pontos fortes |
|---|---|---|---|
| `laaksonen-cp-handbook.pdf` | Laaksonen — *Competitive Programmer's Handbook* (rascunho de 03/07/2018, 296 p.) | `laaksonen-handbook` | Gratuito. Fundamentos claros e concisos; base do CSES. Boa referência para os caps. 1–8. |
| `halim-cp4-livro1.pdf` | Halim, Halim e Effendy — *Competitive Programming 4*, Livro 1 (2020, 329 p.) | `halim-cp4-1` | Introdução, estruturas de dados, paradigmas (busca completa, D&C, guloso, DP) e grafos. Muitas listas de problemas (UVa/Kattis). |
| `halim-cp4-livro2.pdf` | Halim, Halim e Effendy — *Competitive Programming 4*, Livro 2 (2020, 352 p.) | `halim-cp4-2` | Matemática, strings, geometria e tópicos avançados/raros. |
| `brute-udesc-almanaque.pdf` | BRUTE UDESC — *Almanaque de Códigos pra Maratona de Programação* (set. 2025, 119 p.) | `brute-udesc-almanaque` | Caderno de consulta brasileiro: C++, teoria, paradigmas, grafos, strings, geometria, matemática. Referência direta para o nosso `caderno.pdf`. |
| `farias-almanaque-cpp.pdf` | Henrique A. S. Farias — *Almanaque CPP* (33 p.) | `farias-almanaque-cpp` | Material em português: STL, bitmask, busca, estruturas de dados, strings, teoria dos números, combinatória. |
| — | Laaksonen — *Guide to Competitive Programming* (Springer) | `laaksonen-guide` | Versão ampliada do Handbook. |
| — | Sannemo — *Principles of Algorithmic Problem Solving* | `sannemo` | Gratuito (rascunho). Boa didática. |
| — | Skiena e Revilla — *Programming Challenges* | `skiena-challenges` | Clássico; problemas do UVa. |
| — | Cormen et al. — *Introduction to Algorithms* (CLRS) | `clrs` | Referência teórica e provas. |
| — | Kleinberg e Tardos — *Algorithm Design* | `kleinberg-tardos` | Gulosos, fluxo, DP com boas provas. |

<!-- Linhas com "—" na coluna Arquivo: livro sugerido cujo PDF ainda não está na pasta. -->

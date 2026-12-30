# Livros

[![livros](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/actions/workflows/livros.yml/badge.svg)](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/actions/workflows/livros.yml)

Os livros do projeto, em LaTeX, com o mesmo visual e os mesmos códigos
testados:

- a **apostila** de programação competitiva para Maratonas de Programação
  (SBC/ICPC): teoria, ideias principais, algoritmos e implementações em C++;
- os **cadernos de consulta**, para levar impressos à prova;
- a **Prática Comentada**, livro de exercícios com a numeração da apostila;
- os **Editoriais Comentados**, contests resolvidos passo a passo.

O texto daqui também vira o [site](https://eduardo-marca.github.io/utfpr-guia-programacao-competitiva/).
O mapa do repositório inteiro está no [README da raiz](../README.md). Os
comandos abaixo são para rodar dentro desta pasta (`cd livros`).

## Baixar os PDFs

Gerados automaticamente a cada push na `main` (última versão compilada).
Todos os arquivos também estão na página da
[release `pdfs`](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/releases/tag/pdfs).

| PDF | O que é | Use para |
|---|---|---|
| [**apostila-limpo.pdf**](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/releases/download/pdfs/apostila-limpo.pdf) | A apostila completa para ler na tela: links coloridos e clicáveis e os códigos anexados ao PDF (clique no nome do arquivo para abri-lo) | **Estudar e treinar** no computador ou no tablet |
| [**apostila-impressao.pdf**](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/releases/download/pdfs/apostila-impressao.pdf) | O mesmo conteúdo, preparado para o papel: frente e verso (margens alternadas), links sem cor e sem anexos | **Imprimir** a apostila para estudar ou levar às fases sem limite de páginas |
| [**caderno.pdf**](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/releases/download/pdfs/caderno.pdf) | Caderno de consulta compacto: A4 paisagem, duas colunas, fonte pequena; ambiente de prova, tabelas, fórmulas e os códigos essenciais, **sem explicações**, em até **25 páginas** | **Prova** nas fases com limite de 25 páginas (Latino-Americana e Mundial) |
| [**caderno-completo.pdf**](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/releases/download/pdfs/caderno-completo.pdf) | O caderno no mesmo formato compacto, mas com **todas** as implementações da apostila, sem limite de páginas | **Prova** nas fases sem limite (primeira fase e Final Brasileira), junto com a apostila impressa |
| [**pratica.pdf**](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/releases/download/pdfs/pratica.pdf) | *Prática Comentada*, o livro de exercícios: problemas resolvidos e comentados, exercícios com dicas e soluções e listas por nível, com a numeração de capítulos da apostila; e também trilhas de treino, simulados, provas da Maratona SBC comentadas e fichas de *upsolving* | **Treinar** cada assunto depois de estudá-lo na apostila (não é material de prova) |
| [**editoriais.pdf**](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/releases/download/pdfs/editoriais.pdf) | *Editoriais Comentados*: contests do AtCoder e do Codeforces, com dicas, solução, código e erros comuns de cada problema | **Entender** um problema de contest em que você travou (não é material de prova) |

### Qual levar para a prova?

Pelas regras da Maratona SBC (confira a cada ano):

- **Primeira fase e Final Brasileira** (qualquer material impresso, sem
  limite de páginas): a `apostila-impressao.pdf` para entender e adaptar
  um algoritmo, e o `caderno-completo.pdf` para achar e digitar um
  código rápido.
- **Fases internacionais** (um único PDF impresso de até 25 páginas): o
  `caderno.pdf`, que é feito exatamente para esse limite.
- Nenhuma fase permite material digital: leve tudo impresso.

Os cadernos não repetem código: os dois usam os mesmos arquivos `.cpp`
da apostila, que são compilados e testados automaticamente. Um código
corrigido na apostila sai corrigido em todos os PDFs.

## Compilar localmente

Requisitos: TeX Live (`latexmk`, `pdflatex`, `biber`) e `g++`; para
`make ortografia`, também `aspell` com os dicionários `pt_BR` e `en`.

```bash
make            # apostila.pdf (versão de trabalho, com as caixas \pendente)
make limpo      # apostila-limpo.pdf
make impressao  # apostila-impressao.pdf
make caderno    # caderno.pdf (até 25 páginas)
make caderno-completo  # caderno-completo.pdf (todas as implementações)
make pratica    # pratica.pdf (livro de exercícios; rode make antes)
make editoriais # editoriais.pdf (contests comentados; rode make antes)
make todos      # todos os PDFs (em paralelo; estes dois livros por último)
make capitulo CAP=14   # só o Cap. 14, em segundos (durante a escrita)
make codigos    # compila e testa os códigos C++ que mudaram
make ortografia # confere a ortografia dos textos
make verificar  # códigos + todos os PDFs (use antes de cada commit)
make watch      # recompila ao salvar (make watch CAP=14: só esses capítulos)
make clean      # remove arquivos gerados
```

O `apostila.pdf` é a versão de trabalho, para quem escreve: mostra em
caixas laranja o conteúdo marcado com `\pendente`. Ele não é publicado.

### Compilação rápida

- **Só um capítulo:** `make capitulo CAP=14` gera `apostila-capitulo.pdf`
  em poucos segundos (a apostila inteira leva bem mais). `CAP` aceita
  números (`CAP="14 15"`), letras de apêndice (`CAP=A`) ou parte do nome
  da pasta (`CAP=grafos`). A numeração, as páginas e as referências dos
  outros capítulos vêm da última compilação completa (`make`): rode-a de
  vez em quando e sempre antes do commit.
- **Códigos:** `make codigos` só testa o que mudou desde a última vez
  que passou: um arquivo é refeito se ele, algo que ele inclui
  (`#include "x.cpp"`), seu `.in`/`.out`, o prelúdio, as opções de
  compilação ou o próprio script mudarem (pelo conteúdo, não pela data).
  Falhas são sempre testadas de novo. O prelúdio é pré-compilado
  (`build/pch/`) e os testes rodam em paralelo. Para testar tudo:
  `SEM_CACHE=1 make codigos`; para limitar os processos:
  `JOBS=2 make codigos`. Para testar uma pasta:
  `bash scripts/testar_codigos.sh capitulos/14-strings`; um contest:
  `bash scripts/testar_codigos.sh editoriais/abc488`.
- **Variações:** `limpo`, `impressao` e `caderno-completo` não alteram
  arquivos: o Makefile define `\versaolimpa`, `\versaoimpressao` (ver
  `config/metadados.tex`) ou `\versaocadernocompleto` (ver
  `caderno/preambulo.tex`) na linha de comando. Cada variação tem sua
  pasta em `build/`, então compilar uma não força a recompilação das
  outras; sem alterações, qualquer `make` termina na hora.
- **Livro de exercícios e editoriais:** `make pratica` compila em
  `build/pratica/`, e `make editoriais`, em `build/editoriais/`.
  As referências à apostila (`\apostila{sec:...}`) usam os rótulos da
  última compilação dela, `make` ou `make limpo`, juntados por
  `scripts/rotulos_apostila.sh`; sem nenhuma, aparecem como `??`. Os
  capítulos da Prática recebem o número do capítulo correspondente da apostila.

### Integração contínua

O workflow `.github/workflows/livros.yml` roda nos pull requests e nos
pushes na `main` que mudam algo em `livros/`:

1. **`codigos`**: `make codigos` (falha se algum código não compilar ou
   algum teste falhar);
2. **ortografia**: `make ortografia`; só avisa, nunca falha;
3. **pdf**: compila as versões publicadas (apostila, cadernos e, depois
   da apostila, o livro de exercícios e os editoriais) num contêiner com TeX Live
   completo; os PDFs ficam como artefato da execução por 30 dias
   (os logs, no artefato `logs`, se a compilação falhar);
4. **publicar**: só em push na `main` e se `codigos` e `pdf` passarem;
   recria a release `pdfs` com os PDFs. Os links de download
   acima apontam para ela e não mudam.

Para gastar menos minutos, o workflow não roda quando só arquivos `.md`
mudam, e guarda caches entre execuções: o dos
testes (`build/testes`, `build/pch`) e o dos auxiliares do LaTeX
(`build/`). Os caches são conferidos pelo conteúdo dos arquivos; para
descartá-los, apague-os em *Actions → Caches* no GitHub.

### Site

O site é gerado destes mesmos arquivos por `scripts/importar.py`, na raiz do
repositório: teoria, códigos, figuras, listas por nível, simulados, "O que
cai na Maratona", provas comentadas e editoriais. O pull request que muda um
capítulo já traz a mudança nos PDFs e no site. Das soluções da Prática
Comentada, só as das provas têm página no site. Os detalhes estão em
[Conteúdo do site](../docs/contribuir/conteudo.md).

O Makefile chama os scripts com `bash scripts/...`, sem depender da
permissão de execução. Se um script precisar ser executável e o
repositório estiver num disco sem permissões Unix (exFAT/NTFS), use
`git update-index --chmod=+x arquivo.sh`.

## Estrutura

```
apostila.tex        arquivo principal (ordem dos capítulos)
caderno.tex         cadernos de consulta, compacto e completo
                    (o que entra: caderno/conteudo.tex)
pratica.tex         livro de exercícios (Prática Comentada)
editoriais.tex      Editoriais Comentados (um \include por contest)
config/             estilo, pacotes, macros e caixas
capitulos/NN-nome/  capitulo.tex + codigos/*.cpp
apendices/          template, ambiente de prova, tabelas
caderno/            layout e conteúdo do caderno de consulta
pratica/NN-nome/    capitulo.tex + problemas/*.tex + codigos/*.cpp
editoriais/<id>/    contest.tex + problemas/, codigos/ e testes/
referencias/        bibliografia.bib, links.md e livros/ (PDFs locais)
scripts/            testes dos códigos e ortografia
```

## Contribuir

Leia [INSTRUCOES.md](INSTRUCOES.md): ele define as regras de conteúdo, a
ordem de apresentação de cada tópico, os padrões de código e os
ambientes LaTeX disponíveis. O roteiro (o que entra em cada versão) está
em [PLANO.md](PLANO.md), e o histórico de versões em
[CHANGELOG.md](CHANGELOG.md).

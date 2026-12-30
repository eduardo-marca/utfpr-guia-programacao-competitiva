# Guia de Programação Competitiva UTFPR

Material de estudo do projeto de Programação Competitiva da UTFPR, em português, para a Maratona SBC e o ICPC: um site e quatro livros em PDF, com teoria, códigos em C++ testados e problemas comentados.

- **Site:** <https://eduardo-marca.github.io/utfpr-guia-programacao-competitiva/>
- **PDFs:** [apostila, cadernos de consulta, Prática Comentada e Editoriais Comentados](https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva/releases/tag/pdfs) ([qual usar](livros/README.md#baixar-os-pdfs))

## O que fica em cada pasta

| Pasta | Conteúdo |
|---|---|
| [`livros/`](livros/README.md) | os livros em LaTeX, com os códigos e os testes. É a fonte da teoria, dos códigos, das figuras e das listas que também aparecem no site |
| [`docs/`](docs/contribuir/conteudo.md) | o que é escrito só para o site: exemplos, animações, trilhas e editoriais próprios |
| `codigos/` | códigos dos editoriais próprios do site |
| `scripts/` | geração do site a partir de `livros/` |
| `firebase/` | regras da conta que sincroniza o progresso |

Cada coisa tem um lugar só. O que o site mostra dos livros é gerado e não fica no Git.

## Rodar no seu computador

Precisa de Python 3.12 ou mais novo e do [pandoc](https://pandoc.org/installing.html).

```bash
python -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
python scripts/importar.py --sem-figuras
mkdocs serve
```

Abra <http://127.0.0.1:8000>. Sem `--sem-figuras`, o script também desenha as figuras dos livros; para isso, precisa do TeX Live e do poppler.

Para compilar os PDFs, veja o [README dos livros](livros/README.md#compilar-localmente).

## Como contribuir

[Conteúdo do site](docs/contribuir/conteudo.md) mostra onde corrigir cada coisa. As regras de escrita dos livros estão em [INSTRUCOES.md](livros/INSTRUCOES.md), e os outros guias, em [`docs/contribuir`](docs/contribuir/index.md).

O site e os PDFs são publicados quando uma mudança entra na branch `main`.

# Instalação

Este guia tem como objetivo mostrar como instalar, configurar e rodar o repositório localmente.

## Pré-requisitos

- Git
- Python 3.12+
- [pandoc](https://pandoc.org/installing.html)
- TeX Live e poppler, só para desenhar as figuras dos livros e compilar os PDFs
- IDE (por exemplo, VS Code)

## Clonando o Repositório

```bash
git clone https://github.com/eduardo-marca/utfpr-guia-programacao-competitiva
cd utfpr-guia-programacao-competitiva
```

## Criando Ambiente Virtual

Esse repositório utiliza um ambiente virtual python.

### Linux

```bash
python -m venv .venv
source .venv/bin/activate
```

### Windows (Não Testado)

```bash
python -m venv .venv
.venv\Scripts\activate
```

### Instalando dependências

```bash
pip install -r requirements.txt
```

## Gerar as páginas dos livros

A teoria, os códigos e as listas do site vêm da pasta `livros/`. Antes de abrir o site pela primeira vez, gere essas páginas:

```bash
python scripts/importar.py --sem-figuras
```

Rode de novo depois de um `git pull` ou de mudar algo em `livros/`. Sem `--sem-figuras`, o script também desenha as figuras.

## Executar localmente

```bash
mkdocs serve
```

Abra:

http://127.0.0.1:8000

## Testando

Tente editar o arquivo `docs/index.md` e salvar para testar se o site local atualiza automaticamente.

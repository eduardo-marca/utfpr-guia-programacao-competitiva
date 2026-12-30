# Instruções para agentes

O repositório tem o site (`docs/`, MkDocs) e os livros em LaTeX (`livros/`), que são a fonte de boa parte do site. Antes de mudar algo, leia o guia da parte em que vai mexer:

- **livros** (teoria, códigos, figuras, listas, Prática Comentada, Editoriais Comentados): [livros/INSTRUCOES.md](livros/INSTRUCOES.md);
- **site** (exemplos, animações, trilhas, editoriais próprios): [docs/contribuir/conteudo.md](docs/contribuir/conteudo.md).

Regras gerais:

- Corrija sempre na fonte. O que `scripts/importar.py` gera está no `.gitignore` e é refeito a cada build.
- Depois de mudar `livros/`, rode `python scripts/importar.py`. Se ele mudar arquivos que estão no Git (menu, `docs/data/topicos.yml`, título de página), inclua-os no commit.
- O repositório é público: um push já publica o conteúdo, mesmo antes do merge.
- Merge na `main` publica o site e os PDFs.

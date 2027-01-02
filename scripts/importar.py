#!/usr/bin/env python3
"""Gera, a partir de livros/, a parte do site que vem dos livros.

Uso, a partir da raiz do repositório:

    python scripts/importar.py                 # tudo
    python scripts/importar.py --sem-figuras   # sem desenhar figuras novas

Rode antes do primeiro "mkdocs serve" e depois de mudar algo em livros/. O
GitHub Actions roda sozinho a cada pull request e a cada publicação.

Precisa do pandoc. Para as figuras, também de pdflatex e pdftocairo; só as que
mudaram são desenhadas de novo. O que vai para onde está no começo de
importar_apostila.py, importar_provas.py, importar_pratica.py e
importar_editoriais.py.
"""

import argparse
import os
import shutil
import sys

import importar_apostila
import importar_editoriais
import importar_pratica
import importar_provas


def main():
    args = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    args.add_argument("--sem-figuras", action="store_true", help="não desenha as figuras que mudaram")
    op = args.parse_args()
    if not shutil.which("pandoc"):
        sys.exit("Falta o pandoc (Debian/Ubuntu: sudo apt install pandoc).")
    if not op.sem_figuras and not (shutil.which("pdflatex") and shutil.which("pdftocairo")):
        sys.exit("Faltam o pdflatex (TeX Live) e o pdftocairo (poppler), que desenham as figuras. "
                 "Para ver o site sem as figuras dos livros, use --sem-figuras.")

    capitulos, refs = importar_apostila.le_capitulos()
    figuras, avisos = {}, []
    for modulo in (importar_apostila, importar_provas, importar_pratica, importar_editoriais):
        novas, novos = modulo.importa(capitulos, refs)
        figuras |= novas
        avisos += novos
    faltam, novos = importar_apostila.publica_figuras(figuras, op.sem_figuras)
    avisos += novos
    if op.sem_figuras and faltam:
        print(f"{len(faltam)} figuras a desenhar")
    if saida := os.environ.get("GITHUB_OUTPUT"):
        with open(saida, "a", encoding="utf-8") as f:
            f.write(f"figuras={len(faltam)}\n")
    for aviso in avisos:
        print("aviso:", aviso, file=sys.stderr)
    if avisos:
        sys.exit(1)


if __name__ == "__main__":
    main()

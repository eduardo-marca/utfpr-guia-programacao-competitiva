"""Põe nas páginas o texto que vem de livros/, durante o build.

Em docs/, a página tem só os dois comentários no lugar do texto; ele fica em
gerado/paginas/, gravado por scripts/importar.py. Este hook é o primeiro, para
os outros já encontrarem a página completa.
"""

import re
from pathlib import Path

from mkdocs.exceptions import PluginError

TEXTOS = Path(__file__).resolve().parents[1] / "gerado" / "paginas"
LUGAR = re.compile(r"<!-- apostila:inicio -->\n+<!-- apostila:fim -->")


def on_config(config):
    if not TEXTOS.is_dir():
        raise PluginError("O texto dos livros ainda não foi gerado: rode python scripts/importar.py")
    return config


def on_serve(server, *, config, builder):
    server.watch(str(TEXTOS))
    return server


def on_page_markdown(markdown, *, page, config, files):
    # o guia de contribuição mostra os dois comentários como exemplo
    if page.file.src_uri.startswith("contribuir/") or not LUGAR.search(markdown):
        return markdown
    texto = TEXTOS / page.file.src_uri
    if not texto.exists():
        raise PluginError(f"Falta o texto de {page.file.src_uri}: rode python scripts/importar.py")
    return LUGAR.sub(lambda m: f"<!-- apostila:inicio -->\n\n{texto.read_text(encoding='utf-8')}\n<!-- apostila:fim -->", markdown, count=1)

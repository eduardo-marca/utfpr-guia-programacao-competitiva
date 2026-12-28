"""Leva cada animação para junto da explicação, na montagem do site.

O texto da apostila é regravado a cada importação, então a animação não pode
ser escrita no meio dele. A página diz, fora do trecho importado, onde ela
deve aparecer:

    <!-- animacao:prim antes:cod-prim -->             antes do elemento com esse id
    <!-- animacao:lca antes:"## Euler tour" -->      antes da linha que começa assim

Se o lugar não existir mais, a animação fica onde o comentário está e a
montagem avisa.
"""

import logging
import re

aviso = logging.getLogger("mkdocs.hooks")
PEDIDO = re.compile(r'<!-- animacao:([\w-]+) antes:(?:"([^"\n]+)"|([\w-]+)) -->\n*')


def _lugar(markdown, inicio, ident):
    if inicio:
        padrao = "^" + re.escape(inicio)
    else:
        padrao = rf'^(?:.*\bid="{re.escape(ident)}"|#+ .*#{re.escape(ident)}[ }}])'
    return re.search(padrao, markdown, re.M)


def on_page_markdown(markdown, *, page, config, files):
    for nome, inicio, ident in PEDIDO.findall(markdown):
        pedido = next(m for m in PEDIDO.finditer(markdown) if m[1] == nome)
        marca = f"<!-- animacao:{nome} -->\n\n"
        sem = markdown[:pedido.start()] + markdown[pedido.end():]
        if lugar := _lugar(sem, inicio, ident):
            markdown = sem[:lugar.start()] + marca + sem[lugar.start():]
        else:
            aviso.warning("%s: a animação %s procura %r, que não existe na página", page.file.src_uri, nome, inicio or ident)
            markdown = markdown[:pedido.start()] + marca + markdown[pedido.end():]
    # o atalho do topo da página leva à primeira
    return re.sub(r"^<!-- animacao:", '<a id="animacao" class="ancora"></a>\n\n<!-- animacao:', markdown, count=1, flags=re.M)

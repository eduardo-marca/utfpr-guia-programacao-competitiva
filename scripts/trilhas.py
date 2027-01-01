"""Trilha com progresso e página de treino, montadas de docs/data/trilhas.yml.

Usado por site_hooks.py, que entrega os dados e a função que desenha um
problema: assim, o que mudar na lista de problemas também muda aqui.

- <!-- trilha:N -->   tópicos e problemas recomendados da etapa N
- <!-- treino -->     sorteio, revisão e cópia do progresso (docs/javascripts/treino.js)
"""

import re
from html import escape

POR_TOPICO = 3
DIFICULDADES = {1: "Iniciante", 2: "Fácil", 3: "Médio", 4: "Difícil"}


def paginas(etapa):
    return [k for grupo in etapa["grupos"].values() for k in grupo]


def confere(trilhas, topicos):
    vistas = set()
    for n, etapa in enumerate(trilhas["etapas"], 1):
        if etapa.get("nivel") not in DIFICULDADES:
            raise ValueError(f"trilhas.yml: a etapa {n} precisa de nivel de 1 a 4.")
        for k in paginas(etapa):
            if k not in topicos:
                raise ValueError(f"trilhas.yml: a página '{k}' (etapa {n}) não está em topicos.yml.")
            if k in vistas:
                raise ValueError(f"trilhas.yml: a página '{k}' aparece duas vezes.")
            vistas.add(k)
    for k in trilhas.get("problemas") or {}:
        if k not in vistas:
            raise ValueError(f"trilhas.yml: problemas de '{k}', que não está em nenhuma etapa.")


def recomendados(trilhas, da_pagina, procura):
    """Problemas de cada página da trilha, sem repetir entre páginas."""
    manuais = trilhas.get("problemas") or {}
    escolha = {}
    for k, urls in manuais.items():
        disponiveis = {p["url"]: p for p in da_pagina(k)}
        escolha[k] = [disponiveis.get(u) or procura(u) for u in urls]
        if None in escolha[k]:
            raise ValueError(f"trilhas.yml: problema de '{k}' que não está na lista: {urls[escolha[k].index(None)]}")
    usados = {p["url"] for ps in escolha.values() for p in ps}
    for etapa in trilhas["etapas"]:
        for k in paginas(etapa):
            if k in escolha:
                continue
            livres = [p for p in da_pagina(k) if p["url"] not in usados]
            no_nivel = [p for p in livres if p["nivel"] <= etapa["nivel"]]
            # tópico que só tem problemas mais difíceis: um deles, para não ficar sem prática
            da_secao = [p for p in no_nivel if p.get("da_secao")]
            ps = da_secao or sorted(no_nivel, key=lambda p: (not p.get("essencial"), p["nivel"]))[:POR_TOPICO] or livres[:1]
            escolha[k] = sorted(ps, key=lambda p: p["nivel"])
            usados.update(p["url"] for p in ps)
    return escolha


def _titulo(chave, capitulos, topicos):
    pasta, slug = chave.split("/")
    cap = next(c for c in capitulos if c["pasta"] == pasta)
    secao = next((s for s in cap["secoes"] if s["slug"] == slug), None)
    if secao:
        return f'{secao["numero"]} {secao["titulo"]}'
    return topicos[chave].get("titulo") or slug.replace("-", " ").capitalize()


def _etapa(n, base, trilhas, escolha, site):
    partes = []
    for grupo, chaves in trilhas["etapas"][n - 1]["grupos"].items():
        itens = []
        for k in chaves:
            titulo = escape(_titulo(k, site.capitulos, site.topicos))
            ps = escolha[k]
            corpo = (f'<a class="passo__titulo" href="{base}{k}/">{titulo}</a>'
                     f'<span class="passo__resumo">{escape(site.topicos[k]["resumo"])}</span>')
            if ps:
                nome = "1 problema" if len(ps) == 1 else f"{len(ps)} problemas"
                corpo += (f'<details class="passo__problemas"><summary data-total="{len(ps)}">{nome}</summary>'
                          f'<ul class="problemas">{"".join(site._problema(p) for p in ps)}</ul></details>')
            itens.append(f'<li class="passo" id="t-{k.replace("/", "-")}">'
                         f'<input type="checkbox" class="passo__estudado" data-topico="{k}" aria-label="Marcar {titulo} como estudado">'
                         f'<div class="passo__corpo">{corpo}</div></li>')
        partes.append(f'<p class="trilha__grupo">{escape(grupo)}</p><ul class="passos">{"".join(itens)}</ul>')
    # <section>, e não <div>: a busca volta a indexar no primeiro </div> interno
    return (f'<section class="trilha" data-etapa="{n}" data-search-exclude>'
            f'<div class="trilha__progresso" hidden><progress max="1" value="0" aria-label="Progresso da etapa {n}"></progress>'
            '<span class="trilha__conta"></span><button type="button" class="trilha__todos"></button></div>'
            f'{"".join(partes)}</section>')


def _treino(trilhas, site):
    etapa_de, paginas_de = {}, {}
    for n, etapa in enumerate(trilhas["etapas"], 1):
        for k in paginas(etapa):
            for p in site._da_pagina(k):
                etapa_de.setdefault(p["url"], n)
                paginas_de.setdefault(p["url"], []).append(k)
    banco = {}
    for cap in site._numerados():
        for p in site._do_capitulo(cap["pasta"]):
            if p["url"] not in banco:
                banco[p["url"]] = site._problema(
                    p, f' data-nivel="{p["nivel"]}" data-etapa="{etapa_de.get(p["url"], "")}"'
                       f' data-paginas="{" ".join(paginas_de.get(p["url"], []))}" data-capitulo="{escape(cap["titulo"], quote=True)}"')
    etapas = "".join(f'<option value="{n}">Até a etapa {n}</option>' for n in range(1, len(trilhas["etapas"]) + 1))
    niveis = "".join(f'<option value="{n}">{"★" * n} {t}</option>' for n, t in DIFICULDADES.items())
    return (
        '<noscript><p>Ative o JavaScript para usar esta página.</p></noscript>'
        '<section class="treino" id="treino" data-search-exclude>'
        '<form class="filtros" id="sorteio"><label>Assuntos<select name="assuntos">'
        f'<option value="">Todo o guia</option><option value="estudados">Já estudados</option>{etapas}</select></label>'
        f'<label>Nível<select name="nivel"><option value="">Todos</option>{niveis}</select></label>'
        '<label>Quantidade<select name="quantos"><option>1</option><option selected>3</option><option>5</option></select></label>'
        '<button type="submit" class="md-button md-button--primary">Sortear</button></form>'
        '<p id="sorteio-aviso" role="status"></p><div id="sessao" hidden></div></section>'
        f'<section data-search-exclude><template id="banco">{"".join(banco.values())}</template></section>')


def substitui(markdown, base, trilhas, site):
    if "<!-- trilha:" in markdown:
        escolha = recomendados(trilhas, site._da_pagina, site._procura)
        markdown = re.sub(r"<!-- trilha:(\d) -->", lambda m: _etapa(int(m[1]), base, trilhas, escolha, site), markdown)
    if "<!-- treino -->" in markdown:
        markdown = markdown.replace("<!-- treino -->", _treino(trilhas, site))
    return markdown

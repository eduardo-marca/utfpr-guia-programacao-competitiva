"""Partes das páginas geradas a partir de docs/data/ durante o build.

- cabeçalho das páginas de conteúdo (nível, resumo e atalhos);
- cartões das seções nos índices dos capítulos;
- problemas no fim de cada página, nos índices e na página de prática;
- marcadores que podem ser usados em qualquer página:
    <!-- capitulos -->             quadro dos 16 capítulos
    <!-- problemas:todos -->       lista completa, com filtros
    <!-- simulados -->             os simulados, com o gabarito fechado
    <!-- maratona:provas -->       tabela de assuntos por prova
    <!-- animacao:NOME -->         animação de docs/javascripts/animacoes.js
    <!-- editorial... -->          ver scripts/editoriais.py
    <!-- trilha:N -->, <!-- treino -->   ver scripts/trilhas.py
"""

import re
import sys
from html import escape
from pathlib import Path

import editoriais
import trilhas as montador
import yaml

DADOS = Path(__file__).resolve().parents[1] / "docs" / "data"
NIVEIS = {"essencial": "Essencial", "importante": "Importante", "avancado": "Avançado"}
DIFICULDADES = {1: "Iniciante", 2: "Fácil", 3: "Médio", 4: "Difícil"}
CAMPOS = {"nome", "url", "juiz", "nivel", "tecnica", "objetivo"}

# Provas no Codeforces: (fase, ano) -> gym. Prova nova na tabela entra aqui.
PROVAS = {("Primeira fase", 2023): 104555, ("Primeira fase", 2024): 105327, ("Primeira fase", 2025): 106073,
          ("Primeira fase", 2026): 106679, ("Final", 2023): 104736, ("Final", 2024): 105505, ("Final", 2025): 106178,
          ("Final", 2026): 106849}

capitulos, topicos, problemas, praticas, extras, trilhas, simulados, maratona, papel = [], {}, {}, {}, {}, {}, [], {}, []


def _le(nome):
    return yaml.safe_load((DADOS / nome).read_text(encoding="utf-8")) or {}


def _confere():
    """Falha cedo, com uma mensagem clara, se os dados tiverem um erro."""
    for chave, t in topicos.items():
        if t.get("nivel") not in NIVEIS or not t.get("resumo"):
            raise ValueError(f"topicos.yml: '{chave}' precisa de nivel ({', '.join(NIVEIS)}) e resumo.")
    for pagina, lista in extras.items():
        if pagina not in topicos:
            raise ValueError(f"problemas-site.yml: a página '{pagina}' não está em topicos.yml.")
        for p in lista:
            if "url" not in p or set(p) - CAMPOS:
                raise ValueError(f"problemas-site.yml: campos inválidos em '{pagina}': {p}")
            if "nome" in p and p.get("nivel") not in DIFICULDADES:
                raise ValueError(f"problemas-site.yml: nivel de 1 a 4 em '{p['nome']}'.")


def on_config(config):
    capitulos[:] = _le("capitulos.yml")
    simulados[:] = _le("simulados.yml")
    papel[:] = _le("papel.yml")
    for destino, nome in ((topicos, "topicos.yml"), (problemas, "problemas.yml"), (praticas, "praticas.yml"), (extras, "problemas-site.yml"),
                          (trilhas, "trilhas.yml"), (maratona, "maratona.yml")):
        destino.clear()
        destino.update(_le(nome))
    _confere()
    editoriais.carrega(_le)
    editoriais.confere(p for lista in [*problemas.values(), *extras.values()] for p in lista)
    montador.confere(trilhas, topicos)
    return config


# --- problemas ------------------------------------------------------------
def _da_pagina(chave):
    """Problemas da página: os do capítulo com a mesma técnica, os do site e os
    da caixa "Pratique esta seção" da apostila, marcados com da_secao."""
    pasta = chave.split("/")[0]
    padrao = topicos[chave].get("tecnicas")
    lista = {}
    for p in problemas.get(pasta, []):
        if padrao and re.search(padrao, p["tecnica"]):
            lista[p["url"]] = dict(p)
    do_capitulo = {p["url"]: p for p in problemas.get(pasta, [])}
    for p in extras.get(chave, []):
        base = lista.get(p["url"]) or do_capitulo.get(p["url"]) or _procura(p["url"])
        if base or "nome" in p:
            lista[p["url"]] = {**(base or {}), **p}
    for p in praticas.get(chave, []):
        base = lista.get(p["url"]) or _procura(p["url"])
        lista[p["url"]] = {**base, **p, "da_secao": True}
    return sorted(lista.values(), key=lambda p: p["nivel"])


def _procura(url):
    return next((p for l in problemas.values() for p in l if p["url"] == url), None)


def _do_capitulo(pasta):
    lista = {p["url"]: p for p in problemas.get(pasta, [])}
    for chave, ps in extras.items():
        if chave.startswith(pasta + "/"):
            for p in ps:
                if "nome" in p:
                    lista.setdefault(p["url"], p)
    return sorted(lista.values(), key=lambda p: p["nivel"])


def _nivel(n):
    return (f'<span class="nivel nivel--{n}" title="{DIFICULDADES[n]}">'
            f'<span aria-hidden="true">{"★" * n}{"☆" * (4 - n)}</span><span class="so-leitor">{DIFICULDADES[n]}</span></span>')


def _problema(p, atributos=""):
    objetivo = f'<span class="problema__objetivo">{escape(p["objetivo"])}</span>' if p.get("objetivo") else ""
    url = escape(p["url"], quote=True)
    nome = escape(p["nome"])
    return (
        f'<li class="problema"{atributos} data-editorial="{editoriais.situacao(p["url"])}">'
        f'<input type="checkbox" class="problema__feito" data-problema="{url}" aria-label="Marcar {nome} como resolvido">'
        f'<span class="problema__corpo"><a href="{url}" target="_blank" rel="noopener">{nome}</a>'
        f'<span class="problema__juiz">{escape(p["juiz"])}</span>{objetivo}'
        f'<span class="problema__tecnica">{escape(p["tecnica"])}</span>'
        f'{editoriais.do_problema(p["url"], p["nome"])}</span>{_nivel(p["nivel"])}</li>'
    )


def _lista(ps):
    return '<ul class="problemas">' + "".join(_problema(p) for p in ps) + "</ul>"


def _listas_da_pagina(ps):
    """Primeiro os exercícios da seção; depois, o resto do assunto."""
    da_secao = [p for p in ps if p.get("da_secao")]
    if not da_secao:
        return _lista(ps)
    md = ("### Para praticar esta seção { #pratique }\n\n"
          f"Saem com o que foi ensinado até aqui.\n\n{_lista(da_secao)}")
    if outros := [p for p in ps if not p.get("da_secao")]:
        md += ("\n\n### Outros problemas do assunto { #outros-problemas }\n\n"
               f"Alguns pedem também técnicas de outras seções ou capítulos.\n\n{_lista(outros)}")
    return md


def _papel(campo, valor):
    """Os exercícios de papel da seção (campo "pagina") ou do capítulo."""
    itens = [f'- [{p["nome"]}](../praticar/papel.md#{p["id"]}): {p["tecnica"]}.' for p in papel if p[campo] == valor]
    return "\n### Exercícios de papel { #papel }\n\nPara resolver com lápis e papel, sem computador.\n\n" + "\n".join(itens) + "\n" if itens else ""


def _todos():
    opcoes = "".join(f'<option value="{c["pasta"]}">{c["numero"]}. {escape(c["titulo"])}</option>' for c in _numerados())
    niveis = "".join(f'<option value="{n}">{"★" * n} {t}</option>' for n, t in DIFICULDADES.items())
    total = sum(len(_do_capitulo(c["pasta"])) for c in _numerados())
    filtros = (
        '<form class="filtros" id="filtros">'
        '<label>Buscar<input type="search" name="texto" placeholder="nome, técnica ou juiz" autocomplete="off"></label>'
        f'<label>Capítulo<select name="capitulo"><option value="">Todos</option>{opcoes}</select></label>'
        f'<label>Nível<select name="nivel"><option value="">Todos</option>{niveis}</select></label>'
        '<label>Situação<select name="situacao"><option value="">Todos</option><option value="falta">A resolver</option>'
        '<option value="feito">Resolvidos</option></select></label>'
        '<label>Editorial<select name="editorial"><option value="">Todos</option><option value="sim">Com editorial</option>'
        '<option value="pt">Em português</option></select></label></form>'
        f'<p class="filtros__total" id="filtros-total" aria-live="polite">{total} problemas</p>'
    )
    partes = [filtros]
    for c in _numerados():
        itens = "".join(
            _problema(p, f' data-capitulo="{c["pasta"]}" data-nivel="{p["nivel"]}" '
                         f'data-texto="{escape((p["nome"] + " " + p["juiz"] + " " + p["tecnica"]).lower(), quote=True)}"')
            for p in _do_capitulo(c["pasta"]))
        partes.append(f'<div class="grupo-problemas" markdown>\n\n## {c["numero"]}. {c["titulo"]} {{ #cap-{c["numero"]} }}\n\n<ul class="problemas">{itens}</ul>\n\n</div>')
    return "\n\n".join(partes)


# --- simulados e provas -----------------------------------------------------
def _simulados(base):
    """Na lista, só letra, nome e juiz: o nível e a técnica ficam no gabarito."""
    partes = []
    for n, s in enumerate(simulados, 1):
        lista, gabarito = [], []
        for letra, p in zip("ABCDEFGHIJKLMNOPQRSTUVWXYZ", s["problemas"]):
            cap = next(c for c in capitulos if c["pasta"] == p["capitulo"])
            url, nome = escape(p["url"], quote=True), escape(p["nome"])
            lista.append(
                f'<li class="problema"><input type="checkbox" class="problema__feito" data-problema="{url}" '
                f'aria-label="Marcar {nome} como resolvido"><span class="problema__corpo"><b class="problema__letra">{letra}</b>'
                f'<a href="{url}" target="_blank" rel="noopener">{nome}</a>'
                f'<span class="problema__juiz">{escape(p["juiz"])}</span></span></li>')
            gabarito.append(f'<tr><th scope="row">{letra}</th><td>{nome}{editoriais.do_problema(p["url"], p["nome"])}</td><td>{escape(p["tecnica"])}</td><td>{_nivel(p["nivel"])}</td>'
                            f'<td><a href="{base}{cap["pasta"]}/">{cap["numero"]}. {escape(cap["titulo"])}</a></td></tr>')
        partes.append(
            f'## Simulado {n}: {s["titulo"]} {{ #simulado-{n} }}\n\n{s["formato"]}\n\n'
            f'<ul class="problemas">{"".join(lista)}</ul>\n\n'
            f'<details class="gabarito"><summary>Gabarito do simulado {n}: só abra no fim</summary>'
            '<table><thead><tr><th></th><th>Problema</th><th>Técnica</th><th>Nível</th><th>Capítulo</th></tr></thead>'
            f'<tbody>{"".join(gabarito)}</tbody></table></details>')
    return "\n\n".join(partes)


def _provas(base):
    """Tabela capítulo x prova; cada letra leva ao problema no Codeforces."""
    provas = maratona["provas"]
    fases = list(dict.fromkeys(p["fase"] for p in provas))
    grupos = "".join(f'<th colspan="{sum(p["fase"] == f for p in provas)}" scope="colgroup" class="provas__fase">{f}</th>' for f in fases)
    inicio = {next(i for i, p in enumerate(provas) if p["fase"] == f) for f in fases}
    borda = [' class="provas__fase"' if i in inicio else "" for i in range(len(provas))]
    anos = "".join(f'<th scope="col"{b}>{p["ano"]}</th>' for p, b in zip(provas, borda))
    linhas = []
    for c in maratona["capitulos"]:
        cap = next(x for x in capitulos if x["pasta"] == c["pasta"])
        celulas = []
        for prova, letras, b in zip(provas, c["letras"], borda):
            gym = PROVAS.get((prova["fase"], prova["ano"]))
            links = [f'<a href="https://codeforces.com/gym/{gym}/problem/{l}" target="_blank" rel="noopener" '
                     f'aria-label="Problema {l}, {prova["fase"]} de {prova["ano"]}">{l}</a>' if gym else l for l in letras.split()]
            celulas.append(f'<td{b}>{" ".join(links) or "–"}</td>')
        linhas.append(f'<tr><th scope="row"><a href="{base}{c["pasta"]}/">{cap["numero"]}. {escape(c["nome"])}</a></th>{"".join(celulas)}'
                      f'<td class="provas__fase provas__total">{c["total"]}</td><td>{c["ate3"]}</td></tr>')
    return ('<div class="provas"><table><thead>'
            f'<tr><td></td>{grupos}<td colspan="2" class="provas__fase"></td></tr>'
            f'<tr><th scope="col">Capítulo</th>{anos}<th scope="col" class="provas__fase">Total</th><th scope="col">Até ★★★</th></tr></thead>'
            f'<tbody>{"".join(linhas)}</tbody></table></div>')


# --- capítulos e seções -----------------------------------------------------
def _numerados():
    return [c for c in capitulos if isinstance(c["numero"], int)]


def _balao(numero, enche=False):
    """Balão do capítulo. Com enche=True ele começa vazio, e script.js sobe o nível da cor."""
    desenho = '<path class="balao__corpo" d="M20 2c10 0 17 7.500 17 17.500 0 11-9 19-14.500 21.500l2 3.500h-9l2-3.500C12 38.500 3 30.500 3 19.500 3 9.500 10 2 20 2z"/>'
    if enche:
        # o desenho vazio fica embaixo; o colorido, recortado na altura do nível, por cima
        desenho = (f'<g class="balao__vazio">{desenho}</g>'
                   f'<clipPath id="nivel-{numero}"><rect class="balao__nivel" y="58" width="40" height="58"/></clipPath>'
                   f'<g clip-path="url(#nivel-{numero})">{desenho}<path class="balao__brilho" d="M7.500 15.500q1-5.500 6-8"/></g>')
    return (f'<svg class="balao balao--{numero}" viewBox="0 0 40 58" aria-hidden="true">'
            f'<path class="balao__fio" d="M20 44q-5 5 0 9t0 5"/>{desenho}<text x="20" y="26" text-anchor="middle">{numero}</text></svg>')


def _quadro(base):
    itens = []
    for c in _numerados():
        n = len(_do_capitulo(c["pasta"]))
        urls = escape(" ".join(p["url"] for p in _do_capitulo(c["pasta"])), quote=True)
        itens.append(
            f'<li><a class="capitulo" href="{base}{c["pasta"]}/">{_balao(c["numero"], enche=True)}'
            f'<span class="capitulo__texto"><span class="capitulo__titulo">{escape(c["titulo"])}</span>'
            f'<span class="capitulo__dados" data-urls="{urls}">{len(c["secoes"])} seções, {n} problemas</span></span></a></li>')
    return f'<ol class="quadro">{"".join(itens)}</ol>'


def _secoes(cap):
    itens = []
    nomes = {s["slug"]: s for s in cap["secoes"]}
    chaves = [k for k in topicos if k.startswith(cap["pasta"] + "/")]
    complementos = [k for k in chaves if k.split("/")[1] not in nomes]
    for s in cap["secoes"]:
        itens.append(_cartao(f'{cap["pasta"]}/{s["slug"]}', s["numero"], s["titulo"]))
    for k in complementos:
        itens.append(_cartao(k, "+", topicos[k].get("titulo", _titulo(k))))
    return f'<ol class="secoes">{"".join(itens)}</ol>'


def _titulo(chave):
    texto = (DADOS.parent / f"{chave}.md").read_text(encoding="utf-8")
    return re.search(r"^# (.+)$", texto, re.M)[1]


def _cartao(chave, numero, titulo):
    t = topicos[chave]
    return (f'<li id="{chave.split("/")[1]}" data-indice="{escape(f"{numero} {titulo}".removeprefix("+ "), quote=True)}"><a class="secao" href="{chave.split("/")[1]}/"><span class="secao__numero">{numero}</span>'
            f'<span class="secao__corpo"><span class="secao__titulo">{escape(titulo)}</span>'
            f'<span class="secao__resumo">{escape(t["resumo"])}</span></span>{_selo(t["nivel"])}</a></li>')


def _selo(nivel):
    return f'<span class="selo selo--{nivel}">{NIVEIS[nivel]}</span>'


def _cabecalho(chave, markdown, n_problemas):
    t = topicos[chave]
    pasta, slug = chave.split("/")
    cap = next(c for c in capitulos if c["pasta"] == pasta)
    secao = next((s for s in cap["secoes"] if s["slug"] == slug), None)
    onde = f'Seção {secao["numero"]}' if secao else f'Complemento do capítulo {cap["numero"]}'
    atalhos = []
    if n := len(re.findall(r'^\s*--8<-- "', markdown, re.M)):
        atalhos.append(f'<span>{n} {"código" if n == 1 else "códigos"}</span>')
    if "<!-- animacao:" in markdown:
        atalhos.append('<a href="#animacao">Animação</a>')
    if "## Exemplos e detalhes" in markdown:
        atalhos.append('<a href="#exemplos-e-detalhes">Exemplos e detalhes</a>')
    if n_problemas:
        atalhos.append(f'<a href="#problemas">{n_problemas} {"problema" if n_problemas == 1 else "problemas"}</a>')
    return (f'<div class="topico"><p class="topico__resumo">{escape(t["resumo"])}</p>'
            f'<p class="topico__dados"><span>{onde}</span>{_selo(t["nivel"])}{"".join(atalhos)}</p></div>')


def on_page_markdown(markdown, *, page, config, files):
    editoriais.base = "../" * page.url.count("/")
    chave = page.file.src_uri.removesuffix(".md")
    pasta, _, slug = chave.partition("/")
    cap = next((c for c in capitulos if c["pasta"] == pasta), None)
    titulo = re.search(r"^# .+$", markdown, re.M)

    if chave in topicos and titulo:
        ps = _da_pagina(chave)
        page.meta.setdefault("description", topicos[chave]["resumo"])
        markdown = f"{markdown[:titulo.end()]}\n\n{_cabecalho(chave, markdown, len(ps))}\n{markdown[titulo.end():]}"
        do_papel = _papel("pagina", chave)
        if ps:
            markdown += (f"\n\n## Problemas {{ #problemas }}\n\n{_listas_da_pagina(ps)}\n\n"
                         f"Mais problemas deste capítulo na [lista completa](../praticar/problemas.md#cap-{cap['numero']}).\n")
        elif do_papel:
            markdown += "\n\n## Problemas { #problemas }\n"
        markdown += do_papel
    elif cap and slug == "index" and titulo:
        page.meta.setdefault("title", cap["titulo"])  # a abertura vem antes do título
        e_capitulo = isinstance(cap["numero"], int)
        rotulo = f'{"Capítulo" if e_capitulo else "Apêndice"} {cap["numero"]}'
        abertura = f'<p class="abertura">{_balao(cap["numero"]) if e_capitulo else ""}<span>{rotulo}</span></p>'
        markdown = f"{markdown[:titulo.start()]}{abertura}\n\n{markdown[titulo.start():]}\n\n## Seções\n\n{_secoes(cap)}\n"
        if essenciais := [p for p in problemas.get(pasta, []) if p.get("essencial")]:
            markdown += (f"\n## Problemas essenciais {{ #problemas }}\n\nSe for resolver poucos, resolva estes.\n\n{_lista(essenciais)}\n\n"
                         f"[Todos os problemas do capítulo](../praticar/problemas.md#cap-{cap['numero']})\n")
        markdown += _papel("capitulo", pasta)

    base = "../" * page.url.count("/")
    markdown = markdown.replace("<!-- capitulos -->", _quadro(base))
    if "<!-- simulados -->" in markdown:
        markdown = markdown.replace("<!-- simulados -->", _simulados(base))
    if "<!-- maratona:provas -->" in markdown:
        markdown = markdown.replace("<!-- maratona:provas -->", _provas(base))
    if "<!-- problemas:todos -->" in markdown:
        markdown = markdown.replace("<!-- problemas:todos -->", _todos())
    markdown = editoriais.substitui(markdown, sys.modules[__name__], chave)
    markdown = montador.substitui(markdown, base, trilhas, sys.modules[__name__])
    return re.sub(r"<!-- animacao:([\w-]+) -->",
                  r'<div class="animacao" data-animacao="\1"><noscript>Ative o JavaScript para ver a animação.</noscript></div>', markdown)

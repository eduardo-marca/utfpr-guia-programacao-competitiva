"""Editoriais dos problemas, usados por site_hooks.py.

Cinco fontes, ligadas aos problemas pela URL:

- docs/editoriais/problemas/*.md, escritos à mão: um editorial por problema do
  guia. O endereço do problema fica em "problema:", no começo do arquivo; nome,
  nível e técnica vêm da lista de problemas;
- docs/editoriais/pratica/*.md, no mesmo formato, gerados por
  importar_pratica.py: os problemas resolvidos na Prática Comentada que não têm
  um editorial escrito para o site;
- docs/data/editoriais.yml, editado à mão: links para editoriais de fora e
  para páginas do site;
- docs/data/editoriais-comentados.yml, gerado por importar_editoriais.py: os
  editoriais do projeto, em docs/editoriais/;
- docs/data/provas-comentadas.yml, gerado por importar_provas.py: as provas da
  Maratona, também em docs/editoriais/. Cada uma funciona como um contest, mas
  pode ter problemas sem página ("sem_editorial").

Marcadores: <!-- editorial:CONTEST/LETRA -->, <!-- editorial:CONTEST -->,
<!-- editorial:problema -->, <!-- editoriais:problemas -->,
<!-- editoriais:provas --> e <!-- editoriais:todos -->.
"""

import logging
import re
from html import escape
from pathlib import Path

import yaml

DOCS = Path(__file__).resolve().parents[1] / "docs"
IDIOMAS = {"pt": "português", "en": "inglês", "es": "espanhol", "ru": "russo", "ja": "japonês"}
CAMPOS = {"url", "pagina", "fonte", "idioma"}

links, contests, provas = {}, [], []
proprios = {}  # página -> dados do problema
base = ""  # caminho da página atual até a raiz do site


def chave(url):
    """O mesmo problema tem mais de um endereço no Codeforces."""
    url = re.sub(r"codeforces\.com/problemset/problem/(\w+)/", r"codeforces.com/contest/\1/problem/", url)
    return url.rstrip("/")


def le_proprios(pasta):
    """Página -> endereço do problema, dos editoriais de docs/editoriais/<pasta>/."""
    paginas = {}
    for arq in sorted((DOCS / "editoriais" / pasta).glob("*.md")):
        partes = arq.read_text(encoding="utf-8").split("---\n", 2)
        url = yaml.safe_load(partes[1]).get("problema") if len(partes) == 3 and not partes[0] else None
        if not url:
            raise ValueError(f"{arq.relative_to(DOCS)}: falta 'problema:', com o endereço do problema, no começo do arquivo.")
        paginas[f"editoriais/{pasta}/{arq.stem}"] = url
    return paginas


def _com_pagina(contest):
    return [p for p in contest["problemas"] if not p.get("sem_editorial")]


def carrega(le):
    links.clear()
    proprios.clear()
    for pasta in ("problemas", "pratica"):
        proprios.update({pagina: {"url": url} for pagina, url in le_proprios(pasta).items()})
    for pagina, p in proprios.items():
        links.setdefault(chave(p["url"]), []).append({"pagina": pagina, "fonte": "deste guia", "idioma": "pt"})
    contests[:] = le("editoriais-comentados.yml")
    provas[:] = le("provas-comentadas.yml")
    for c in contests + provas:
        for p in _com_pagina(c):
            links.setdefault(chave(p["url"]), []).append(
                {"pagina": f'editoriais/{c["id"]}/{p["letra"].lower()}', "fonte": "deste guia", "idioma": "pt"})
    for url, lista in le("editoriais.yml").items():
        for e in lista:
            if set(e) - CAMPOS or ("url" in e) == ("pagina" in e) or not e.get("fonte") or e.get("idioma") not in IDIOMAS:
                raise ValueError(f"editoriais.yml: em {url}, use url ou pagina, fonte e idioma ({', '.join(IDIOMAS)}): {e}")
            if "pagina" in e and not (DOCS / f'{e["pagina"]}.md').exists():
                raise ValueError(f"editoriais.yml: em {url}, a página docs/{e['pagina']}.md não existe.")
            links.setdefault(chave(url), []).append(e)


def confere(problemas):
    """Um link que não aparece em nenhum problema é quase sempre erro de digitação."""
    dados = {}
    for p in problemas:
        if "nome" in p:
            dados.setdefault(chave(p["url"]), p)
    for pagina, p in proprios.items():
        if chave(p["url"]) not in dados:
            raise ValueError(f"{pagina}.md: {p['url']} não está na lista de problemas do site.")
        proprios[pagina] = dados[chave(p["url"])]
    conhecidas = set(dados) | {chave(p["url"]) for c in contests + provas for p in c["problemas"]}
    if sobra := sorted(set(links) - conhecidas):
        logging.getLogger("mkdocs.hooks").warning("editoriais.yml tem problemas que não estão no site: %s", ", ".join(sobra))


def _anotados(url):
    return links.get(chave(url), [])


def situacao(url):
    """Para o filtro da lista: "pt", "outro" ou vazio."""
    es = _anotados(url)
    return "pt" if any(e["idioma"] == "pt" for e in es) else "outro" if es else ""


def do_problema(url, nome="", menos=None):
    itens = []
    for e in _anotados(url):
        if menos and e.get("pagina") == menos:
            continue
        idioma = IDIOMAS[e["idioma"]]
        rotulo = f' aria-label="Editorial de {escape(nome, quote=True)}: {escape(e["fonte"], quote=True)}, em {idioma}"' if nome else ""
        if "pagina" in e:
            itens.append(f'<a href="{base}{e["pagina"]}/"{rotulo}>{escape(e["fonte"])}</a> (em {idioma})')
        else:
            itens.append(f'<a href="{escape(e["url"], quote=True)}" target="_blank" rel="noopener"{rotulo}>{escape(e["fonte"])}</a> (em {idioma})')
    if not itens:
        return ""
    titulo = "Editorial" if len(itens) == 1 else "Editoriais"
    return f'<span class="problema__editorial">{titulo}: {", ".join(itens)}</span>'


# --- páginas de docs/editoriais ----------------------------------------------
def _dados(pagina, p, onde, nota, vizinhos=""):
    """Quadro do começo de cada editorial."""
    url = escape(p["url"], quote=True)
    outros = do_problema(p["url"], p["nome"], menos=pagina)
    return (
        f'<div class="topico editorial"><p class="topico__dados"><span>{onde}</span>'
        f'<span>{escape(nota)}</span>{p["estrelas"]}</p>'
        f'<p class="topico__dados"><label class="editorial__feito"><input type="checkbox" class="problema__feito" data-problema="{url}"> Resolvido</label>'
        f'<a href="{url}" target="_blank" rel="noopener">Enunciado original</a></p>'
        + (f'<p class="topico__dados">{outros}</p>' if outros else "")
        + f'<details class="editorial__tecnicas"><summary>Técnicas (já é uma dica)</summary><p>{escape(p["tecnica"])}</p></details>'
        + f'{vizinhos}</div>')


def _cabecalho(contest, i, site):
    problemas, vizinhos = _com_pagina(contest), []
    p = problemas[i]
    if i:
        a = problemas[i - 1]
        vizinhos.append(f'<a href="../{a["letra"].lower()}/">← {a["letra"]}. {escape(a["nome"])}</a>')
    if i + 1 < len(problemas):
        a = problemas[i + 1]
        vizinhos.append(f'<a href="../{a["letra"].lower()}/">{a["letra"]}. {escape(a["nome"])} →</a>')
    return _dados(f'editoriais/{contest["id"]}/{p["letra"].lower()}', {**p, "estrelas": site._nivel(p["nivel"])},
                  f'<a href="../">{escape(contest["titulo"])}</a>, problema {p["letra"]}', p["nota"],
                  f'<nav class="editorial__vizinhos" aria-label="Problemas de {escape(contest["titulo"], quote=True)}">{"".join(vizinhos)}</nav>')


def _proprio(pagina, site):
    p = proprios[pagina]
    return _dados(pagina, {**p, "estrelas": site._nivel(p["nivel"])},
                  '<a href="../../">Editoriais comentados</a>', p["juiz"])


def _lista_proprios(site):
    niveis = {}  # um título por nível, para o índice da página
    for pagina, p in sorted(proprios.items(), key=lambda par: (par[1]["nivel"], par[1]["nome"])):
        itens = niveis.setdefault(p["nivel"], [])
        rotulo, url = escape(p["nome"]), escape(p["url"], quote=True)
        itens.append(
            f'<li class="problema"><input type="checkbox" class="problema__feito" data-problema="{url}" aria-label="Marcar {rotulo} como resolvido">'
            f'<span class="problema__corpo"><a href="{pagina.removeprefix("editoriais/")}/">{rotulo}</a>'
            f'<span class="problema__juiz">{escape(p["juiz"])}</span></span>{site._nivel(p["nivel"])}</li>')
    return "\n\n".join(f'### {site.DIFICULDADES[n]}\n\n<ul class="problemas">{"".join(itens)}</ul>' for n, itens in niveis.items())


def _lista(contest, caminho, site):
    itens = []
    for p in contest["problemas"]:
        nome, url = escape(p["nome"]), escape(p["url"], quote=True)
        if p.get("sem_editorial"):
            link, nota = f'<a href="{url}" target="_blank" rel="noopener">{p["letra"]}. {nome}</a>', f'{p["nota"]}, sem editorial'
        else:
            link, nota = f'<a href="{caminho}{p["letra"].lower()}/">{p["letra"]}. {nome}</a>', p["nota"]
        itens.append(
            f'<li class="problema" data-sem-revisao><input type="checkbox" class="problema__feito" data-problema="{url}" aria-label="Marcar {nome} como resolvido">'
            f'<span class="problema__corpo">{link}'
            f'<span class="problema__juiz">{escape(nota)}</span></span>{site._nivel(p["nivel"])}</li>')
    return f'<ul class="problemas">{"".join(itens)}</ul>'


def _grupo(titulo, cs, site):
    partes = [f"### {titulo}"]
    for c in cs:
        partes.append(f'<details class="contest" id="{c["id"]}" data-indice="{escape(c["titulo"], quote=True)}"><summary>{escape(c["titulo"])}<span class="problema__juiz">{escape(c["data"].split(",")[0])}</span></summary>'
                      f'<p><a href="{c["id"]}/">Sobre a prova</a></p>{_lista(c, c["id"] + "/", site)}</details>')
    return "\n\n".join(partes)


def _provas(site):
    fases = dict.fromkeys(c["fase"] for c in provas)
    return "\n\n".join(_grupo("Final Brasileira" if f == "Final" else f, [c for c in provas if c["fase"] == f], site) for f in fases)


def _todos(site):
    grupos = {"AtCoder": [], "Codeforces": []}
    for c in reversed(contests):
        grupos["AtCoder" if "atcoder.jp" in c["url"] else "Codeforces"].append(c)
    return "\n\n".join(_grupo(juiz, cs, site) for juiz, cs in grupos.items())


def substitui(markdown, site, pagina_atual=""):
    if "<!-- editoriais:problemas -->" in markdown:
        markdown = markdown.replace("<!-- editoriais:problemas -->", _lista_proprios(site))
    if not pagina_atual.startswith("editoriais/"):  # o guia de contribuição mostra um marcador como exemplo
        return markdown
    if pagina_atual in proprios:
        markdown = markdown.replace("<!-- editorial:problema -->", _proprio(pagina_atual, site))
    if "<!-- editoriais:todos -->" in markdown:
        markdown = markdown.replace("<!-- editoriais:todos -->", _todos(site))
    if "<!-- editoriais:provas -->" in markdown:
        markdown = markdown.replace("<!-- editoriais:provas -->", _provas(site))

    def pagina(m):
        contest = next(c for c in contests + provas if c["id"] == m[1])
        if not m[2]:
            return (f'<p class="topico__dados"><span>{escape(contest["data"])}</span>'
                    f'<a href="{escape(contest["url"], quote=True)}" target="_blank" rel="noopener">Página da prova</a></p>\n\n## Problemas\n\n{_lista(contest, "", site)}\n\n## Sobre a prova')
        return _cabecalho(contest, next(i for i, p in enumerate(_com_pagina(contest)) if p["letra"].lower() == m[2]), site)

    return re.sub(r"<!-- editorial:(\w+)(?:/(\w+))? -->", pagina, markdown)

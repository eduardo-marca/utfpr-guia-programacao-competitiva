"""Completa o índice da página (a coluna da direita) durante o build.

O índice do MkDocs só tem títulos, e muitas seções da apostila não têm nenhum:
os assuntos começam com uma frase em negrito. Nas páginas com poucos títulos,
entram também, abaixo do título em que estão:

- os parágrafos que começam com um rótulo em negrito ("**Colisões.** ...");
- as caixas de ideia principal e de exemplo;
- os códigos e as tabelas com legenda, e os grupos de linhas de uma tabela;
- as letras de uma tabela longa em ordem alfabética (o glossário).

Em qualquer página, um elemento com id e data-indice="Texto" vira um item: é
assim que entram as provas, os contests e os cartões das seções.
"""

import re
import unicodedata
from html import escape, unescape
from html.parser import HTMLParser

from mkdocs.structure.toc import AnchorLink

POUCOS = 4  # com esta quantidade de títulos próprios, o índice já basta
PADRAO = {"problemas", "exemplos-e-detalhes", "animacao"}  # títulos que o site acrescenta
FORA = {"problema", "tempo", "memória", "no guia", "testes", "limites"}
VAZIOS = {"area", "base", "br", "col", "embed", "hr", "img", "input", "link", "meta", "source", "track", "wbr"}


class Blocos(HTMLParser):
    """Elementos de primeiro nível e os que têm data-indice, com a posição."""

    def __init__(self, html):
        super().__init__(convert_charrefs=False)
        self.linhas = [0, *(m.end() for m in re.finditer("\n", html))]
        self.pilha, self.blocos, self.marcados = [], [], []
        self.feed(html)
        self.close()

    def posicao(self):
        linha, coluna = self.getpos()
        return self.linhas[linha - 1] + coluna

    def handle_starttag(self, tag, attrs):
        d = dict(attrs)
        if "data-indice" in d and "id" in d:
            self.marcados.append((self.posicao(), escape(d["data-indice"], quote=False), d["id"]))
        if tag not in VAZIOS:
            self.pilha.append((tag, self.posicao(), d))

    def handle_startendtag(self, tag, attrs):
        pass

    def handle_endtag(self, tag):
        if tag not in (t for t, *_ in self.pilha):
            return
        while self.pilha:
            aberto, inicio, attrs = self.pilha.pop()
            if aberto == tag:
                break
        if not self.pilha:
            self.blocos.append((inicio, self.posicao(), tag, attrs))


def _limpa(html):
    """Só o que pode aparecer num item: texto, código, itálico e fórmula."""
    html = re.sub(r"</?(?!/?(?:code|em)\b|span class=\"arithmatex\"|/span)[a-z][^>]*>", "", html)
    return re.sub(r"\s+", " ", html).strip().rstrip(".:").strip()


def _slug(texto):
    texto = unicodedata.normalize("NFD", unescape(re.sub(r"<[^>]*>|\\[()]", "", texto)).lower())
    texto = "".join(c for c in texto if not unicodedata.combining(c))
    return re.sub(r"[^a-z0-9]+", "-", texto).strip("-")[:60].strip("-") or "item"


def _achados(html, blocos):
    """(posição, título, id ou None, onde pôr o id) de cada item novo."""
    ancora = None  # <a id class="ancora"> logo antes do bloco
    for inicio, fim, tag, attrs in blocos:
        trecho, classe = html[inicio:fim], attrs.get("class") or ""
        if m := re.fullmatch(r'<p><a id="([^"]+)" class="ancora"></a>', trecho):
            ancora = m[1]
            continue
        ident = attrs.get("id") or ancora
        ancora = None
        if tag == "p" and "legenda" in classe:
            m = re.search(r'<a id="([^"]+)"', trecho)
            if r := re.search(r"<strong>(Tabela [^<]*?)\.?</strong>\s*(.*)", trecho, re.S):
                # da legenda, a primeira parte já identifica a tabela
                resto = _limpa(re.split(r"(?<=\w)[:;(]|\.\s|,\s", r[2])[0])
                yield inicio, f"{r[1]}: {resto}", m[1] if m else ident, inicio
        elif tag == "p" and (m := re.match(r"<p[^>]*><strong>((?:(?!</strong>).)+?[.:?!])</strong>", trecho, re.S)):
            titulo = _limpa(m[1])
            if titulo.lower() not in FORA:
                yield inicio, titulo, ident, inicio
        elif tag in ("div", "details") and re.search(r"\b(ideia|exemplo)\b", classe):
            if m := re.search(r'<p class="admonition-title">(.*?)</p>|<summary>(.*?)</summary>', trecho, re.S):
                yield inicio, _limpa(m[1] or m[2]), ident, inicio
        elif tag == "div" and "highlight" in classe:
            if m := re.search(r'<span class="filename">(.*?)</span>', trecho, re.S):
                yield inicio, _limpa(m[1]), ident, inicio
        elif tag in ("table", "div") and "<table" in trecho:
            linhas = [(inicio + m.start(), re.findall(r"<td[^>]*>(.*?)</td>", m[1], re.S))
                      for m in re.finditer(r"<tr>(.*?)</tr>", trecho, re.S)]
            linhas = [(p, c) for p, c in linhas if c]
            grupos = [(p, c[0]) for p, c in linhas if len(c) > 1 and not any(c[1:]) and re.fullmatch(r"<(strong|em)>.*</\1>", c[0], re.S)]
            for p, celula in grupos:
                yield p, _limpa(celula), None, p
            iniciais = [_slug(c[0])[0] for _, c in linhas]
            if len(linhas) > 40 and not grupos and iniciais == sorted(iniciais):
                for k, (p, _) in enumerate(linhas):
                    if k == 0 or iniciais[k] != iniciais[k - 1]:
                        yield p, iniciais[k].upper(), None, p


def _titulos(itens):
    for item in itens:
        yield item
        yield from _titulos(item.children)


def on_page_content(html, *, page, config, files):
    if "print-site" in config.plugins or not page.toc.items:  # no PDF, o sumário é outro
        return html
    leitura = Blocos(html)
    titulos = list(_titulos(page.toc.items))
    novos = [(p, t, i, None) for p, t, i in leitura.marcados]
    capitulo = re.match(r"(\d\d|[a-c])-|editoriais/(sbc|final|abc|cf)\d+/index|praticar/o-que", page.file.src_uri)
    if capitulo and sum(t.level > 1 and t.id not in PADRAO for t in titulos) < POUCOS:
        novos += _achados(html, leitura.blocos)
    if not novos:
        return html

    # ids que faltam, do fim para o começo, para não mudar as posições
    usados = set(re.findall(r'\bid="([^"]+)"', html))
    prontos, insercoes = [], []
    for posicao, titulo, ident, onde in sorted(novos, key=lambda n: n[0]):
        if not ident:
            base = ident = _slug(titulo)
            n = 1
            while ident in usados:
                n += 1
                ident = f"{base}-{n}"
            usados.add(ident)
            insercoes.append((onde, ident))
        prontos.append((posicao, titulo, ident))
    lugares = {t.id: m.start() for t in titulos if (m := re.search(rf'<h\d[^>]*\bid="{re.escape(t.id)}"', html))}
    for onde, ident in reversed(insercoes):
        fim_tag = re.compile(r"<\w+").match(html, onde).end()
        html = f'{html[:fim_tag]} id="{ident}"{html[fim_tag:]}'

    # cada item entra abaixo do último título antes dele
    raiz = page.toc.items[0]
    for posicao, titulo, ident in prontos:
        pai = max((t for t in titulos if lugares.get(t.id, -1) < posicao), key=lambda t: lugares.get(t.id, -1), default=raiz)
        novo = AnchorLink(titulo, ident, pai.level + 1)
        # antes dos subtítulos que já existem: eles vêm depois no texto
        k = next((k for k, f in enumerate(pai.children) if f.id in lugares), len(pai.children))
        pai.children.insert(k, novo)
    return html

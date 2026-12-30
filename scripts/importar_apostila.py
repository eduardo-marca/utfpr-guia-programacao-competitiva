#!/usr/bin/env python3
"""Importa o conteúdo da apostila (LaTeX) para as páginas do site (Markdown).

Uso, a partir da raiz deste repositório:

    python scripts/importar_apostila.py ../Apostila-Maratona [--sem-figuras]

Também roda sozinho, no GitHub Actions da apostila, a cada mudança na main
dela (veja docs/contribuir/conteudo.md).

O que ele faz:

- cada \\section de um capítulo vira uma página: docs/<NN-capitulo>/<id>.md;
- a introdução do capítulo vai para docs/<NN-capitulo>/index.md;
- os códigos .cpp são copiados para codigos/<NN-capitulo>/ e incluídos nas
  páginas com "--8<--" (nunca edite as cópias: corrija na apostila);
- as figuras TikZ viram SVG em docs/assets/figuras/;
- as listas por nível do livro de exercícios viram docs/data/problemas.yml, e
  os simulados, docs/data/simulados.yml;
- a seção "O que cai na Maratona" vira docs/praticar/o-que-cai.md, com a
  tabela por prova em docs/data/maratona.yml;
- as provas comentadas do livro de exercícios viram docs/editoriais/sbcAAAA/ e
  docs/editoriais/finalAAAA/ (ver importar_provas.py);
- seções novas entram no menu (mkdocs.yml) e em docs/data/topicos.yml, com
  nível e resumo provisórios.

Nas páginas, só o trecho entre os marcadores INICIO e FIM é reescrito. O que
estiver fora deles (metadados, exemplos próprios do site) é preservado, e
nenhuma página é apagada: se uma seção sai da apostila, o script só avisa.

Requisitos: pandoc; para as figuras, pdflatex e pdftocairo.
"""

import argparse
import hashlib
import json
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import yaml

RAIZ = Path(__file__).resolve().parents[1]
DOCS = RAIZ / "docs"
MENU = RAIZ / "mkdocs.yml"
CODIGOS = RAIZ / "codigos"
FIGURAS = DOCS / "assets" / "figuras"
INICIO = "<!-- apostila:inicio -->"
FIM = "<!-- apostila:fim -->"

APENDICES = {"A-ambiente-de-prova": "A", "B-tabelas-de-referencia": "B", "C-glossario": "C"}
# Seções que não viram página: os problemas têm lugar próprio no site.
IGNORADAS = re.compile(r":problemas$")

CAIXAS = {  # ambiente: (tipo da caixa, título padrão)
    "ideia": ("ideia", "Ideia principal"),
    "dica": ("dica", "Dica"),
    "cuidado": ("cuidado", "Cuidado"),
    "exemplo": ("exemplo", "Exemplo"),
    "nota": ("nota", "Observação"),
    "definicao": ("definicao", "Definição"),
    "teorema": ("teorema", "Teorema"),
    "lema": ("teorema", "Lema"),
    "corolario": ("teorema", "Corolário"),
    "proposicao": ("teorema", "Proposição"),
    "observacao": ("nota", "Observação"),
    "proof": ("prova", "Demonstração"),
}
PLURAL = {"Seção": "Seções", "Capítulo": "Capítulos", "Código": "Códigos", "Figura": "Figuras", "Tabela": "Tabelas",
          "Apêndice": "Apêndices", "Teorema": "Teoremas", "Definição": "Definições", "Lema": "Lemas"}
# O texto da apostila fala do material impresso; aqui ele vira uma página.
ADAPTACOES = [
    (r"Esta apostila foi pensada para.*?\.(?=\n|$| )", "A apostila em PDF que deu origem a este guia foi pensada para esses dois casos."),
    (r"principais algoritmos e estruturas da apostila", "principais algoritmos e estruturas deste guia"),
    (r"Algoritmos e estruturas da apostila", "Algoritmos e estruturas do guia"),
    (r"o número e a página do código", "um link para o código"),
    (r"Para encontrar um algoritmo pelo nome, use também o índice remissivo\.", "Para encontrar um algoritmo pelo nome, use também a busca do site."),
    (r"\*\*Código \(pág\.\)\*\*", "**Código**"),
    (r"implementações desta apostila", "implementações deste guia"),
    (r"usado na apostila", "usado no guia"),
    (r"apareceram na apostila", "apareceram no guia"),
    (r"um código da apostila", "um código do guia"),
    (r"do capítulo da\s+apostila com a teoria", "do capítulo com a teoria"),
    (r"dos assuntos da apostila", "dos assuntos do guia"),
    (r"Os nomes que a apostila já usa", "Os nomes que o guia já usa"),
    (r"As mesmas tabelas estão no caderno de consulta\.", ""),
    (r"é sempre o mesmo e cabe no caderno", "é sempre o mesmo"),
    # concordância com os links ("do Seção 5.2" -> "da Seção 5.2")
    (r"\b([Dd]|[Nn]|[Pp]el)o (?=\[(?:Seção|Figura|Tabela))", r"\1a "),
    (r"\bao (?=\[(?:Seção|Figura|Tabela))", "à "),
]
NUMERADAS = {"definicao", "teorema", "lema", "corolario", "proposicao"}


# --------------------------------------------------------------------------
# Leitura do LaTeX
# --------------------------------------------------------------------------
def sem_comentarios(tex):
    """Remove comentários, menos dentro de listagens."""
    saida, literal = [], False
    for linha in tex.split("\n"):
        if re.search(r"\\begin\{(codigocpp|terminal)\}", linha):
            literal = True
        if not literal:
            if linha.lstrip().startswith("%"):
                continue
            # "%" dentro de \cpp|a % b| não é comentário
            linha = re.sub(r"(\\cpp\|[^|]*(?:\||$)|\\%)|%.*$", lambda m: m[1] or "", linha)
        if re.search(r"\\end\{(codigocpp|terminal)\}", linha):
            literal = False
        saida.append(linha)
    return "\n".join(saida)


def grupo(texto, i, abre="{", fecha="}"):
    """Lê o grupo que começa em texto[i]; devolve (conteúdo, fim)."""
    assert texto[i] == abre, texto[i : i + 60]
    nivel, j, chaves = 0, i, 0
    while j < len(texto):
        c = texto[j]
        if c == "\\":
            j += 2
            continue
        if abre == "[":
            if c == "{":
                chaves += 1
            elif c == "}":
                chaves -= 1
        if chaves == 0:
            if c == abre:
                nivel += 1
            elif c == fecha:
                nivel -= 1
                if nivel == 0:
                    return texto[i + 1 : j], j + 1
        j += 1
    raise ValueError("grupo sem fim: " + texto[i : i + 80])


def argumentos(texto, i, quantos):
    """Lê [opcional]{a}{b}... a partir de i."""
    while texto[i] in " \n":
        i += 1
    opcional = None
    if texto[i] == "[":
        opcional, i = grupo(texto, i, "[", "]")
    args = []
    for _ in range(quantos):
        while texto[i] in " \n":
            i += 1
        arg, i = grupo(texto, i)
        args.append(arg)
    return opcional, args, i


def troca_macro(texto, nome, quantos, funcao):
    """Substitui \\nome[..]{..}... por funcao(opcional, args)."""
    padrao = re.compile(r"\\" + nome + r"(?![a-zA-Z])\*?")
    saida, pos = [], 0
    while m := padrao.search(texto, pos):
        saida.append(texto[pos : m.start()])
        opcional, args, fim = argumentos(texto, m.end(), quantos)
        saida.append(funcao(opcional, args))
        pos = fim
    return "".join(saida) + texto[pos:]


# --------------------------------------------------------------------------
# Texto simples (títulos de caixas, de códigos e atributos)
# --------------------------------------------------------------------------
SIMBOLOS = {
    r"\log": "log", r"\sqrt": "√", r"\cdot": "·", r"\alpha": "α", r"\le": "≤", r"\ge": "≥",
    r"\ne": "≠", r"\times": "×", r"\varphi": "φ", r"\phi": "φ", r"\pi": "π", r"\bmod": "mod",
    r"\ldots": "…", r"\infty": "∞", r"\oplus": "⊕", r"\mu": "μ", r"\Sigma": "Σ", r"\to": "→",
    r"\max": "max", r"\min": "min", r"\mdc": "mdc", r"\equiv": "≡", r"\sum": "∑", r"\,": " ",
    r"\ ": " ", r"\;": " ", r"\ell": "ℓ", r"\mid": "|", r"\{": "{", r"\}": "}", r"\%": "%",
    r"\mathbin": "", r"\ast": "*", r"\&": "&", r"\_": "_", r"\#": "#", r"\lfloor": "⌊", r"\rfloor": "⌋",
}
SUPER = str.maketrans("0123456789nkm+-", "⁰¹²³⁴⁵⁶⁷⁸⁹ⁿᵏᵐ⁺⁻")


def texto_simples(tex):
    tex = re.sub(r"\\textasciitilde(\{\})?", "\x02", tex)
    tex = re.sub(r"\\texorpdfstring\{((?:[^{}]|\{[^{}]*\})*)\}\{([^{}]*)\}", r"\2", tex)
    tex = re.sub(r"\\cpp\|([^|]*)\|", r"\1", tex)
    tex = re.sub(r"\\(emph|textbf|texttt|textit|termo|mathcal|mathrm|text|mathit)\{([^{}]*)\}", r"\2", tex)
    tex = re.sub(r"\\bigO\{((?:[^{}]|\{[^{}]*\})*)\}", r"O(\1)", tex)
    tex = re.sub(r"\\sqrt\{([^{}]*)\}", r"√\1", tex)
    tex = re.sub(r"\\floor\{([^{}]*)\}", r"⌊\1⌋", tex)
    tex = re.sub(r"\\abs\{((?:[^{}]|\{[^{}]*\})*)\}", r"|\1|", tex)
    tex = re.sub(r"\\frac\{?(\d)\}?\{?(\d)\}?", r"\1/\2", tex)
    tex = re.sub(r"\^\{?([0-9nkm+-]+)\}?", lambda m: m[1].translate(SUPER), tex)
    for chave in sorted(SIMBOLOS, key=len, reverse=True):
        if chave[-1].isalpha():
            tex = re.sub(re.escape(chave) + r"(?![a-zA-Z])\s*", SIMBOLOS[chave] + " ", tex)
        else:
            tex = tex.replace(chave, SIMBOLOS[chave])
    tex = tex.replace("``", "“").replace("''", "”").replace("---", "—").replace("--", "–")
    tex = tex.replace("~", " ").replace("$", "").replace("{", "").replace("}", "")
    return re.sub(r"\s+", " ", tex).replace("( ", "(").replace(" )", ")").replace("\x02", "~").strip()


# --------------------------------------------------------------------------
# Coleta: capítulos, seções e números dos rótulos
# --------------------------------------------------------------------------
class Secao:
    def __init__(self, titulo, label, numero, corpo):
        self.titulo, self.label, self.numero, self.corpo = titulo, label, numero, corpo
        self.slug = label.split(":")[-1] if label else None


class Capitulo:
    def __init__(self, pasta, arquivo, numero, apendice=False):
        self.pasta, self.numero, self.apendice = pasta, numero, apendice
        self.origem = arquivo.parent
        tex = sem_comentarios(arquivo.read_text(encoding="utf-8"))
        tex = expande_inputs(tex, arquivo.parents[2])
        i = tex.index("\\chapter{")
        self.titulo, fim = grupo(tex, i + 8)
        self.label = re.search(r"\\label\{(cap:[^}]*)\}", tex)[1]
        partes = re.split(r"(?=\\section\{)", tex[fim:])
        self.intro = partes[0]
        self.secoes = []
        for n, parte in enumerate(partes[1:], 1):
            titulo, fim = grupo(parte, 8)
            m = re.match(r"\s*\\label\{(sec:[^}]*)\}", parte[fim:])
            label = m[1] if m else None
            if not label:
                label = "sec:x:" + ("problemas" if "Problemas" in titulo else "")
            corpo = parte[fim + (m.end() if m else 0) :]
            self.secoes.append(Secao(texto_simples(titulo), label, f"{numero}.{n}", corpo))

    @property
    def paginas(self):
        return [s for s in self.secoes if not IGNORADAS.search(s.label)]


class PaginaAvulsa:
    """Uma \\section fora dos capítulos: vira uma página sem número."""

    pasta, numero = "praticar", ""

    def __init__(self, arquivo):
        tex = sem_comentarios(arquivo.read_text(encoding="utf-8"))
        titulo, fim = grupo(tex, tex.index("\\section{") + 8)
        self.titulo = texto_simples(titulo)
        self.corpo = re.sub(r"^\s*\\label\{[^}]*\}", "", tex[fim:])


def expande_inputs(tex, raiz):
    def troca(m):
        nome = m[1] if m[1].endswith(".tex") else m[1] + ".tex"
        return expande_inputs(sem_comentarios((raiz / nome).read_text(encoding="utf-8")), raiz)

    return re.sub(r"\\input\{([^}]*)\}", troca, tex)


def numera(capitulos):
    """Repete a numeração da apostila: rótulo -> (tipo, número, página, âncora)."""
    refs = {}
    for cap in capitulos:
        contador = dict.fromkeys(("codigo", "figure", "table", "teorema", "algorithm"), 0)
        refs[cap.label] = ("Apêndice" if cap.apendice else "Capítulo", str(cap.numero), f"{cap.pasta}/index.md", "")
        partes = [("index", cap.intro, None)] + [(s.slug, s.corpo, s) for s in cap.secoes]
        for slug, corpo, secao in partes:
            ignorada = secao is not None and secao not in cap.paginas
            pagina = f"{cap.pasta}/{'index' if ignorada else slug}.md"
            if secao:
                refs[secao.label] = ("Seção", secao.numero, pagina, "")
                secao.codigos = []
            sub = 0
            atual = None
            padrao = re.compile(
                r"\\(subsection)\{|\\(codigo(?:arquivo|shell|make|texto)?)(?=[\[{])"
                r"|\\begin\{(figure|table|longtable|algorithm|definicao|teorema|lema|corolario|proposicao)\}"
                r"|\\label\{([^}]*)\}|\\(caption)\{"
            )
            for m in padrao.finditer(corpo):
                if m[1]:
                    sub += 1
                    atual = ("Seção", f"{secao.numero}.{sub}")
                elif m[2]:
                    contador["codigo"] += 1
                    numero = f"{cap.numero}.{contador['codigo']}"
                    opcional, _, _ = argumentos(corpo, m.end(), 2)
                    rotulo = re.search(r"label=([^,\]]+)", opcional or "")
                    if rotulo:
                        refs[rotulo[1]] = ("Código", numero, pagina, ancora(rotulo[1]))
                elif m[3]:
                    tipo = {"longtable": "table", "figure": "figure", "table": "table", "algorithm": "algorithm"}.get(m[3], "teorema")
                    contador[tipo] += 1
                    nome = {"figure": "Figura", "table": "Tabela", "algorithm": "Algoritmo"}.get(tipo) or CAIXAS[m[3]][1]
                    num = str(contador[tipo]) if tipo == "algorithm" else f"{cap.numero}.{contador[tipo]}"
                    atual = (nome, num)
                elif m[4] and atual and not m[4].startswith("cap:"):
                    refs[m[4]] = (*atual, pagina, ancora(m[4]))
    return refs


def ancora(rotulo):
    prefixo, _, resto = rotulo.partition(":")
    return f"{prefixo}-{resto.split(':')[-1]}" if prefixo != "sec" else resto.split(":")[-1]


# --------------------------------------------------------------------------
# Conversão
# --------------------------------------------------------------------------
class Conversor:
    def __init__(self, capitulos, refs, bib):
        self.capitulos, self.refs, self.bib = capitulos, refs, bib
        self.figuras = {}  # nome -> código TikZ
        self.avisos = []

    def pagina(self, tex, cap, pagina, nivel=2):
        self.cap, self.pag, self.nivel = cap, pagina, nivel
        self.blocos = []
        md = self.converte(tex)
        md = re.sub(r"\n{3,}", "\n\n", md.replace(" ZZSUBZZ", "").replace("** ,", "**,")).strip() + "\n"
        md = md.replace("\\ttformula{", "\\texttt{")
        for padrao, novo in ADAPTACOES:
            md = re.sub(padrao, novo, md)
        for sobra in re.findall(r"ZZ[A-Z]\d+ZZ", md):
            self.avisos.append(f"{pagina}: marcador {sobra} não substituído")
        return md

    def guarda(self, conteudo, tipo="B"):
        self.blocos.append(conteudo)
        marca = f"ZZ{tipo}{len(self.blocos) - 1}ZZ"
        return f"\n\n{marca}\n\n" if tipo == "B" else marca

    # --- referências -----------------------------------------------------
    def link(self, rotulo, curto=False):
        if rotulo not in self.refs:
            self.avisos.append(f"{self.pag}: rótulo desconhecido {rotulo}")
            return rotulo
        tipo, numero, pagina, ancora_ = self.refs[rotulo]
        texto = numero if curto else f"{tipo} {numero}"
        destino = "" if pagina == self.pag and ancora_ else self.relativo(pagina)
        return f"[{texto}]({destino}{'#' + ancora_ if ancora_ else ''})"

    def relativo(self, pagina):
        aqui, la = self.pag.split("/")[0], pagina.split("/")[0]
        return pagina.split("/")[1] if aqui == la else f"../{pagina}"

    def cref(self, args):
        rotulos = [r.strip() for r in args[0].split(",")]
        if len(rotulos) == 1:
            return self.guarda(self.link(rotulos[0]), "I")
        # "Seções 7.2 e 7.3", como o cleveref
        partes, tipo_atual = [], None
        for r in rotulos:
            tipo = self.refs[r][0]
            quantos = sum(self.refs[x][0] == tipo for x in rotulos)
            nome = "" if tipo == tipo_atual else (PLURAL[tipo] if quantos > 1 else tipo) + " "
            partes.append(nome + self.link(r, curto=True))
            tipo_atual = tipo
        texto = ", ".join(partes[:-1]) + " e " + partes[-1]
        return self.guarda(texto, "I")

    def cita(self, opcional, args):
        itens = []
        for chave in args[0].split(","):
            chave = chave.strip()
            itens.append(f"[{self.bib[chave]['rotulo']}]({self.relativo('referencia/bibliografia.md')}#{chave})")
        extra = f", {texto_simples(opcional)}" if opcional else ""
        return self.guarda("(" + "; ".join(itens) + extra + ")", "I")

    # --- blocos ----------------------------------------------------------
    def codigo(self, tipo, opcional, args):
        arquivo, legenda = args
        self.cont_codigo += 1
        if tipo == "arquivo":
            origem = Path(arquivo)
            pasta, nome = origem.parts[1], origem.name
        else:
            pasta, nome = self.cap.pasta_origem, arquivo
        lingua = {"shell": "bash", "make": "makefile", "texto": "vim"}.get(tipo, "cpp")
        rotulo = re.search(r"label=([^,\]]+)", opcional or "")
        numero = f"{self.cap.numero}.{self.cont_codigo}"
        titulo = f"Código {numero} · {texto_simples(legenda)}".replace('"', "”")
        if nome == "vimrc":
            nome_destino = "vimrc"
        else:
            nome_destino = nome
        md = f'```{lingua} title="{titulo}"\n--8<-- "{pasta}/{nome_destino}"\n```'
        if rotulo:
            md = f'<a id="{ancora(rotulo[1])}" class="ancora"></a>\n\n' + md
        return self.guarda(md)

    def listagem(self, corpo, lingua, titulo=None):
        corpo = corpo.strip("\n")
        cab = f' title="{titulo}"' if titulo else ""
        return self.guarda(f"```{lingua}{cab}\n{corpo}\n```")

    def caixa(self, env, opcional, corpo):
        tipo, padrao = CAIXAS[env]
        titulo = padrao
        if env in NUMERADAS:
            self.cont_teorema += 1
            titulo += f" {self.cap.numero}.{self.cont_teorema}"
        if opcional:
            op = self.inline(re.sub(r"^\{(.*)\}$", r"\1", opcional.strip(), flags=re.S))
            if env in NUMERADAS:
                titulo += f" ({op})"
            elif env == "proof":
                titulo = op
            elif env == "exemplo":
                titulo += f": {op}"
            else:
                titulo = op
        rotulo = re.match(r"\s*\\label\{([^}]*)\}", corpo)
        prefixo = ""
        if rotulo:
            prefixo = f'<a id="{ancora(rotulo[1])}" class="ancora"></a>\n\n'
            corpo = corpo[rotulo.end() :]
        titulo = titulo.replace('"', "”")
        dentro = recua(self.converte(corpo), 4)
        marca = "???" if env == "proof" else "!!!"
        return self.guarda(f'{prefixo}{marca} {tipo} "{titulo}"\n\n{dentro}')

    def inline(self, tex):
        return self.converte(tex).strip().replace("\n", " ")

    def figura(self, corpo):
        legenda, rotulo = "", None
        i = corpo.find("\\caption{")
        if i >= 0:
            legenda, fim = grupo(corpo, i + 8)
            corpo = corpo[:i] + corpo[fim:]
        if m := re.search(r"\\label\{([^}]*)\}", corpo):
            rotulo = m[1]
            corpo = corpo[: m.start()] + corpo[m.end() :]
        corpo = re.sub(r"\\centering", "", re.sub(r"^\s*\[[^\]]*\]", "", corpo)).strip()
        self.cont_figura += 1
        nome = ancora(rotulo).replace("fig-", "") if rotulo else f"figura-{self.cont_figura}"
        return self.desenho(corpo, nome, legenda, f"Figura {self.cap.numero}.{self.cont_figura}", rotulo)

    def desenho(self, corpo, nome, legenda="", titulo="", rotulo=None):
        chave = f"{self.cap.pasta}/{nome}"
        self.figuras[chave] = corpo
        caminho = f"../assets/figuras/{chave}.svg"
        alt = re.sub(r"\\[cC]ref\{([^}]*)\}", lambda m: " ".join(self.refs[m[1]][:2]), legenda)
        alt = texto_simples(alt).replace("]", ")").replace("[", "(")
        ident = f' id="{ancora(rotulo)}"' if rotulo else ""
        md = f'<figure class="figura" markdown="span"{ident}>\n![{alt}]({caminho}){{ .diagrama }}\n'
        if titulo:
            md += f"<figcaption markdown=\"span\"><strong>{titulo}.</strong> {self.inline(legenda)}</figcaption>\n"
        return self.guarda(md + "</figure>")

    def tabela(self, corpo):
        """Ambiente table: legenda em cima, com número, e a tabela."""
        legenda, rotulo = "", None
        i = corpo.find("\\caption{")
        if i >= 0:
            legenda, fim = grupo(corpo, i + 8)
            corpo = corpo[:i] + corpo[fim:]
        if m := re.search(r"\\label\{([^}]*)\}", corpo):
            rotulo = m[1]
            corpo = corpo[: m.start()] + corpo[m.end() :]
        corpo = re.sub(r"^\s*\[[^\]]*\]", "", corpo)
        self.cont_tabela += 1
        ident = f'<a id="{ancora(rotulo)}" class="ancora"></a>' if rotulo else ""
        topo = f"{ident}**Tabela {self.cap.numero}.{self.cont_tabela}.** {self.inline(legenda)}\n{{ .legenda }}"
        return self.guarda(topo + "\n\n" + self.converte(corpo))

    def tabular(self, corpo):
        """Tabela em Markdown. As linhas \\multicolumn viram linhas de grupo."""
        if "\\cmidrule" in corpo:  # cabeçalho em dois níveis: a tabela por prova
            self.provas = le_provas(corpo, self.capitulos)
            return self.guarda("<!-- maratona:provas -->")
        corpo = re.sub(r"\\(toprule|midrule|bottomrule|addlinespace|hline|endhead|endfirsthead|endfoot)(\[[^\]]*\])?", "", corpo)
        linhas = []
        for linha in divide(corpo, "\\\\"):
            linha = re.sub(r"^\s*\[[^\]]*\]", "", linha).strip()
            if not linha:
                continue
            celulas = []
            for celula in divide(linha, "&"):
                celula = celula.strip()
                if celula.startswith("\\multicolumn"):
                    _, args, _ = argumentos(celula, 12, 3)
                    conteudo = self.inline(args[2])
                    celulas += [conteudo] + [""] * (int(args[0]) - 1)
                else:
                    celulas.append(self.inline(celula) if celula else "")
            if linhas and celulas == linhas[0]:
                continue  # cabeçalho repetido do longtable
            linhas.append(celulas)
        n = max(map(len, linhas))
        # "|" dentro de célula quebraria a tabela
        saida = []
        for k, celulas in enumerate(linhas):
            celulas = [self.barra(c) for c in celulas] + [""] * (n - len(celulas))
            saida.append("| " + " | ".join(celulas) + " |")
            if k == 0:
                saida.append("|" + "---|" * n)
        return self.guarda("\n".join(saida))

    def barra(self, celula):
        celula = self.restaura(celula)
        if "|" not in celula:
            return celula
        # em matemática: \vert; em código: entidade em <code>
        celula = re.sub(r"\$[^$]*\$", lambda m: re.sub(r" +\$$", "$", m[0].replace("|", r"\vert ")), celula)
        celula = re.sub(
            r"(`+)([^`]*\|[^`]*)\1",
            lambda m: "<code>" + m[2].strip().replace("&", "&amp;").replace("<", "&lt;").replace("|", "&#124;") + "</code>",
            celula,
        )
        return re.sub(r"(?<!\\)\|", "&#124;", celula)

    def restaura(self, md):
        while re.search(r"ZZI(\d+)ZZ", md):
            md = re.sub(r"ZZI(\d+)ZZ", lambda m: self.blocos[int(m[1])], md)
        return md

    # --- conversão principal ----------------------------------------------
    def converte(self, tex):
        tex = self.ambientes(tex)
        tex = self.macros(tex)
        md = pandoc(tex)
        md = self.restaura(md)

        def poe(m):
            recuo = m[1]
            prefixo = " " * len(recuo)
            linhas = self.blocos[int(m[2])].split("\n")
            return "\n".join([recuo + linhas[0]] + [(prefixo + l) if l else l for l in linhas[1:]])

        while re.search(r"^([ \-0-9.]*)ZZB(\d+)ZZ$", md, flags=re.M):
            md = re.sub(r"^([ \-0-9.]*)ZZB(\d+)ZZ$", poe, md, flags=re.M)
        return self.restaura(md)

    def ambientes(self, tex):
        """Troca os ambientes especiais (de fora para dentro) por marcadores."""
        nomes = "|".join([*CAIXAS, "codigocpp", "terminal", "figure", "table", "tabular", "tabularx", "longtable",
                          "center", "tikzpicture", "algorithm", "problemas", "description"])
        padrao = re.compile(
            r"\\begin\{(" + nomes + r")\}|\\(codigo(?:arquivo|shell|make|texto)?)(?=[\[{])|\\(complexidade)(?=\{)"
        )
        saida, pos = [], 0
        while m := padrao.search(tex, pos):
            saida.append(tex[pos : m.start()])
            if m[2]:
                opcional, args, pos = argumentos(tex, m.end(), 2)
                saida.append(self.codigo(m[2][6:], opcional, args))
                continue
            if m[3]:
                _, args, pos = argumentos(tex, m.end(), 2)
                saida.append(self.guarda(
                    '<div class="complexidade" markdown>\n\n'
                    f"**Tempo:** ${args[0].strip()}$\n\n**Memória:** ${args[1].strip()}$\n\n</div>"))
                continue
            env = m[1]
            corpo, pos = ambiente(tex, m.end(), env)
            saida.append(self.trata(env, corpo))
        return "".join(saida) + tex[pos:]

    def trata(self, env, corpo):
        opcional = None
        if env in CAIXAS or env in ("codigocpp", "terminal"):
            j = re.match(r"\s*", corpo).end()
            if corpo[j : j + 1] == "[" and (env != "codigocpp" or "title" in corpo[:12]):
                opcional, fim = grupo(corpo, j, "[", "]")
                corpo = corpo[fim:]
        if env in CAIXAS:
            return self.caixa(env, opcional, corpo)
        if env == "codigocpp":
            titulo = None
            if opcional:
                bruto = re.sub(r"^title=\{(.*)\}$", r"\1", opcional.strip(), flags=re.S)
                bruto = re.sub(r"\\cref\{([^}]*)\}", lambda m: " ".join(self.refs[m[1]][:2]), bruto)
                titulo = texto_simples(bruto)
            return self.listagem(tira_recuo(corpo), "cpp", titulo)
        if env == "terminal":
            return self.listagem(tira_recuo(corpo), "bash")
        if env == "figure":
            return self.figura(corpo)
        if env == "table":
            return self.tabela(corpo)
        if env == "tikzpicture":
            self.cont_solta += 1
            return self.desenho("\\begin{tikzpicture}" + corpo + "\\end{tikzpicture}", f"{Path(self.pag).stem}-{self.cont_solta}")
        if env == "center":
            corpo = re.sub(r"\\renewcommand\{\\arraystretch\}\{[^}]*\}|\\small|\\setlength\{[^}]*\}\{[^}]*\}", "", corpo)
            return "\n\n" + self.ambientes(corpo) + "\n\n"
        if env in ("tabular", "tabularx", "longtable"):
            topo = ""
            _, _, i = argumentos(corpo, 0, 2 if env == "tabularx" else 1)
            corpo = corpo[i:]
            if env == "longtable" and "\\caption" in corpo:
                k = corpo.index("\\caption{")
                legenda, fim = grupo(corpo, k + 8)
                rotulo = re.search(r"\\label\{([^}]*)\}", corpo)
                corpo = corpo[:k] + corpo[max(fim, rotulo.end()) :].lstrip().removeprefix("\\\\")
                self.cont_tabela += 1
                topo = (f'<a id="{ancora(rotulo[1])}" class="ancora"></a>**Tabela {self.cap.numero}.{self.cont_tabela}.** '
                        f"{self.inline(legenda)}\n{{ .legenda }}\n\n")
            tab = self.tabular(corpo)
            return self.guarda(topo + tab.strip()) if topo else tab
        if env == "description":
            corpo = re.sub(r"\\item\[((?:[^\[\]]|\[[^\]]*\])*)\]", r"\\item \\textbf{\1}", corpo)
            return self.ambientes("\\begin{itemize}" + corpo + "\\end{itemize}")
        if env == "algorithm":
            return self.algoritmo(corpo)
        if env == "problemas":
            return ""
        raise ValueError(env)

    def algoritmo(self, corpo):
        legenda = re.search(r"\\caption\{([^}]*)\}", corpo)[1]
        rotulo = re.search(r"\\label\{([^}]*)\}", corpo)[1]
        corpo = re.search(r"\\begin\{algorithmic\}\[1\](.*)\\end\{algorithmic\}", corpo, re.S)[1]
        linhas, nivel = [], 0
        for linha in corpo.strip().split("\n"):
            linha = linha.strip()
            if linha.startswith("\\End"):
                nivel -= 1
                continue
            abre = re.match(r"\\(Procedure|If|ForAll|For|While)\b", linha)
            linha = re.sub(r"\\Comment\{([^}]*)\}", r"  // \1", linha)
            linha = re.sub(r"\\Procedure\{([^}]*)\}\{([^}]*)\}", r"procedimento \1(\2)", linha)
            linha = re.sub(r"\\Call\{([^}]*)\}\{([^}]*)\}", r"\1(\2)", linha)
            linha = re.sub(r"\\If\{([^}]*)\}", r"se \1 então", linha)
            linha = re.sub(r"\\ForAll\{([^}]*)\}", r"para cada \1 faça", linha)
            linha = re.sub(r"\\State\s*", "", linha).replace("\\Return", "retorne")
            linhas.append("    " * nivel + linha)
            nivel += bool(abre)
        return self.guarda(f'<a id="{ancora(rotulo)}" class="ancora"></a>\n\n```text title="Algoritmo · {legenda}"\n' + "\n".join(linhas) + "\n```")

    def macros(self, tex):
        tex = re.sub(r"\\setcounter\{[^}]*\}\{[^}]*\}|\\FloatBarrier|\\addlinespace|\\diretorio\w+\{[^}]*\}", "", tex)
        tex = re.sub(r"\\label\{cap:[^}]*\}", "", tex)
        tex = troca_macro(tex, "termoindice", 1, lambda o, a: "\\termo{" + a[0] + "}")
        for nome in ("indexardef", "indexar", "index"):
            tex = troca_macro(tex, nome, 1, lambda o, a: "\x01")
        tex = re.sub(r"^[ \t\x01]*\x01[ \t\x01]*(?:\n|$)", "", tex, flags=re.M).replace("\x01", "")
        # código em linha: \cpp|...| (ou outro delimitador)
        def cpp(m):
            conteudo = re.sub(r"\s*\n\s*", " ", m[2])
            cerca = "``" if "`" in conteudo else "`"
            return self.guarda(f"{cerca}{conteudo}{cerca}", "I")

        tex = re.sub(r"\\cpp\s*([|!+@/-])(.*?)\1", cpp, tex, flags=re.S)
        tex = troca_macro(tex, "cpp", 1, lambda o, a: self.guarda(f"`{a[0]}`", "I"))
        # dentro de fórmulas, \texttt fica como está
        partes = re.split(r"(?<!\\)\$", tex)
        partes[1::2] = [p.replace("\\texttt{", "\\ttformula{") for p in partes[1::2]]
        tex = "$".join(partes)
        tex = troca_macro(tex, "texttt", 1, lambda o, a: self.guarda("`" + texto_mono(a[0]) + "`", "I"))
        tex = re.sub(r"\s*\((?:p\.~)?\\(?:cpageref|pageref)\{[^}]*\}\)", "", tex)
        tex = troca_macro(tex, "[cC]ref", 1, lambda o, a: self.cref(a))
        tex = troca_macro(tex, "ref", 1, lambda o, a: self.guarda(self.link(a[0], curto=True), "I"))
        tex = troca_macro(tex, "cite", 1, self.cita)
        tex = troca_macro(tex, "termo", 1, lambda o, a: "\\textbf{" + a[0] + "}")
        tex = troca_macro(tex, "nivel", 1, lambda o, a: "★" * int(a[0]) + "☆" * (4 - int(a[0])))
        tex = troca_macro(tex, "ingles", 1, lambda o, a: "(\\emph{" + a[0] + "})")
        tex = troca_macro(tex, "veredito", 1, lambda o, a: "\\textbf{" + a[0] + "}")
        tex = troca_macro(tex, "texorpdfstring", 2, lambda o, a: a[0])

        def paragrafo(o, a):
            return "\n\n\\textbf{" + a[0] + "} "

        tex = troca_macro(tex, "paragraph", 1, paragrafo)

        def subsecao(m_nivel):
            def f(o, a):
                titulo = self.inline(a[0])
                self.subs += 1
                return self.guarda(f"{'#' * m_nivel} {titulo} ZZSUBZZ", "B")
            return f

        tex = troca_macro(tex, "subsection", 1, subsecao(self.nivel))
        tex = troca_macro(tex, "subsubsection", 1, subsecao(self.nivel + 1))
        # rótulo logo depois do título vira o id dele; rótulos soltos, uma âncora
        def rotulo(m):
            bloco = int(m[1])
            self.blocos[bloco] = self.blocos[bloco].replace("ZZSUBZZ", "{ #" + ancora(m[2]) + " }")
            return f"ZZB{bloco}ZZ\n\n"

        tex = re.sub(r"ZZB(\d+)ZZ\s*\\label\{(sec:[^}]*)\}", rotulo, tex)
        tex = re.sub(r"\\label\{[^}]*\}", "", tex)
        tex = tex.replace("\\textasciitilde", "~").replace("{}", "")
        return tex


def texto_mono(tex):
    tex = tex.replace("\\textbackslash", "\\").replace("{}", "").replace("\\textasciitilde", "~")
    tex = re.sub(r"\\([_%#&{}$])", r"\1", tex)
    tex = re.sub(r"\\(emph|textbf)\{([^{}]*)\}", r"\2", tex)
    tex = tex.replace("~", " ")
    return re.sub(r"\s+", " ", re.sub(r"\\ ", " ", tex)).replace("\\ n", "\\n")


def ambiente(tex, i, env):
    """Conteúdo do ambiente aberto logo antes de i, e a posição depois do \\end."""
    nivel = 1
    for m in re.compile(r"\\(begin|end)\{" + re.escape(env) + r"\}").finditer(tex, i):
        nivel += 1 if m[1] == "begin" else -1
        if nivel == 0:
            return tex[i : m.start()], m.end()
    raise ValueError(f"{env} sem fim")


def divide(tex, separador):
    """Divide no separador, fora de chaves, de $ e de ambientes de matriz."""
    partes, atual, nivel, i, cpp = [], "", 0, 0, False
    while i < len(tex):
        if tex.startswith("\\cpp|", i):
            j = tex.index("|", i + 5) + 1
            atual += tex[i:j]
            i = j
            continue
        if nivel == 0 and tex.startswith(separador, i) and not (separador == "&" and i and tex[i - 1] == "\\"):
            partes.append(atual)
            atual = ""
            i += len(separador)
            continue
        if tex[i] == "\\" and i + 1 < len(tex):
            if tex.startswith("\\begin{", i):
                nivel += 1
            elif tex.startswith("\\end{", i):
                nivel -= 1
            atual += tex[i : i + 2]
            i += 2
            continue
        nivel += (tex[i] == "{") - (tex[i] == "}")
        atual += tex[i]
        i += 1
    return partes + [atual]


def recua(texto, n):
    return "\n".join((" " * n + l) if l.strip() else "" for l in texto.strip("\n").split("\n"))


def tira_recuo(texto):
    linhas = texto.strip("\n").split("\n")
    menor = min((len(l) - len(l.lstrip()) for l in linhas if l.strip()), default=0)
    return "\n".join(l[menor:] for l in linhas).rstrip()


FORMATO = ("markdown-smart-raw_attribute-fenced_divs-bracketed_spans-simple_tables-multiline_tables"
           "-grid_tables-header_attributes-raw_html-raw_tex-citations-link_attributes-example_lists-fancy_lists"
           "-implicit_figures-definition_lists-superscript-subscript-strikeout-task_lists-escaped_line_breaks")
CACHE = {}


def pandoc(tex):
    if not tex.strip():
        return ""
    if re.fullmatch(r"\s*(ZZ[BI]\d+ZZ\s*)", tex):
        return tex.strip()
    # atalho: texto curto sem comandos fora das fórmulas (células de tabela)
    fora = re.sub(r"\$[^$]*\$", "", tex)
    if "\n" not in tex.strip() and not re.search(r"[\\{}~%*_<>\[\]`]", fora):
        return tex.strip().replace("``", "“").replace("''", "”").replace("---", "—").replace("--", "–")
    if tex not in CACHE:
        r = subprocess.run(
            ["pandoc", "-f", "latex", "-t", FORMATO, "--wrap=none", "--markdown-headings=atx"],
            input=tex, capture_output=True, text=True)
        if r.returncode:
            raise ValueError(f"pandoc: {r.stderr}\n---\n{tex}")
        CACHE[tex] = r.stdout
    md = CACHE[tex]
    md = md.replace("\u00a0", " ")
    md = re.sub(r"(?<![$\\])\$(?!\$)([^$]+)\$(?!\$)", lambda m: "$" + re.sub(r"\s*\n\s*", " ", m[1]) + "$", md)
    md = re.sub(r"\\(floor|ceil|abs)\*", lambda m: "\\" + m[1].capitalize(), md)
    # fórmula em destaque: em bloco próprio, como o arithmatex espera
    def formula(m):
        recuo = re.match(r"[ ]*", md[md.rfind("\n", 0, m.start()) + 1 :])[0]
        # item de lista: o recuo é o do texto do item
        linha = md[md.rfind("\n", 0, m.start()) + 1 : m.start()]
        if re.match(r"\s*(-|\d+\.) +", linha):
            recuo = " " * len(re.match(r"\s*(-|\d+\.) +", linha)[0])
        corpo = re.sub(r"\s*\x03\s*", "\n" + recuo, m[1].strip(" \x03"))
        return f"\n\n{recuo}$$\n{recuo}{corpo}\n{recuo}$$\n\n{recuo}"

    # cada fórmula numa linha só, para o recuo ser o do texto em volta dela
    md = re.sub(r"\$\$(.+?)\$\$", lambda m: m[0].replace("\n", "\x03"), md, flags=re.S)
    md = re.sub(r"[ ]*\$\$(.+?)\$\$[ ]*", formula, md)
    md = re.sub(r"\n[ ]+\n", "\n\n", md)
    md = re.sub(r"\\(['\"<>|~^@#.!\[\]-])", r"\1", md)
    return md


# --------------------------------------------------------------------------
# Figuras
# --------------------------------------------------------------------------
PREAMBULO = r"""\documentclass[border=2pt,varwidth=30cm]{standalone}
\usepackage[T1]{fontenc}\usepackage[utf8]{inputenc}
\usepackage{amsmath,amssymb,mathtools}
\usepackage{libertinus}\usepackage[scaled=0.92,varqu,var0]{inconsolata}
\usepackage[dvipsnames,svgnames,table]{xcolor}
\usepackage{booktabs,array}
\usepackage{tikz}
\usetikzlibrary{arrows.meta,positioning,shapes,calc,graphs,fit,backgrounds,decorations.pathreplacing,matrix}
\input{figuras}
\DeclarePairedDelimiter{\floor}{\lfloor}{\rfloor}
\DeclarePairedDelimiter{\ceil}{\lceil}{\rceil}
\DeclarePairedDelimiter{\abs}{\lvert}{\rvert}
\newcommand{\bigO}[1]{\mathcal{O}\!\left(#1\right)}
\DeclareMathOperator{\mdc}{mdc}
\begin{document}
"""


def fonte_e_resumo(corpo, apostila):
    fonte = PREAMBULO + corpo + "\n\\end{document}\n"
    return fonte, hashlib.sha256(fonte.encode() + (apostila / "config/figuras.tex").read_bytes()).hexdigest()[:16]


def em_dia(nome, corpo, apostila):
    """O SVG guarda no fim o resumo da fonte com que foi desenhado."""
    destino = FIGURAS / f"{nome}.svg"
    return destino.exists() and fonte_e_resumo(corpo, apostila)[1] in destino.read_text(encoding="utf-8")[-200:]


def desenha(nome, corpo, apostila):
    destino = FIGURAS / f"{nome}.svg"
    fonte, resumo = fonte_e_resumo(corpo, apostila)
    if em_dia(nome, corpo, apostila):
        return None
    destino.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as pasta:
        pasta = Path(pasta)
        shutil.copy(apostila / "config/figuras.tex", pasta)
        (pasta / "f.tex").write_text(fonte, encoding="utf-8")
        r = subprocess.run(["pdflatex", "-interaction=nonstopmode", "-halt-on-error", "f.tex"], cwd=pasta, capture_output=True, text=True, errors="replace")
        if r.returncode:
            return f"figura {nome}: " + " ".join(l for l in r.stdout.split("\n") if l.startswith("!"))
        subprocess.run(["pdftocairo", "-svg", "f.pdf", "f.svg"], cwd=pasta, check=True)
        svg = (pasta / "f.svg").read_text(encoding="utf-8")
    svg = re.sub(r"<!--.*?-->", "", svg, flags=re.S)
    destino.write_text(svg.rstrip() + f"\n<!-- {resumo} -->\n", encoding="utf-8")
    return None


# --------------------------------------------------------------------------
# Bibliografia e problemas
# --------------------------------------------------------------------------
def le_bibliografia(arquivo):
    tex = re.sub(r"^%.*$", "", arquivo.read_text(encoding="utf-8"), flags=re.M)
    entradas = {}
    for m in re.finditer(r"@(\w+)\{([^,]+),", tex):
        corpo, _ = grupo(tex, tex.index("{", m.start()))
        campos = {}
        for c in re.finditer(r"(\w+)\s*=\s*\{", corpo):
            campos[c[1].lower()] = re.sub(r"\s+", " ", re.sub(r"[{}]", "", grupo(corpo, c.end() - 1)[0]))
        entradas[m[2].strip()] = campos
    for chave, campos in entradas.items():
        autores = campos.get("author", campos.get("organization", "")).split(" and ")
        nome = autores[0].split(",")[0] if "," in autores[0] else autores[0].split(" ")[-1] if len(autores[0].split()) < 4 else autores[0]
        if not nome:
            nome = campos.get("title", chave)
        if len(autores) > 1 and autores[0]:
            nome += " et al."
        campos["rotulo"] = nome + (f", {campos['year']}" if campos.get("year") else "")
    return entradas


def grava_bibliografia(bib, usadas):
    linhas = ["---", "title: Bibliografia", "description: Livros, artigos e sites usados no guia.", "---", "", "# Bibliografia", "",
              "Fontes consultadas para escrever as páginas deste guia.", ""]
    for chave in sorted(usadas, key=lambda c: (bib[c]["rotulo"].lower(), c)):
        c = bib[chave]
        autores = c.get("author", c.get("organization", "")).replace(" and ", ", ")
        partes = [f"{autores}." if autores else "", f"*{c['title']}*."]
        detalhe = ", ".join(x for x in (f"v. {c['volume']}" if "volume" in c else "", f"{c['edition']}ª ed." if "edition" in c else "",
                                         c.get("publisher", c.get("journal", c.get("booktitle", ""))), c.get("year", "")) if x)
        if detalhe:
            partes.append(detalhe + ".")
        if "url" in c:
            partes.append(f"[{re.sub(r'^https?://(www[.])?', '', c['url']).split('/')[0]}]({c['url']})")
        linhas.append(f'- <a id="{chave}" class="ancora"></a>' + " ".join(p for p in partes if p))
    destino = DOCS / "referencia/bibliografia.md"
    destino.parent.mkdir(parents=True, exist_ok=True)
    destino.write_text("\n".join(linhas).replace("--", "–").replace("–-", "---").replace("---", "---") + "\n", encoding="utf-8")


def le_problemas(apostila, capitulos):
    """Listas por nível do livro de exercícios, com os resolvidos nele."""
    problemas = {}
    for cap in capitulos:
        pasta = apostila / "pratica" / cap.pasta_origem
        if cap.apendice or not pasta.exists():
            continue
        lista, vistos = [], set()

        def inclui(nome, url, juiz, nivel, tecnicas):
            if url and url not in vistos:
                vistos.add(url)
                lista.append({"nome": texto_simples(nome), "url": url.replace("\\", ""), "juiz": texto_simples(juiz),
                              "nivel": int(nivel), "tecnica": texto_simples(tecnicas)})

        for arquivo in sorted(pasta.glob("problemas/*.tex")):
            tex = arquivo.read_text(encoding="utf-8")
            i = tex.index("\\dadosproblema{")
            dados, _ = grupo(tex, i + 14)
            d = {m[1]: grupo(dados, m.end() - 1)[0] for m in re.finditer(r"(\w+)\s*=\s*\{", dados)}
            nivel = re.search(r"nivel\s*=\s*\{?(\d)", dados)
            inclui(d.get("titulo", ""), d.get("url", ""), d.get("fonte", ""), nivel[1] if nivel else 1, d.get("tecnicas", ""))
        tex = sem_comentarios((pasta / "lista.tex").read_text(encoding="utf-8"))
        troca_macro(tex, "problemalista", 5, lambda o, a: inclui(*a) or "")
        lista.sort(key=lambda p: p["nivel"])
        recomendados = set()
        original = (cap.origem / "capitulo.tex").read_text(encoding="utf-8")
        troca_macro(sem_comentarios(original), "problema", 3, lambda o, a: recomendados.add(a[1].replace("\\", "")) or "")
        for p in lista:
            if p["url"] in recomendados:
                p["essencial"] = True
        problemas[cap.pasta] = lista
    return problemas


def le_simulados(apostila):
    """Os simulados do livro de exercícios, com o gabarito (sem soluções)."""
    pasta = apostila / "pratica" / "A-listas-mistas"
    simulados = []

    def simulado(o, a):
        arquivo, titulo, formato = a
        ps = []
        tex = sem_comentarios((pasta / f"{arquivo}.tex").read_text(encoding="utf-8"))
        troca_macro(tex, "problemamisto", 6, lambda o, a: ps.append(a) or "")
        simulados.append({
            "titulo": texto_simples(titulo), "formato": texto_simples(formato),
            "problemas": [{"nome": texto_simples(nome), "url": url.replace("\\", ""), "juiz": texto_simples(juiz),
                           "nivel": int(nivel), "tecnica": texto_simples(tecnica), "capitulo": cap}
                          for nome, url, juiz, nivel, cap, tecnica in ps]})
        return ""

    troca_macro(sem_comentarios((pasta / "capitulo.tex").read_text(encoding="utf-8")), "simulado", 3, simulado)
    return simulados


def le_provas(corpo, capitulos):
    """Tabela "capítulo x prova" de O que cai na Maratona.

    As duas primeiras linhas são o cabeçalho: os grupos (fases) e os anos.
    """
    corpo = re.sub(r"\\(toprule|midrule|bottomrule)|\\cmidrule(\([^)]*\))?\{[^}]*\}", "", corpo)
    linhas = [[c.strip() for c in divide(l, "&")] for l in divide(corpo, "\\\\") if l.strip()]
    fases = []
    for celula in linhas[0]:
        if celula.startswith("\\multicolumn"):
            _, args, _ = argumentos(celula, 12, 3)
            fases += [texto_simples(args[2])] * int(args[0])
    provas = [{"fase": f, "ano": int(ano)} for f, ano in zip(fases, linhas[1][2:], strict=False)]
    pastas = {str(c.numero): c.pasta for c in capitulos}
    itens = []
    for linha in linhas[2:]:
        letras = ["" if c == "--" else c for c in linha[2 : 2 + len(provas)]]
        total, ate3 = map(int, linha[2 + len(provas) :])
        if sum(len(l.split()) for l in letras) != total:
            raise ValueError(f"O que cai na Maratona: o total do capítulo {linha[0]} não bate com as letras")
        itens.append({"pasta": pastas[linha[0]], "nome": texto_simples(linha[1]), "letras": letras, "total": total, "ate3": ate3})
    return {"provas": provas, "capitulos": itens}


# --------------------------------------------------------------------------
def grava_pagina(caminho, titulo, md, titulo_antigo=None):
    """Troca só o trecho importado; cria a página se ela não existir."""
    destino = DOCS / caminho
    bloco = f"{INICIO}\n\n{md}\n{FIM}"
    if destino.exists():
        antigo = destino.read_text(encoding="utf-8")
        if INICIO in antigo:
            i, j = antigo.index(INICIO), antigo.index(FIM) + len(FIM)
            topo = antigo[:i]
            if titulo_antigo and titulo_antigo != titulo:
                topo = re.sub(rf"^# {re.escape(titulo_antigo)}$", lambda m: f"# {titulo}", topo, count=1, flags=re.M)
            destino.write_text(topo + bloco + antigo[j:], encoding="utf-8")
        else:  # página que era só do site: o texto dela fica depois do importado
            m = re.search(r"^# .+\n", antigo, re.M)
            i = m.end() if m else 0
            destino.write_text(f"{antigo[:i]}\n{bloco}\n\n{antigo[i:].lstrip()}", encoding="utf-8")
        return
    destino.parent.mkdir(parents=True, exist_ok=True)
    destino.write_text(f"# {titulo}\n\n{bloco}\n", encoding="utf-8")


# --------------------------------------------------------------------------
# Menu e topicos.yml
# --------------------------------------------------------------------------
ITEM = re.compile(r'^(?P<recuo> *)- (?:.+: )?(?P<pasta>[\w-]+)/(?P<slug>[\w-]+)\.md\s*$')


def aspas(texto):
    return json.dumps(texto, ensure_ascii=False)


def atualiza_menu(indice):
    """Põe no menu as seções de cada capítulo, na ordem da apostila.

    As páginas que só existem no site continuam depois da mesma vizinha.
    """
    linhas = MENU.read_text(encoding="utf-8").split("\n")
    inicio_nav = linhas.index("nav:")
    fim_anterior = None
    for cap in indice:
        secoes = [f'- {aspas(s["numero"] + " " + s["titulo"])}: {cap["pasta"]}/{s["slug"]}.md' for s in cap["secoes"]]
        titulo = f'- {aspas(str(cap["numero"]) + ". " + cap["titulo"])}:'
        abertura = f'- {cap["pasta"]}/index.md'
        i = next((k for k in range(inicio_nav, len(linhas)) if linhas[k].strip() == abertura), None)
        if i is None:  # capítulo novo: depois do anterior, na mesma aba
            if fim_anterior is None:
                raise ValueError(f"mkdocs.yml: não achei onde pôr o capítulo {cap['pasta']} no menu")
            bloco = [" " * 6 + titulo] + [" " * 10 + l for l in [abertura, *secoes]]
            linhas[fim_anterior:fim_anterior] = bloco
            fim_anterior += len(bloco)
            continue
        recuo = linhas[i][: len(linhas[i]) - len(linhas[i].lstrip())]
        linhas[i - 1] = re.match(" *", linhas[i - 1])[0] + titulo
        fim = i + 1
        while (m := ITEM.match(linhas[fim])) and m["recuo"] == recuo:
            fim += 1
        # páginas do site, agrupadas pela seção que vem antes delas
        slugs, do_site, vizinha = {s["slug"] for s in cap["secoes"]}, {}, None
        for linha in linhas[i + 1 : fim]:
            slug = ITEM.match(linha)["slug"]
            if slug in slugs:
                vizinha = slug
            else:  # sem número, se era uma seção que saiu da apostila
                do_site.setdefault(vizinha, []).append(re.sub(r'- "(\d+|[A-Z])\.\d+ ', '- "', linha))
        novo = do_site.get(None, [])
        for s, linha in zip(cap["secoes"], secoes):
            novo = novo + [recuo + linha] + do_site.get(s["slug"], [])
        linhas[i + 1 : fim] = novo
        fim_anterior = i + 1 + len(novo)
    MENU.write_text("\n".join(linhas), encoding="utf-8")


def resumo_provisorio(chave, titulo):
    """Primeira frase da página, sem marcação; sem uma boa frase, o título."""
    texto = (DOCS / f"{chave}.md").read_text(encoding="utf-8")
    texto = texto[texto.index(INICIO) + len(INICIO) : texto.index(FIM)]
    for paragrafo in re.split(r"\n\s*\n", texto):
        if not re.match(r"\*{0,2}[A-ZÀ-Ú]", paragrafo):
            continue
        frase = re.sub(r"^\*\*[^*]+[.:]\*\*\s*", "", " ".join(paragrafo.split()))
        frase = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", frase)
        frase = re.split(r"(?<=[.?!])\s", re.sub(r"[*`]", "", frase))[0]
        if 20 <= len(frase) <= 160 and frase[-1] in ".?!" and "$" not in frase:
            return frase
    return titulo + "."


def atualiza_topicos(indice):
    """Acrescenta a topicos.yml as seções que faltam, sem mexer nas outras."""
    arquivo = DOCS / "data" / "topicos.yml"
    linhas = arquivo.read_text(encoding="utf-8").rstrip("\n").split("\n")
    conhecidos = yaml.safe_load("\n".join(linhas))
    anterior = None
    for cap in indice:
        for s in cap["secoes"]:
            chave = f'{cap["pasta"]}/{s["slug"]}'
            if chave not in conhecidos:
                # se a anterior não estiver numa linha só, vai para o fim
                k = next((k for k, l in enumerate(linhas) if l.startswith(f"{anterior}: {{")), len(linhas) - 1)
                linhas.insert(k + 1, f"{chave}: {{nivel: importante, resumo: {aspas(resumo_provisorio(chave, s['titulo']))}}}")
            anterior = chave
    arquivo.write_text("\n".join(linhas) + "\n", encoding="utf-8")


# --------------------------------------------------------------------------
# Relatório para o pull request (público: só o que está no site)
# --------------------------------------------------------------------------
def git(*args):
    return subprocess.run(["git", "-c", "core.quotepath=off", *args], cwd=RAIZ, capture_output=True, text=True, check=True).stdout


def secoes_em(ref):
    indice = yaml.safe_load(git("show", f"{ref}:docs/data/capitulos.yml"))
    return {f'{c["pasta"]}/{s["slug"]}': s for c in indice for s in c["secoes"]}


def monta_resumo(indice, base, avisos):
    """Texto do pull request: o que mudou em relação a base."""
    antes = secoes_em(base)
    agora = {f'{c["pasta"]}/{s["slug"]}': s for c in indice for s in c["secoes"]}
    topicos = yaml.safe_load((DOCS / "data/topicos.yml").read_text(encoding="utf-8"))
    mudou = (git("diff", "--name-only", base, "--", "docs", "codigos") + git("ls-files", "--others", "--exclude-standard", "docs", "codigos")).split("\n")
    novas = [k for k in agora if k not in antes]
    saiu = [k for k in antes if k not in agora]
    alteradas = [k for k in agora if k in antes and f"docs/{k}.md" in mudou]

    def nome(chave):
        s = agora.get(chave) or antes[chave]
        return f'{s["numero"]} {s["titulo"]} (`docs/{chave}.md`)'

    partes = ["Conteúdo importado da apostila. O merge publica o site."]
    if novas:
        itens = [f'- [ ] {nome(k)}: nível `{topicos[k]["nivel"]}`, resumo "{topicos[k]["resumo"]}"' for k in novas]
        partes.append("## Seções novas\n\nJá estão no menu. Confira o nível e o resumo, que são provisórios, em "
                      "`docs/data/topicos.yml`. Para mostrar problemas na página, acrescente `tecnicas`.\n\n" + "\n".join(itens))
    if saiu:
        partes.append("## Seções que saíram da apostila\n\nAs páginas continuam no site, sem número. Decida se elas ficam.\n\n"
                      + "\n".join(f"- [ ] {nome(k)}" for k in saiu))
    if alteradas:
        partes.append("## Seções alteradas\n\n" + "\n".join(f"- {nome(k)}" for k in alteradas))
    outros = [("códigos", "codigos/"), ("figuras", "docs/assets/figuras/")]
    contas = [f"{n} {t}" for t, p in outros if (n := sum(m.startswith(p) for m in mudou))]
    for arquivo, nome_ in (("data/problemas.yml", "lista de problemas"), ("data/simulados.yml", "simulados"),
                           ("praticar/o-que-cai.md", "O que cai na Maratona"), ("data/maratona.yml", "tabela por prova"),
                           ("data/provas-comentadas.yml", "lista das provas comentadas")):
        if f"docs/{arquivo}" in mudou:
            contas.append(nome_)
    if n := sum(bool(re.match(r"docs/editoriais/(sbc|final)\d+/", m)) for m in mudou):
        contas.append(f"{n} páginas das provas comentadas")
    if contas:
        partes.append("**Também mudaram:** " + ", ".join(contas) + ".")
    if avisos:
        partes.append(f"**Atenção:** a importação deu {len(avisos)} aviso(s). Os detalhes estão no log da execução, no repositório da apostila.")
    return "\n\n".join(partes) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("apostila", type=Path)
    ap.add_argument("--sem-figuras", action="store_true", help="não redesenha as figuras")
    ap.add_argument("--relatorio", type=Path, help="grava um JSON com o texto do pull request e o número de figuras a desenhar")
    ap.add_argument("--base", default="HEAD", help="com o que comparar no relatório (padrão: HEAD)")
    op = ap.parse_args()
    apostila = op.apostila.resolve()

    capitulos = []
    for pasta in sorted((apostila / "capitulos").glob("[0-9][0-9]-*")):
        if (pasta / "capitulo.tex").exists():
            cap = Capitulo(pasta.name, pasta / "capitulo.tex", int(pasta.name[:2]))
            cap.pasta_origem = pasta.name
            capitulos.append(cap)
    for nome, letra in APENDICES.items():
        cap = Capitulo(nome.lower(), apostila / "apendices" / nome / "apendice.tex", letra, apendice=True)
        cap.pasta_origem = nome
        capitulos.append(cap)

    refs = numera(capitulos)
    bib = le_bibliografia(apostila / "referencias/bibliografia.bib")
    conv = Conversor(capitulos, refs, bib)
    indice = []
    arquivo_indice = DOCS / "data" / "capitulos.yml"
    antigo = yaml.safe_load(arquivo_indice.read_text(encoding="utf-8")) if arquivo_indice.exists() else []
    titulos = {f'{c["pasta"]}/{s["slug"]}': s["titulo"] for c in antigo
               for s in [*c["secoes"], {"slug": "index", "titulo": c["titulo"]}]}
    for cap in capitulos:
        conv.cont_codigo = conv.cont_figura = conv.cont_tabela = conv.cont_teorema = conv.cont_solta = conv.subs = 0
        intro = conv.pagina(cap.intro, cap, f"{cap.pasta}/index.md")
        grava_pagina(f"{cap.pasta}/index.md", cap.titulo, intro, titulos.get(f"{cap.pasta}/index"))
        for s in cap.paginas:
            grava_pagina(f"{cap.pasta}/{s.slug}.md", s.titulo.replace("da apostila", "do guia"),
                         conv.pagina(s.corpo, cap, f"{cap.pasta}/{s.slug}.md"), titulos.get(f"{cap.pasta}/{s.slug}"))
        indice.append({"pasta": cap.pasta, "numero": cap.numero, "titulo": cap.titulo,
                       "secoes": [{"slug": s.slug, "numero": s.numero, "titulo": s.titulo.replace("da apostila", "do guia")} for s in cap.paginas]})
        # códigos usados nas páginas (sem os testes)
        destino = CODIGOS / cap.pasta_origem
        shutil.rmtree(destino, ignore_errors=True)
        for f in sorted((cap.origem / "codigos").glob("*")):
            if f.is_file() and ".test." not in f.name and f.suffix not in (".in", ".out"):
                destino.mkdir(parents=True, exist_ok=True)
                shutil.copy(f, destino / f.name)

    dados = DOCS / "data"
    dados.mkdir(exist_ok=True)
    aviso = "# Gerado por scripts/importar_apostila.py; não edite à mão.\n"
    opcoes = dict(allow_unicode=True, sort_keys=False, width=1000)
    (dados / "capitulos.yml").write_text(aviso + yaml.safe_dump(indice, **opcoes), encoding="utf-8")
    (dados / "problemas.yml").write_text(aviso + yaml.safe_dump(le_problemas(apostila, capitulos), **opcoes), encoding="utf-8")
    # uma cópia da apostila sem estes arquivos não apaga o que já está no site
    if (apostila / "pratica/A-listas-mistas/capitulo.tex").exists():
        simulados = le_simulados(apostila)
        for p in (p for s in simulados for p in s["problemas"]):
            p["capitulo"] = refs[p["capitulo"]][2].split("/")[0]
        (dados / "simulados.yml").write_text(aviso + yaml.safe_dump(simulados, **opcoes), encoding="utf-8")
    if (arquivo_temas := apostila / "pratica/B-provas-sbc/temas.tex").exists():
        temas = PaginaAvulsa(arquivo_temas)
        conv.provas = None
        grava_pagina("praticar/o-que-cai.md", temas.titulo, conv.pagina(temas.corpo, temas, "praticar/o-que-cai.md"))
        (dados / "maratona.yml").write_text(aviso + yaml.safe_dump(conv.provas, **opcoes), encoding="utf-8")
    if (apostila / "pratica/B-provas-sbc/capitulo.tex").exists():
        import importar_provas  # só aqui: ele importa este módulo
        n, avisos = importar_provas.importa(apostila, capitulos, refs)
        print(f"{n} problemas das provas da Maratona")
        conv.avisos += avisos
    usadas = {c for cap in capitulos for t in [cap.intro] + [s.corpo for s in cap.secoes]
              for m in re.finditer(r"\\cite(?:\[[^\]]*\])?\{([^}]*)\}", t) for c in map(str.strip, m[1].split(","))}
    grava_bibliografia(bib, usadas)
    atualiza_menu(indice)
    atualiza_topicos(indice)

    pendentes = [nome for nome, corpo in conv.figuras.items() if not em_dia(nome, corpo, apostila)]
    if not op.sem_figuras:
        with ThreadPoolExecutor(4) as ex:
            conv.avisos += filter(None, ex.map(lambda kv: desenha(*kv, apostila), conv.figuras.items()))
    print(f"{sum(len(c.paginas) + 1 for c in capitulos)} páginas, {len(conv.figuras)} figuras")
    if op.sem_figuras and pendentes:
        print(f"{len(pendentes)} figuras a desenhar: {', '.join(pendentes)}")
    if op.relatorio:
        relatorio = {"figuras_pendentes": len(pendentes) if op.sem_figuras else 0, "resumo": monta_resumo(indice, op.base, conv.avisos)}
        op.relatorio.write_text(json.dumps(relatorio, ensure_ascii=False), encoding="utf-8")
    for aviso in conv.avisos:
        print("aviso:", aviso, file=sys.stderr)
    (Path(tempfile.gettempdir()) / "refs-apostila.json").write_text(json.dumps(refs, ensure_ascii=False))


if __name__ == "__main__":
    main()

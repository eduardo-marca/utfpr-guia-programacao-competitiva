#!/usr/bin/env python3
"""Importa os Editoriais Comentados (LaTeX) para docs/editoriais/.

Uso, a partir da raiz deste repositório:

    python scripts/importar_editoriais.py ../Editoriais-Comentados ../Apostila-Maratona [--sem-figuras]

O que ele faz:

- cada problema vira uma página: docs/editoriais/<contest>/<letra>.md;
- a abertura de cada contest vira docs/editoriais/<contest>/index.md;
- as soluções são copiadas para codigos/editoriais/<contest>/;
- as figuras TikZ viram SVG em docs/assets/figuras/editoriais/;
- docs/data/editoriais-comentados.yml recebe a lista de contests e problemas.
  É por ela que a lista de problemas do site encontra o editorial (pela URL).

Tudo isso é regravado a cada importação: corrija o texto no repositório dos
editoriais. A apostila só é lida para saber a que página do site leva cada
\\apostila{sec:...}. A conversão é a mesma de importar_apostila.py.
"""

import argparse
import re
import shutil
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from types import SimpleNamespace

import yaml

import importar_apostila as ap

DESTINO = ap.DOCS / "editoriais"
CODIGOS = ap.CODIGOS / "editoriais"
DADOS = ap.DOCS / "data" / "editoriais-comentados.yml"
AVISO = "<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->"
ESTRELAS = {n: "★" * n + "☆" * (4 - n) for n in range(1, 5)}
# O livro fala em capítulo e em apostila; aqui são páginas do guia.
ADAPTACOES = [
    (r"As soluções deste capítulo", "As soluções desta página"),
    (r"não estão na apostila", "não estão no guia"),
    (r"não está na apostila", "não está no guia"),
    (r"\bda apostila\b", "do guia"),
    (r"\bna apostila\b", "no guia"),
    (r"\ba apostila\b", "o guia"),
]


class Conversor(ap.Conversor):
    """O conversor da apostila, para páginas um nível mais fundo."""

    def relativo(self, pagina):
        return f"../../{pagina}"

    def desenho(self, *args, **kwargs):
        marca = super().desenho(*args, **kwargs)
        self.blocos[-1] = self.blocos[-1].replace("](../assets/", "](../../assets/").replace("![]", "![Figura explicada no texto]")
        return marca


def prepara(tex):
    """Traduz as macros próprias dos editoriais para as que o conversor conhece."""
    tex = re.sub(r"\\enlargethispage\{[^}]*\}|\\newpage|\\clearpage|\\cmidrule(\([^)]*\))?\{[^}]*\}", "", tex)
    # O conversor tira a barra de \#, que o MathJax exige nas fórmulas.
    tex = re.sub(r"\\\[.*?\\\]", lambda m: m[0].replace(r"\#", r"\unicode{35}"), tex, flags=re.S)
    tex = re.sub(r"\\nivel\{(\d)\}", lambda m: ESTRELAS[int(m[1])], tex)
    tex = ap.troca_macro(tex, "enquote", 1, lambda o, a: f"``{a[0]}''")
    tex = ap.troca_macro(tex, "url", 1, lambda o, a: f"\\href{{{a[0]}}}{{{re.sub(r'^https?://', '', a[0])}}}")
    return ap.troca_macro(tex, "apostila", 1, lambda o, a: f"\\cref{{{a[0]}}} do guia")


def bloco(tex, env):
    """Conteúdo do ambiente env e o texto sem ele."""
    m = re.search(r"\\begin\{" + env + r"\}", tex)
    corpo, fim = ap.ambiente(tex, m.end(), env)
    return corpo, tex[: m.start()], tex[fim:]


def macro(tex, nome):
    """Argumento de \\nome{...} e o texto sem a macro."""
    i = tex.index("\\" + nome + "{")
    arg, fim = ap.grupo(tex, i + len(nome) + 1)
    return arg.strip(), tex[:i] + tex[fim:]


def itens(corpo):
    """Os \\item de primeiro nível."""
    partes, nivel, inicio = [], 0, None
    for m in re.finditer(r"\\(begin|end)\{(?:itemize|enumerate)\}|\\item\b", corpo):
        if m[1]:
            nivel += 1 if m[1] == "begin" else -1
        elif nivel == 0:
            if inicio is not None:
                partes.append(corpo[inicio : m.start()])
            inicio = m.end()
    return [*partes, corpo[inicio:]]


def campos(dados):
    saida = {}
    for m in re.finditer(r"(\w+)\s*=\s*(\{|[^,{}\s]+)", dados):
        saida[m[1]] = ap.grupo(dados, m.end() - 1)[0] if m[2] == "{" else m[2]
    return saida


def fecha(md):
    """Últimos acertos do texto convertido."""
    for padrao, novo in ADAPTACOES:
        md = re.sub(padrao, novo, md)
    return re.sub(r"\n{3,}", "\n\n", md).strip() + "\n"


class Problema:
    def __init__(self, contest, letra, origem, conv):
        self.id, self.letra = f"{contest['id']}/{letra.lower()}", letra
        tex = prepara(ap.sem_comentarios((origem / "problemas" / f"{letra.lower()}.tex").read_text(encoding="utf-8")))
        dados, tex = macro(tex, "dadoseditorial")
        d = campos(dados)
        self.titulo, self.url, self.nivel = ap.texto_simples(d["titulo"]), d["url"].replace("\\", ""), int(d["nivel"])
        self.nota = f"{d['pontos']} pontos" if "pontos" in d else f"rating {d['rating']}"
        self.tecnicas = ap.texto_simples(d["tecnicas"])
        self.md = self.monta(contest, tex, conv)
        destino = CODIGOS / contest["id"]
        destino.mkdir(parents=True, exist_ok=True)
        shutil.copy(origem / "codigos" / f"{letra.lower()}.cpp", destino)

    def monta(self, contest, tex, conv):
        pagina = f"editoriais/{self.id}.md"
        cap = SimpleNamespace(pasta=f"editoriais/{contest['id']}", numero=0)
        conv.cont_codigo = conv.cont_figura = conv.cont_tabela = conv.cont_teorema = conv.cont_solta = conv.subs = 0

        def converte(trecho):
            return conv.pagina(trecho, cap, pagina).strip()

        enunciado, antes, tex = bloco(tex, "enunciado")
        dicas, meio, tex = bloco(tex, "dicas")
        erros, tex, depois = bloco(tex, "erroscomuns")
        no_guia, depois = macro(depois, "naapostila")
        testes, depois = macro(depois, "testes")
        solucao, _, comentarios = tex.replace("\\bloco{", "\\subsection{").partition("\\codigoeditorial")
        comentarios += depois
        if sobra := (antes + meio).strip():
            conv.avisos.append(f"{pagina}: trecho fora dos blocos conhecidos: {sobra[:80]}")

        # as dicas ficam fechadas, para serem lidas uma de cada vez
        fechadas = "\n\n".join(f'??? dica "Dica {n}"\n\n{ap.recua(converte(d), 4)}' for n, d in enumerate(itens(dicas), 1))
        partes = [
            f"---\ntitle: {ap.aspas(self.titulo)}\n"
            f"description: {ap.aspas('Editorial em português de ' + self.titulo + ', do ' + contest['titulo'] + '.')}\n---",
            AVISO,
            f"# {self.titulo}",
            f'<!-- editorial:{self.id} -->',
            "## Enunciado resumido", converte(enunciado),
            "## Dicas", "Abra uma de cada vez e volte a tentar depois de cada uma.", fechadas,
            converte(solucao),
            "## Código", f'```cpp title="{self.titulo.replace(chr(34), "”")}"\n--8<-- "editoriais/{self.id}.cpp"\n```',
            converte(comentarios) if comentarios.strip() else "",
            '!!! cuidado "Erros comuns"\n\n' + ap.recua(converte("\\begin{itemize}" + erros + "\\end{itemize}"), 4),
            "**No guia:** " + converte(no_guia.replace("} do guia", "}")),
            "**Testes:** " + converte(testes),
        ]
        return fecha("\n\n".join(partes))


def le_contest(origem, conv):
    tex = prepara(ap.sem_comentarios((origem / "contest.tex").read_text(encoding="utf-8")))
    _, (id_, titulo, url, data), fim = ap.argumentos(tex, tex.index("\\contest") + 8, 4)
    contest = {"id": id_, "titulo": titulo, "url": url, "data": data}
    letras = re.findall(r"\\problemaeditorial\{(\w+)\}", tex)
    problemas = [Problema(contest, l, origem, conv) for l in letras]
    # a tabela da abertura é refeita pelo site, com links
    _, antes, depois = bloco(tex[fim:], "center")
    texto = re.sub(r"\\problemaeditorial\{\w+\}", "", antes + depois)
    conv.cont_codigo = conv.cont_figura = conv.cont_tabela = conv.cont_teorema = conv.cont_solta = conv.subs = 0
    corpo = conv.pagina(texto, SimpleNamespace(pasta="editoriais", numero=0), f"editoriais/{id_}/index.md")
    pasta = DESTINO / id_
    pasta.mkdir(parents=True, exist_ok=True)
    (pasta / "index.md").write_text(fecha(
        f"---\ntitle: {ap.aspas(titulo)}\ndescription: {ap.aspas('Editoriais em português dos problemas do ' + titulo + '.')}\n---\n\n"
        f"{AVISO}\n\n# {titulo}\n\n<!-- editorial:{id_} -->\n\n{corpo}"), encoding="utf-8")
    for p in problemas:
        (pasta / f"{p.letra.lower()}.md").write_text(p.md, encoding="utf-8")
    contest["problemas"] = [{"letra": p.letra, "nome": p.titulo, "url": p.url, "nivel": p.nivel, "nota": p.nota, "tecnica": p.tecnicas}
                            for p in problemas]
    return contest


def main():
    args = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    args.add_argument("editoriais", type=Path)
    args.add_argument("apostila", type=Path)
    args.add_argument("--sem-figuras", action="store_true", help="não redesenha as figuras")
    op = args.parse_args()
    editoriais, apostila = op.editoriais.resolve(), op.apostila.resolve()

    capitulos = []
    for pasta in sorted((apostila / "capitulos").glob("[0-9][0-9]-*")):
        if (pasta / "capitulo.tex").exists():
            capitulos.append(ap.Capitulo(pasta.name, pasta / "capitulo.tex", int(pasta.name[:2])))
    for nome, letra in ap.APENDICES.items():
        capitulos.append(ap.Capitulo(nome.lower(), apostila / "apendices" / nome / "apendice.tex", letra, apendice=True))
    conv = Conversor(capitulos, ap.numera(capitulos), {})

    # só o que este script gerou; docs/editoriais/index.md é do site
    ordem = re.findall(r"^\s*\\include\{contests/(\w+)/contest\}", (editoriais / "editoriais.tex").read_text(encoding="utf-8"), re.M)
    for id_ in ordem:
        shutil.rmtree(DESTINO / id_, ignore_errors=True)
        shutil.rmtree(CODIGOS / id_, ignore_errors=True)
    contests = [le_contest(editoriais / "contests" / id_, conv) for id_ in ordem]
    # as cores do livro que uma figura usa vão junto com ela
    cores = dict(re.findall(r"^(\\definecolor\{(\w+)\}.*)$", (editoriais / "config/cores.tex").read_text(encoding="utf-8"), re.M))
    figuras = {nome: "".join(linha + "\n" for linha, cor in cores.items() if cor in corpo) + corpo for nome, corpo in conv.figuras.items()}
    DADOS.write_text("# Gerado por scripts/importar_editoriais.py; não edite à mão.\n"
                     + yaml.safe_dump(contests, allow_unicode=True, sort_keys=False, width=1000), encoding="utf-8")
    if not op.sem_figuras:
        with ThreadPoolExecutor(4) as ex:
            conv.avisos += filter(None, ex.map(lambda kv: ap.desenha(*kv, editoriais), figuras.items()))
    print(f"{len(contests)} contests, {sum(len(c['problemas']) for c in contests)} problemas, {len(figuras)} figuras")
    for aviso in conv.avisos:
        print("aviso:", aviso, file=sys.stderr)


if __name__ == "__main__":
    main()

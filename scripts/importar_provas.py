"""Provas da Maratona comentadas: da apostila para docs/editoriais/.

Quem chama é importar.py; não rode sozinho. A origem é o apêndice de
provas do livro de exercícios, livros/pratica/B-provas-sbc/:

- cada prova vira uma pasta: docs/editoriais/sbcAAAA/ (primeira fase) ou
  docs/editoriais/finalAAAA/, com a ordem de ataque no index.md;
- cada problema comentado vira uma página: docs/editoriais/<prova>/<letra>.md;
- os programas vão para codigos/editoriais/<prova>/, completos: com o
  cabeçalho do template e, no lugar do #include, a estrutura da apostila;
- docs/data/provas-comentadas.yml recebe a lista, usada por editoriais.py.

Nada disso vai para o Git: corrija o texto em livros/.
"""

import re
import shutil
from types import SimpleNamespace

import yaml

import importar_apostila as ap
import importar_editoriais as ed

DADOS = ap.DOCS / "data" / "provas-comentadas.yml"
AVISO = "<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->"
SECAO = re.compile(r"\\section\{(Primeira fase|Final) de (\d{4})\}")
# O template da apostila; cada programa leva só as linhas que usa.
TEMPLATE = [
    ("ll", "using ll = long long;"), ("ull", "using ull = unsigned long long;"), ("ld", "using ld = long double;"),
    ("pii", "using pii = pair<int, int>;"), ("pll", "using pll = pair<ll, ll>;"),
    ("vi", "using vi = vector<int>;"), ("vll", "using vll = vector<ll>;"),
    ("all", "#define all(x) (x).begin(), (x).end()"), ("sz", "#define sz(x) (int)(x).size()"),
]
ORDEM = {
    "Primeira fase": "Os problemas estão do mais resolvido para o menos resolvido no Codeforces, até dezembro de 2026. "
                     "O número inclui treinos feitos depois da prova.",
    "Final": "Os problemas estão do mais resolvido para o menos resolvido. O número é o de equipes brasileiras que "
             "resolveram cada um durante a prova. A Final Brasileira usa a prova do Regional Latino-Americano do ICPC, "
             "com enunciados em inglês.",
}


def programa(arquivo, raiz):
    """O programa inteiro, sem depender de outros arquivos."""
    vistos = set()

    def expande(arq):
        def troca(m):
            alvo = arq.parent / m[1]  # as estruturas da apostila incluem as vizinhas
            alvo = (alvo if alvo.exists() else raiz / m[1]).resolve()
            return "" if alvo in vistos else "\n" + expande(alvo) + "\n"

        vistos.add(arq.resolve())
        return re.sub(r'(?:^//[^\n]*Cole aqui[^\n]*\n)?^#include "([^"]+)"[^\n]*\n', troca,
                      arq.read_text(encoding="utf-8"), flags=re.M).strip()

    corpo = expande(arquivo)
    sem_notas = re.sub(r"//[^\n]*", "", corpo)
    usados = {nome for nome, _ in TEMPLATE if re.search(rf"\b{nome}\b", sem_notas)}
    if usados & {"pll", "vll"}:
        usados.add("ll")
    linhas = [linha for nome, linha in TEMPLATE if nome in usados]
    topo = "#include <bits/stdc++.h>\nusing namespace std;\n" + "".join(l + "\n" for l in linhas)
    return f"{topo}\n{corpo}\n"


def le_tabela(corpo):
    """(letra, nome, contagem, nível, técnica) de cada linha da tabela da prova."""
    linhas = []
    corpo, _, _ = ed.bloco(corpo, "tabularx")
    for linha in ap.divide(re.sub(r"\\(toprule|midrule|bottomrule)", "", corpo), "\\\\"):
        celulas = [c.strip() for c in ap.divide(linha, "&")]
        if m := re.fullmatch(r"\\textbf\{([A-Z])\}", celulas[0]):
            nivel = re.search(r"\\nivel\{(\d)\}", linha)
            linhas.append((m[1], ap.texto_simples(celulas[1]), int(celulas[2]), int(nivel[1]), ap.texto_simples(celulas[-1])))
    return linhas


def le_problema(tex):
    """(dados, enunciado, dicas, solução, o que sobrou) de um arquivo de problema."""
    dados, tex = ed.macro(tex, "dadosproblema")
    enunciado, sobra, tex = ed.bloco(tex, "enunciado")
    dicas = ""
    if "\\begin{dicas}" in tex:
        dicas, antes, tex = ed.bloco(tex, "dicas")
        sobra += antes
    solucao, antes, depois = ed.bloco(tex, "solucao")
    return ed.campos(dados), enunciado, dicas, solucao, (sobra + antes + depois).strip()


class Importador:
    aviso = AVISO

    def __init__(self, apostila, capitulos, refs):
        self.apostila = apostila
        self.origem = apostila / "pratica" / "B-provas-sbc"
        self.conv = ed.Conversor(capitulos, refs, {})

    def converte(self, tex, pagina):
        c = self.conv
        c.cont_codigo = c.cont_figura = c.cont_tabela = c.cont_teorema = c.cont_solta = c.subs = 0
        return c.pagina(ed.prepara(tex), SimpleNamespace(pasta="editoriais", numero=0), pagina, nivel=3).strip()

    def problema(self, pagina, nome, arquivo, descricao, marcador, fim=""):
        """Grava a página (sem o .md) e o programa; devolve o endereço do problema."""
        tex = ap.sem_comentarios(arquivo.read_text(encoding="utf-8"))
        d, enunciado, dicas, solucao, sobra = le_problema(tex)
        md, url = f"{pagina}.md", d["url"].replace("\\", "")
        i = solucao.index("\\codigo{")
        _, _, depois = ap.argumentos(solucao, i + 7, 2)
        comentarios = solucao[depois:].strip()
        if sobra:
            self.conv.avisos.append(f"{md}: trecho fora dos blocos conhecidos: {sobra[:80]}")
        partes = [
            f"---\ntitle: {ap.aspas(nome)}\ndescription: {ap.aspas(descricao)}\nproblema: {url}\n---",
            self.aviso,
            f"# {nome}",
            f"<!-- {marcador} -->",
            "## Enunciado resumido", self.enunciado(enunciado, md),
        ]
        if dicas:
            partes += ["## Dicas", "Abra uma de cada vez e volte a tentar depois de cada uma.", self.dicas(dicas, md)]
        partes += ["## Solução", self.converte(solucao[:i], md),
                   "## Código", f'```cpp title="{nome.replace(chr(34), "”")}"\n--8<-- "{pagina}.cpp"\n```']
        if comentarios:
            partes.append(self.converte(comentarios, md))
        if d.get("teoria"):
            partes.append("**No guia:** " + self.converte(f"\\cref{{{d['teoria']}}}.", md))
        self.grava(md, "\n\n".join([*partes, fim]))
        codigo = ap.CODIGOS / f"{pagina}.cpp"
        codigo.parent.mkdir(parents=True, exist_ok=True)
        codigo.write_text(programa(arquivo.parents[1] / "codigos" / f"{arquivo.stem}.cpp", self.apostila), encoding="utf-8")
        return url

    def enunciado(self, tex, pagina):
        return re.sub(r"\b(Limites?:) ", r"**\1** ", self.converte(tex, pagina))

    def dicas(self, tex, pagina):
        """Fechadas, para serem lidas uma de cada vez."""
        return "\n\n".join(f'??? dica "Dica {n}"\n\n{ap.recua(self.converte(t, pagina), 4)}' for n, t in enumerate(ed.itens(tex), 1))

    def grava(self, pagina, md):
        destino = ap.DOCS / pagina
        destino.parent.mkdir(parents=True, exist_ok=True)
        destino.write_text(ed.fecha(md), encoding="utf-8")

    def prova(self, fase, ano, corpo, gym):
        id_ = ("final" if fase == "Final" else "sbc") + ano
        titulo = f"Final Brasileira de {ano}" if fase == "Final" else f"Primeira fase de {ano}"
        prova = {"id": id_, "titulo": titulo, "url": gym, "fase": fase, "ano": int(ano)}
        for base in (ap.DOCS, ap.CODIGOS):
            shutil.rmtree(base / "editoriais" / id_, ignore_errors=True)
        tabela, antes, texto = ed.bloco(corpo, "center")
        problemas = []
        for letra, nome, contagem, nivel, tecnica in le_tabela(tabela):
            p = {"letra": letra, "nome": nome, "url": f"{gym}/problem/{letra}", "nivel": nivel,
                 "nota": f"{contagem} {'aceitos' if fase != 'Final' else 'equipe' if contagem == 1 else 'equipes'}", "tecnica": tecnica}
            arquivo = self.origem / "problemas" / f"{id_}-{letra.lower()}.tex"
            if arquivo.exists():
                url = self.problema(f"editoriais/{id_}/{letra.lower()}", nome, arquivo,
                                    f"Editorial em português de {nome}, da {titulo}.", f"editorial:{id_}/{letra.lower()}")
                if url != p["url"]:
                    raise ValueError(f"{arquivo.name}: o endereço {url} não é o do problema {letra} da prova")
            else:
                p["sem_editorial"] = True
            problemas.append(p)
        citados = re.findall(r"\\resolvido\{([\w-]+)\}", texto)
        com_pagina = [f"{id_}-{p['letra'].lower()}" for p in problemas if "sem_editorial" not in p]
        if sorted(citados) != sorted(com_pagina):
            raise ValueError(f"{titulo}: a tabela e os \\resolvido não têm os mesmos problemas")
        prova["data"] = f"{len(problemas)} problemas, {len(com_pagina)} com editorial"
        prova["problemas"] = problemas
        texto = re.sub(r"\\(resolvido|label)\{[^}]*\}|\\clearpage", "", antes + texto)
        pagina = f"editoriais/{id_}/index.md"
        self.grava(pagina, f"---\ntitle: {ap.aspas(titulo)}\ndescription: {ap.aspas(f'Editoriais em português dos problemas da {titulo}, da Maratona SBC.')}\n---\n\n"
                           f"{AVISO}\n\n# {titulo}\n\n"
                           '!!! cuidado "Faça a prova antes de ler"\n\n    Reúna a equipe e marque cinco horas. '
                           "A ordem da lista e o texto abaixo dela já dão pistas.\n\n"
                           f"{ORDEM[fase]}\n\n<!-- editorial:{id_} -->\n\n{self.converte(texto, pagina)}")
        return prova


def importa(capitulos, refs):
    """Converte as provas; devolve (figuras, avisos)."""
    apostila = ap.LIVROS
    origem = apostila / "pratica" / "B-provas-sbc" / "capitulo.tex"
    imp = Importador(apostila, capitulos, refs)
    tex = ap.sem_comentarios(origem.read_text(encoding="utf-8"))
    gyms = {}  # endereços citados no capítulo: (fase, ano) -> gym
    for url, ano in re.findall(r"\\url\{([^}]*/gym/\d+)\}\s*\((\d{4})\)", tex):
        gyms["Final", ano] = url
    for ano, url in re.findall(r"\\item (\d{4}): \\url\{([^}]*/gym/\d+)\}", tex):
        gyms["Primeira fase", ano] = url
    provas = []
    for parte in re.split(r"(?=\\section\{)", tex):
        if m := SECAO.match(parte):
            provas.append(imp.prova(m[1], m[2], parte[m.end():], gyms[m[1], m[2]]))
    provas.sort(key=lambda p: (-p["ano"], p["fase"] == "Final"))
    DADOS.write_text("# Gerado por scripts/importar_provas.py; não edite à mão.\n"
                     + yaml.safe_dump(provas, allow_unicode=True, sort_keys=False, width=1000), encoding="utf-8")
    print(f"{sum('sem_editorial' not in p for c in provas for p in c['problemas'])} problemas das provas da Maratona")
    return imp.conv.figuras, imp.conv.avisos

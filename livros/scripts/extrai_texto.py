#!/usr/bin/env python3
# =====================================================================
#  extrai_texto.py — tira o texto em português dos fontes, sem comandos
#
#  Usado por scripts/ortografia.sh. Imprime "arquivo:linha:texto", sem
#  comandos do LaTeX, matemática, códigos, rótulos, links e termos entre
#  aspas graves (Markdown). Dos .cpp, só saem os comentários.
#
#  Uso: python3 scripts/extrai_texto.py arquivo...
# =====================================================================
import re
import sys

# Ambientes cujo conteúdo não é texto em português
AMBIENTES = ("codigocpp|terminal|equation|align|gather|displaymath|"
             "tikzpicture|algorithmic")
# Comandos cujo primeiro argumento não é texto
SEM_TEXTO = ("label|cref|Cref|ref|pageref|eqref|autoref|cite|url|input|include|"
             "begin|end|ingles|bigO|bigTheta|complexidade|diretoriocapitulo|"
             "diretoriopratica|resolvido|exercicio|nivel|apostila|texttt|"
             "vspace|hspace|usepackage|includegraphics|capitulopratica|"
             "usetikzlibrary|definecolor|hypersetup|tikzset|setlength|"
             "resumocaderno|resumocompleto|codigocaderno|codigocompleto|"
             "documentclass|color|textcolor|bibliographystyle|bibliography|addbibresource|newlabel|gabaritosimulados|simulado")
ARG = r"\{(?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*\}"


def branco(m):
    """Troca o trecho por espaços, preservando as quebras de linha."""
    return re.sub(r"[^\n]", " ", m.group(0))


def so_tecnicas(m):
    """De \\dadosproblema ou \\dadoseditorial, mantém só o valor de tecnicas=."""
    t = m.group(0)
    k = re.search(r"tecnicas\s*=\s*(\{[^{}]*\}|[^,}]*)", t)
    if not k:
        return branco(m)
    a, b = k.span(1)
    return re.sub(r"[^\n]", " ", t[:a]) + t[a:b] + \
        re.sub(r"[^\n]", " ", t[b:])


def limpa_tex(t):
    t = re.sub(r"(?<!\\)%.*", branco, t)
    t = re.sub(r"\\begin\{(" + AMBIENTES + r")(\*?)\}.*?\\end\{\1\2\}",
               branco, t, flags=re.S)
    t = re.sub(r"\\(?:cpp|verb|lstinline)\*?(\W).*?\1", branco, t)
    t = re.sub(r"\\\[.*?\\\]", branco, t, flags=re.S)
    t = re.sub(r"\\\$", "  ", t)
    t = re.sub(r"\$\$.*?\$\$|\$[^$]*\$", branco, t, flags=re.S)
    # \codigo...[opções]{arquivo}{Legenda} e \href{url}{texto}: sai o 1º
    t = re.sub(r"\\(?:codigo\w*|href)\*?(?:\[[^\]]*\])?" + ARG, branco, t)
    # \problemalista{Nome}{url}{Juiz}{nível}{técnicas}: ficam as técnicas
    t = re.sub(r"\\problemalista\s*" + r"\s*".join([ARG] * 4), branco, t)
    # \problema{Nome}{url}{Juiz}...: nomes próprios de problemas e juízes
    t = re.sub(r"\\problema(?:misto)?\s*" + ARG + r"(?:\s*" + ARG +
               ")*", branco, t)
    t = re.sub(r"\\dados(?:problema|editorial)\s*" + ARG, so_tecnicas, t)
    # \contest{id}{Título}{url}{data}: fica a data
    t = re.sub(r"\\contest\s*" + r"\s*".join([ARG] * 3), branco, t)
    # Colunas das tabelas: \begin{tabular}{lcc}, \begin{tabularx}{largura}{lX}
    t = re.sub(r"\\begin\{(?:tabular|longtable)\}\s*" + ARG +
               r"|\\begin\{tabularx\}\s*" + ARG + r"\s*" + ARG, branco, t)
    # Rótulos passados a outras macros
    t = re.sub(r"\b(?:tab|fig|cap|sec|cod):[\w:-]+", branco, t)
    # Chave de ordenação do índice, sem acentos: \indexar{chave@termo}
    t = re.sub(r"(?<=[{!])[^{}!@\n]+@", branco, t)
    t = re.sub(r"\\(?:" + SEM_TEXTO + r")\*?(?:\[[^\]]*\])?" + ARG, branco, t)
    t = re.sub(r"\\-", "", t)
    # Opções soltas ([htbp], [label=...]) e remissões do índice (|see{...})
    t = re.sub(r"\[(?:[htbpH!]+|[^\]\n]*=[^\]\n]*)\]", branco, t)
    t = re.sub(r"\|see(?=\{)", branco, t)
    t = re.sub(r"\\[a-zA-Z@]+\*?(?:\[[^\]\n]*\])?", branco, t)
    return re.sub(r"\\.", "  ", t)


def limpa_md(t):
    t = re.sub(r"```.*?```", branco, t, flags=re.S)
    t = re.sub(r"`[^`]*`", branco, t)
    t = re.sub(r"\b[\w-]+\.(?:pdf|md|tex|cpp|sh)\b|\]\([^)]*\)|https?://\S+|\$[^$]*\$", branco, t)
    return t


def limpa_cpp(t):
    """Mantém só os comentários, sem os identificadores do próprio código."""
    linhas = [linha.partition("//") for linha in t.split("\n")]
    nomes = set(re.findall(r"[A-Za-z_]\w*", " ".join(x[0] for x in linhas)))
    saida = []
    for _, _, c in linhas:
        # nomes de arquivos, chamadas, expressões e palavras com dígitos
        c = re.sub(r"https?://\S+|\b[\w-]+\.\w+|\b\w*[\[(_<=]\S*|\b\w*\d\w*",
                   branco, c)
        c = re.sub(r"\b[A-Za-z_]\w*\b",
                   lambda m: branco(m) if m.group(0) in nomes else m.group(0),
                   c)
        saida.append(c)
    return "\n".join(saida)


for nome in sys.argv[1:]:
    with open(nome, encoding="utf-8") as f:
        texto = f.read()
    if nome.endswith(".tex"):
        texto = limpa_tex(texto)
    elif nome.endswith(".md"):
        texto = limpa_md(texto)
    else:
        texto = limpa_cpp(texto)
    for i, linha in enumerate(texto.split("\n"), 1):
        if linha.strip():
            print(f"{nome}:{i}:{linha}")

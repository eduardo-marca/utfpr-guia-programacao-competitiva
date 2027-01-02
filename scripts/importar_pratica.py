"""Prática Comentada, capítulos 1 a 16: as soluções e os exercícios de papel.

Quem chama é importar.py; não rode sozinho. A origem são os arquivos
livros/pratica/NN-capitulo/problemas/:

- cada problema de juiz vira uma página, docs/editoriais/pratica/<id>.md, com
  o programa em codigos/editoriais/pratica/. Se ele já tem um editorial escrito
  para o site, em docs/editoriais/problemas/, vale esse, e a página não é feita;
- os exercícios de papel (papel-*.tex) vão todos para docs/praticar/papel.md, e
  docs/data/papel.yml recebe a lista, usada por site_hooks.py.

Nada disso vai para o Git: corrija o texto em livros/.
"""

import re
import shutil

import yaml

import editoriais
import importar_apostila as ap
import importar_editoriais as ed
import importar_provas as provas

DADOS = ap.DOCS / "data" / "papel.yml"
PASTA = "editoriais/pratica"
PAPEL = "praticar/papel.md"


class Importador(provas.Importador):
    aviso = "<!-- Gerado por scripts/importar_pratica.py; não edite à mão. -->"

    def converte(self, tex, pagina):
        # o livro cita a apostila; aqui a seção é outra página do próprio guia
        return re.sub(r"(\]\([^()]*\)) do guia\b", r"\1", super().converte(tex, pagina))

    def testes(self, arquivo):
        """O comentário do começo do programa de teste diz com o que ele compara."""
        teste = arquivo.parents[1] / "codigos" / f"{arquivo.stem}.test.cpp"
        if not teste.exists():
            return "**Testes:** o código passa em um caso de exemplo. Sem envio ao juiz."
        linhas = re.match(r"(?://[^\n]*\n)*", teste.read_text(encoding="utf-8"))[0].splitlines()
        texto = " ".join(l.removeprefix("//").strip() for l in linhas)
        if not re.match(r"(Compara|Confere|Verifica) ", texto):
            self.conv.avisos.append(f"{teste.name}: o primeiro comentário deve começar com Compara, Confere ou Verifica")
        texto = re.sub(r"\bO\(([^()]*)\)", r"$\\bigO{\1}$", texto[:1].lower() + texto[1:])
        return f"**Testes:** o código passa em um caso de exemplo e em um programa de teste que {texto} Sem envio ao juiz."

    def solucao(self, arquivo):
        d, *_ = provas.le_problema(ap.sem_comentarios(arquivo.read_text(encoding="utf-8")))
        nome = ap.texto_simples(d["titulo"])
        self.problema(f"{PASTA}/{arquivo.stem}", nome, arquivo,
                      f"Editorial em português de {nome} ({ap.texto_simples(d['fonte'])}).", "editorial:problema", self.testes(arquivo))

    def papel(self, arquivo, cap):
        """Um exercício de papel: (texto, dados para as outras páginas)."""
        d, enunciado, dicas, solucao, sobra = provas.le_problema(ap.sem_comentarios(arquivo.read_text(encoding="utf-8")))
        if sobra:
            self.conv.avisos.append(f"{arquivo.name}: trecho fora dos blocos conhecidos: {sobra[:80]}")
        nome, tecnica = ap.texto_simples(d["titulo"]), ap.texto_simples(d["tecnicas"])
        # a lista é numerada com letras, como no livro: ver .letras em style.css
        md = "\n\n".join([
            f"### {nome} {{ #{arquivo.stem} }}",
            f"{ed.ESTRELAS[int(d['nivel'])]} · {tecnica} · " + self.converte(f"\\cref{{{d['teoria']}}}", PAPEL) + "\n{ .legenda }",
            '<div class="letras" markdown>',
            self.enunciado(enunciado, PAPEL),
            self.dicas(dicas, PAPEL),
            f'??? solucao "Solução"\n\n{ap.recua(self.converte(solucao, PAPEL), 4)}',
            "</div>",
        ])
        teoria = self.conv.refs[d["teoria"]][2].removesuffix(".md")
        return md, {"id": arquivo.stem, "nome": nome, "tecnica": tecnica, "capitulo": cap.pasta, "pagina": teoria}


def importa(capitulos, refs):
    """Converte as soluções e os exercícios de papel; devolve (figuras, avisos)."""
    imp = Importador(ap.LIVROS, capitulos, refs)
    for base in (ap.DOCS, ap.CODIGOS):
        shutil.rmtree(base / PASTA, ignore_errors=True)
    do_site = {editoriais.chave(url) for url in editoriais.le_proprios("problemas").values()}
    solucoes, papel, partes = 0, [], []
    for cap in capitulos:
        pasta = ap.LIVROS / "pratica" / cap.pasta_origem
        if cap.apendice or not pasta.exists():
            continue
        # na ordem do livro: um exercício pode continuar o anterior
        tex = ap.sem_comentarios((pasta / "capitulo.tex").read_text(encoding="utf-8"))
        ids = re.findall(r"\\(?:resolvido|exercicio)\{([\w-]+)\}", tex)
        if sobra := {f.stem for f in pasta.glob("problemas/*.tex")} ^ set(ids):
            raise ValueError(f"pratica/{cap.pasta_origem}: no capítulo ou na pasta, mas não nos dois: {', '.join(sorted(sobra))}")
        do_capitulo = []
        for id_ in ids:
            arquivo = pasta / "problemas" / f"{id_}.tex"
            if id_.startswith("papel-"):
                md, dados = imp.papel(arquivo, cap)
                do_capitulo.append(md)
                papel.append(dados)
                continue
            url = re.search(r"\burl\s*=\s*\{([^}]*)\}", arquivo.read_text(encoding="utf-8"))[1].replace("\\", "")
            if editoriais.chave(url) not in do_site:
                imp.solucao(arquivo)
                solucoes += 1
        if do_capitulo:
            partes += [f"## {cap.numero}. {cap.titulo} {{ #cap-{cap.numero} }}", *do_capitulo]
    ap.grava_pagina(PAPEL, "Exercícios de papel", ed.fecha("\n\n".join(partes)))
    DADOS.write_text("# Gerado por scripts/importar_pratica.py; não edite à mão.\n"
                     + yaml.safe_dump(papel, allow_unicode=True, sort_keys=False, width=1000), encoding="utf-8")
    print(f"{solucoes} soluções da Prática Comentada e {len(papel)} exercícios de papel")
    return imp.conv.figuras, imp.conv.avisos

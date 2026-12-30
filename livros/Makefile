# =====================================================================
#  Makefile da apostila
#
#  PDFs:
#    make            apostila.pdf            versão de trabalho (com pendências)
#    make limpo      apostila-limpo.pdf      sem as caixas \pendente
#    make impressao  apostila-impressao.pdf  frente e verso, sem pendências,
#                                            links sem cor (para imprimir)
#    make caderno    caderno.pdf             caderno de consulta compacto
#                                            (até 25 páginas)
#    make caderno-completo  caderno-completo.pdf  todas as implementações,
#                                            sem limite de páginas
#    make pratica    pratica.pdf             livro de exercícios (usa os
#                                            rótulos da última compilação
#                                            da apostila: rode make antes)
#    make editoriais editoriais.pdf          contests comentados (idem)
#    make todos      todos os PDFs acima (a apostila e os cadernos em
#                    paralelo; depois os outros dois livros)
#
#  Durante a escrita (rápido):
#    make capitulo CAP=14         apostila-capitulo.pdf só com o Cap. 14
#                                 (CAP="14 15", CAP=grafos, CAP=A...)
#    make watch [CAP=14]          recompila ao salvar (a apostila inteira
#                                 ou só os capítulos de CAP)
#
#  Outros:
#    make codigos    compila/testa os códigos C++ (só os que mudaram;
#                    SEM_CACHE=1 para testar todos)
#    make ortografia confere a ortografia dos textos (requer aspell com
#                    os dicionários pt_BR e en)
#    make verificar  codigos + todos os PDFs (use antes de cada commit)
#    make clean      remove arquivos gerados
# =====================================================================
LATEXMK := latexmk

.PHONY: all pdf limpo impressao caderno caderno-completo pratica editoriais todos \
        capitulo watch codigos ortografia verificar clean

all: pdf

pdf:
	$(LATEXMK) apostila.tex
	@cp build/apostila.pdf apostila.pdf
	@echo "PDF gerado: apostila.pdf"

# Cada variação tem a sua pasta em build/ (ver .latexmkrc).
limpo:
	$(LATEXMK) -outdir=build/limpo -jobname=apostila-limpo \
	  -pretex='\def\versaolimpa{}' apostila.tex
	@cp build/limpo/apostila-limpo.pdf apostila-limpo.pdf
	@echo "PDF gerado: apostila-limpo.pdf"

impressao:
	$(LATEXMK) -outdir=build/impressao -jobname=apostila-impressao \
	  -pretex='\PassOptionsToClass{twoside}{book}\def\versaoimpressao{}' \
	  apostila.tex
	@cp build/impressao/apostila-impressao.pdf apostila-impressao.pdf
	@echo "PDF gerado: apostila-impressao.pdf"

caderno:
	$(LATEXMK) caderno.tex
	@cp build/caderno.pdf caderno.pdf
	@echo "PDF gerado: caderno.pdf"
	@bash scripts/paginas_caderno.sh

caderno-completo:
	$(LATEXMK) -jobname=caderno-completo \
	  -pretex='\def\versaocadernocompleto{}' caderno.tex
	@cp build/caderno-completo.pdf caderno-completo.pdf
	@echo "PDF gerado: caderno-completo.pdf"
	@bash scripts/paginas_caderno.sh caderno-completo

# Livro de exercícios: pasta própria em build/pratica. As referências à
# apostila vêm dos rótulos da última compilação dela (make ou make limpo).
pratica:
	@bash scripts/rotulos_apostila.sh build/pratica
	$(LATEXMK) -outdir=build/pratica pratica.tex
	@cp build/pratica/pratica.pdf pratica.pdf
	@echo "PDF gerado: pratica.pdf"

# Contests comentados: como o livro de exercícios, em build/editoriais.
editoriais:
	@bash scripts/rotulos_apostila.sh build/editoriais
	$(LATEXMK) -outdir=build/editoriais editoriais.tex
	@cp build/editoriais/editoriais.pdf editoriais.pdf
	@echo "PDF gerado: editoriais.pdf"

# As variações são independentes: compila todas ao mesmo tempo. Os outros
# dois livros vêm depois, porque usam os rótulos da apostila.
todos:
	@$(MAKE) --no-print-directory -j5 -Otarget \
	  pdf limpo impressao caderno caderno-completo
	@$(MAKE) --no-print-directory -j2 -Otarget pratica editoriais

# Só alguns capítulos (\includeonly). Usa a mesma pasta build/ da
# apostila: numeração, páginas e referências dos outros capítulos vêm
# da última compilação completa (rode "make" de vez em quando).
CAP ?=
PARTES = $(shell bash scripts/capitulos.sh $(CAP))
capitulo:
	@test -n "$(CAP)" || { echo 'Use: make capitulo CAP=14  (ou CAP="14 15", CAP=grafos, CAP=A)'; exit 1; }
	@test -n "$(PARTES)" || { echo 'Nenhum capítulo encontrado para CAP=$(CAP).'; exit 1; }
	@test -f build/apostila.aux || echo 'Aviso: sem compilação completa anterior; rode "make" para ter as referências dos outros capítulos.'
	$(LATEXMK) -jobname=apostila-capitulo \
	  -pretex='\def\capitulosparciais{$(PARTES)}' apostila.tex
	@cp build/apostila-capitulo.pdf apostila-capitulo.pdf
	@echo "PDF gerado: apostila-capitulo.pdf ($(PARTES))"

watch:
ifeq ($(strip $(CAP)),)
	$(LATEXMK) -pvc apostila.tex
else
	$(LATEXMK) -pvc -jobname=apostila-capitulo \
	  -pretex='\def\capitulosparciais{$(PARTES)}' apostila.tex
endif

codigos:
	@bash scripts/testar_codigos.sh
	@echo
	@bash scripts/codigos_fora_do_caderno.sh

ortografia:
	@bash scripts/ortografia.sh

verificar: codigos
	@$(MAKE) --no-print-directory todos

clean:
	rm -rf build apostila.pdf apostila-limpo.pdf apostila-impressao.pdf \
	  apostila-capitulo.pdf caderno.pdf caderno-completo.pdf pratica.pdf \
	  editoriais.pdf

# Makefile para a prova: deixe na pasta das soluções.
#   make A          compila A.cpp (otimizado, com avisos)
#   make A.dbg      compila A.cpp para depuração (sanitizers, -DLOCAL)
#   make A.run      compila e roda os exemplos A1.in, A2.in, ...
#                   comparando com A1.out, A2.out, ... (se existirem)
#   make A.drun     o mesmo que A.run, com a versão de depuração
#   make clean      apaga executáveis e saídas (.res)
# ATENÇÃO: as linhas de comando das regras começam com TAB, não espaços.
CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Wshadow
DBGFLAGS = -std=c++17 -g -Wall -Wextra -Wshadow -DLOCAL \
           -fsanitize=address,undefined -D_GLIBCXX_DEBUG

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

%.dbg: %.cpp
	$(CXX) $(DBGFLAGS) $< -o $@

# Roda ./$(1) com cada exemplo $(2)[0-9]*.in; para no primeiro erro.
define rodar
	@for f in $(2)[0-9]*.in; do \
	  [ -e "$$f" ] || { echo "nenhum $(2)*.in"; exit 1; }; \
	  r=$${f%.in}.res; o=$${f%.in}.out; \
	  timeout 5 ./$(1) < "$$f" > "$$r" || { echo "$$f: ERRO/TEMPO"; exit 1; }; \
	  if [ ! -e "$$o" ]; then echo "$$f: (sem .out)"; cat "$$r"; \
	  elif diff -b "$$r" "$$o" > /dev/null; then echo "$$f: ok"; \
	  else echo "$$f: RESPOSTA ERRADA"; diff -b "$$r" "$$o"; exit 1; fi; \
	done
endef

%.run: %
	$(call rodar,$*,$*)

%.drun: %.dbg
	$(call rodar,$*.dbg,$*)

clean:
	rm -f $(basename $(wildcard *.cpp)) *.dbg *.res

.PHONY: clean
.SECONDARY:   # não apaga A e A.dbg depois de "make A.run" / "make A.drun"

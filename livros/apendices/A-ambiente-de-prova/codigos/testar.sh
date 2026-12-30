#!/usr/bin/env bash
# testar.sh: compila uma solução e confere com os exemplos do enunciado.
# Uso: ./testar.sh A     compila A.cpp e roda A1.in, A2.in, ...,
#                        comparando com A1.out, A2.out, ... (se existirem)
#      DEBUG=1 ./testar.sh A   compila com sanitizers e STL em modo debug
set -u
p=${1%.cpp}
FLAGS="-std=c++17 -O2 -Wall -Wextra -Wshadow"
if [ "${DEBUG:-0}" = 1 ]; then
    FLAGS="-std=c++17 -g -Wall -Wextra -Wshadow -fsanitize=address,undefined -D_GLIBCXX_DEBUG"
fi
g++ $FLAGS "$p.cpp" -o "$p" || exit 1
ok=1
for ent in "$p"[0-9]*.in; do
    [ -e "$ent" ] || { echo "Nenhum arquivo $p<n>.in encontrado."; break; }
    esp="${ent%.in}.out"
    saida=$(timeout 5 "./$p" < "$ent"); rc=$?
    if [ $rc -eq 124 ]; then
        echo "$ent: TEMPO ESGOTADO (5 s)"; ok=0
    elif [ $rc -ne 0 ]; then
        echo "$ent: ERRO DE EXECUÇÃO (código $rc)"; ok=0
    elif [ -e "$esp" ] && ! diff -b <(echo "$saida") "$esp" > /dev/null; then
        echo "$ent: RESPOSTA ERRADA"; diff -b <(echo "$saida") "$esp" | head -20; ok=0
    else
        echo "$ent: ok"
    fi
done
[ $ok = 1 ]

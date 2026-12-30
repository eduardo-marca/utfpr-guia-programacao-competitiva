#!/usr/bin/env bash
# stress.sh: compara uma solução com uma força bruta em testes aleatórios.
# Uso: ./stress.sh sol.cpp bruta.cpp gerador.cpp [quantidade=1000]
# Para no primeiro teste em que as saídas diferem e mostra o caso.
set -u
n=${4:-1000}
exe() { case "$1" in */*) echo "${1%.cpp}" ;; *) echo "./${1%.cpp}" ;; esac; }
for f in "$1" "$2" "$3"; do
    g++ -std=c++17 -O2 "$f" -o "${f%.cpp}" || exit 1
done
sol=$(exe "$1"); bru=$(exe "$2"); ger=$(exe "$3")
for ((i = 1; i <= n; i++)); do
    "$ger" "$i" > stress.in
    if ! "$sol" < stress.in > stress.sol; then
        echo "Erro de execução da solução no teste $i:"; cat stress.in; exit 1
    fi
    "$bru" < stress.in > stress.bru
    if ! diff -bq stress.sol stress.bru > /dev/null; then
        echo "Diferença no teste $i (semente $i)"
        echo "--- entrada";      cat stress.in
        echo "--- solução";      cat stress.sol
        echo "--- força bruta";  cat stress.bru
        exit 1
    fi
done
echo "OK: $n testes com a mesma saída."

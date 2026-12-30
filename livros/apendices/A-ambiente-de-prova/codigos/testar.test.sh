#!/usr/bin/env bash
# Testa o testar.sh: aceita saída certa e acusa resposta errada.
set -u
dir=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
cd "$tmp" || exit 1
cp "$dir/testar.sh" .
cat > A.cpp <<'FIM'
#include <bits/stdc++.h>
int main() { long long a, b; std::cin >> a >> b; std::cout << a + b << '\n'; }
FIM
printf '1 2\n' > A1.in;  printf '3\n' > A1.out
printf '10 5\n' > A2.in; printf '15\n' > A2.out
bash testar.sh A > s1.txt || { echo "falhou com saídas certas"; cat s1.txt; exit 1; }
printf '16\n' > A2.out
if bash testar.sh A > s2.txt; then echo "não acusou resposta errada"; exit 1; fi
grep -q "A2.in: RESPOSTA ERRADA" s2.txt || { echo "mensagem inesperada"; cat s2.txt; exit 1; }

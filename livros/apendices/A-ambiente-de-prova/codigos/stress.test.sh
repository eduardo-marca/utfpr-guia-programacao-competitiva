#!/usr/bin/env bash
# Testa o stress.sh: soluções iguais passam; uma solução errada é pega.
set -u
dir=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
cd "$tmp" || exit 1
cp "$dir/gerador.cpp" "$dir/stress.sh" .
cat > bruta.cpp <<'FIM'
#include <bits/stdc++.h>
int main() { int n; long long s = 0, x; std::cin >> n;
             while (n--) { std::cin >> x; s += x; } std::cout << s << '\n'; }
FIM
cp bruta.cpp certa.cpp
cat > errada.cpp <<'FIM'
#include <bits/stdc++.h>
int main() { int n; long long s = 0, x; std::cin >> n;  // ignora negativos
             while (n--) { std::cin >> x; if (x > 0) s += x; } std::cout << s << '\n'; }
FIM
bash stress.sh certa.cpp bruta.cpp gerador.cpp 30 > saida1.txt || { echo "falhou com solução certa"; cat saida1.txt; exit 1; }
if bash stress.sh errada.cpp bruta.cpp gerador.cpp 30 > saida2.txt; then
    echo "não detectou a solução errada"; exit 1
fi
grep -q "Diferença no teste" saida2.txt || { echo "mensagem inesperada"; cat saida2.txt; exit 1; }

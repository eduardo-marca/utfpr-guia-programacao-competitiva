#!/usr/bin/env bash
# Testa o Makefile: compilação, depuração, exemplos e limpeza.
# Trabalha em build/teste-makefile (os arquivos são sobrescritos a cada
# execução; "make clean" na raiz do projeto apaga a pasta build/).
set -u
dir=$(cd "$(dirname "$0")" && pwd)
raiz=$(cd "$dir/../../.." && pwd)
tmp="$raiz/build/teste-makefile"
mkdir -p "$tmp" && cd "$tmp" || exit 1
cp "$dir/Makefile" .
cat > A.cpp <<'FIM'
#include <bits/stdc++.h>
int main() { long long a, b; std::cin >> a >> b; std::cout << a + b << '\n'; }
FIM
printf '1 2\n' > A1.in;  printf '3\n' > A1.out
printf '10 5\n' > A2.in; printf '15\n' > A2.out
touch A.cpp
make -s A > /dev/null && [ -x A ] || { echo "make A falhou"; exit 1; }
make -s A.run > s1.txt || { echo "A.run falhou com saídas certas"; cat s1.txt; exit 1; }
grep -q "A2.in: ok" s1.txt || { echo "saída inesperada"; cat s1.txt; exit 1; }
make -s A.drun > s2.txt || { echo "A.drun falhou"; cat s2.txt; exit 1; }
[ -x A.dbg ] || { echo "A.dbg não foi criado"; exit 1; }
printf '16\n' > A2.out
if make -s A.run > s3.txt 2>&1; then echo "não acusou resposta errada"; exit 1; fi
grep -q "A2.in: RESPOSTA ERRADA" s3.txt || { echo "mensagem inesperada"; cat s3.txt; exit 1; }
# Acesso fora do vetor: a versão de depuração precisa acusar o erro
cat > B.cpp <<'FIM'
#include <bits/stdc++.h>
int main() { std::vector<int> v(3); int i; std::cin >> i; std::cout << v[i] << '\n'; }
FIM
printf '5\n' > B1.in
if make -s B.drun > s4.txt 2>&1; then echo "depuração não acusou erro"; exit 1; fi
# "clean" só é conferido em modo simulação (-n): nada é apagado aqui
make -n clean > s5.txt
grep -q "A B" s5.txt && grep -q "\*.dbg \*.res" s5.txt \
  || { echo "clean inesperado"; cat s5.txt; exit 1; }

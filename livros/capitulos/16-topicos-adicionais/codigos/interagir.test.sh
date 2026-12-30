#!/usr/bin/env bash
# Testa o interagir.sh com o adivinha.cpp e um interator em bash.
set -u
dir=$(cd "$(dirname "$0")" && pwd)
raiz=$(cd "$dir/../../.." && pwd)
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
g++ -std=c++17 -O2 -include "$raiz/scripts/prelude.hpp" \
    "$dir/adivinha.cpp" -o "$tmp/sol" || exit 1
cat > "$tmp/int.sh" <<'FIM'
#!/usr/bin/env bash
n=$1; x=$2; q=0
echo "$n"
while read -r op m; do
    if [ "$op" = "!" ]; then [ "$m" = "$x" ] && [ $q -le 7 ]; exit $?; fi
    q=$((q + 1))
    if [ "$x" -lt "$m" ]; then echo "<"; else echo ">="; fi
done
exit 1
FIM
chmod +x "$tmp/int.sh"
for x in 1 2 37 99 100; do
    bash "$dir/interagir.sh" "$tmp/sol" "$tmp/int.sh" 100 "$x" ||
        { echo "falhou com x = $x"; exit 1; }
done

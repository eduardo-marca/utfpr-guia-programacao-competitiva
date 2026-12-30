#!/usr/bin/env bash
# =====================================================================
#  rotulos_apostila.sh — rótulos da apostila para os outros livros
#
#  Junta os \newlabel da última compilação da apostila (o .aux principal
#  e os .aux de cada capítulo) num só arquivo, lido por pratica.tex e editoriais.tex com
#  xr (\externaldocument). Usa a compilação mais recente entre
#  "make" (build/) e "make limpo" (build/limpo/); as duas têm os mesmos
#  números de capítulo, seção e código.
#
#  Uso: scripts/rotulos_apostila.sh [pasta de saída]  (padrão: build/pratica)
#  O arquivo só é reescrito se mudar, para não forçar recompilações.
# =====================================================================
set -eu
cd "$(dirname "$0")/.."
saida=${1:-build/pratica}/apostila-rotulos.aux
mkdir -p "$(dirname "$saida")"

origem=""
for aux in build/apostila.aux build/limpo/apostila-limpo.aux; do
  [ -f "$aux" ] || continue
  if [ -z "$origem" ] || [ "$aux" -nt "$origem" ]; then origem=$aux; fi
done

novo=$(mktemp)
trap 'rm -f "$novo"' EXIT
if [ -z "$origem" ]; then
  echo "Aviso: a apostila ainda não foi compilada; as referências a ela" \
       "ficam como ??. Rode \"make\" ou \"make limpo\" antes." >&2
  : > "$novo"
else
  dir=$(dirname "$origem")
  { cat "$origem"
    find "$dir/capitulos" "$dir/apendices" -name '*.aux' 2>/dev/null | sort |
      xargs -r cat
  } | grep '^\\newlabel' > "$novo" || true
fi
if ! cmp -s "$novo" "$saida"; then cp "$novo" "$saida"; fi

#!/usr/bin/env bash
# Converte nomes curtos de capítulos na lista do \includeonly, para o
# "make capitulo CAP=...". Cada argumento pode ser:
#   um número (7 ou 07)        -> capitulos/07-*
#   uma letra de apêndice (A)  -> apendices/A-*
#   parte do nome da pasta     -> ex.: grafos, strings, prefacio
# Imprime os caminhos (sem .tex) separados por vírgula, na ordem de
# apostila.tex. Uso: bash scripts/capitulos.sh 14 15 grafos
cd "$(dirname "$0")/.."
mapfile -t partes < <(grep -o '^\\include{[^}]*}' apostila.tex | sed 's/^\\include{//; s/}$//')
sel=()
for p in "${partes[@]}"; do
  pasta=$(basename "$(dirname "$p")")             # ex.: 07-grafos, A-ambiente-...
  for c in "$@"; do
    if [[ "$c" =~ ^[0-9]+$ ]]; then
      [[ "$pasta" == "$(printf '%02d' "$((10#$c))")-"* ]] && { sel+=("$p"); break; }
    elif [[ "$c" =~ ^[A-Za-z]$ ]]; then
      [[ "$pasta" == "${c^^}-"* ]] && { sel+=("$p"); break; }
    elif [[ "${pasta,,}" == *"${c,,}"* ]]; then
      sel+=("$p"); break
    fi
  done
done
(IFS=,; echo "${sel[*]}")

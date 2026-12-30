#!/usr/bin/env bash
# =====================================================================
#  ortografia.sh — verificação ortográfica (aspell, pt_BR)
#
#  Confere o texto dos .tex e .md e os comentários dos .cpp. Uma palavra
#  passa se estiver no dicionário português, no inglês (nomes de
#  problemas e termos técnicos) ou em scripts/dicionario.txt (nomes
#  próprios, siglas e termos da área; uma palavra por linha).
#
#  Uso: scripts/ortografia.sh [arquivo ...]      (padrão: todos)
#  Sai com 1 se houver palavra desconhecida. Requer aspell com os
#  dicionários pt_BR e en, e python3.
# =====================================================================
set -u
export LC_ALL=C.UTF-8
cd "$(dirname "$0")/.."

DIC=scripts/dicionario.txt
for l in pt_BR en; do
  aspell dicts 2>/dev/null | grep -qx "$l" || {
    echo "Falta o aspell com o dicionário $l (Debian/Ubuntu: sudo apt install aspell aspell-pt-br aspell-en)."
    exit 2
  }
done

if [ $# -gt 0 ]; then arqs=("$@"); else
  mapfile -t arqs < <(git ls-files '*.md' \
    'capitulos/*.tex' 'apendices/*.tex' 'pratica/*.tex' 'editoriais/*.tex' \
    'caderno/conteudo.tex' 'caderno/resumos/*.tex' \
    'capitulos/*.cpp' 'apendices/*.cpp' 'pratica/*.cpp' 'editoriais/*.cpp' |
    grep -v '\.test\.cpp$')
fi

tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
# O hífen vira espaço: cada parte de uma palavra composta é conferida
python3 -I scripts/extrai_texto.py "${arqs[@]}" > "$tmp/texto" || exit 2
cut -d: -f3- "$tmp/texto" | tr -- '-' ' ' |
  aspell list -d pt_BR --encoding=utf-8 |
  aspell list -d en --encoding=utf-8 | sort -u |
  grep -vxFf <(grep -v '^#' "$DIC") > "$tmp/erros"

if [ ! -s "$tmp/erros" ]; then
  echo "Ortografia: nenhuma palavra desconhecida (${#arqs[@]} arquivos)."
  exit 0
fi
echo "Palavras desconhecidas (corrija ou acrescente a $DIC):"
while read -r p; do
  onde=$(awk -v p="$p" '{ t = $0; sub(/^[^:]*:[^:]*:/, "", t) }
    index(t, p)' "$tmp/texto" | cut -d: -f1,2 | head -3 | paste -sd' ')
  echo "  $p  ($onde)"
done < "$tmp/erros"
exit 1

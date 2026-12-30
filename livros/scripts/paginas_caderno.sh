#!/usr/bin/env bash
# Mostra o número de páginas de um caderno de consulta.
# Uso: bash scripts/paginas_caderno.sh [caderno | caderno-completo]
# O caderno compacto (padrão) tem o limite das fases internacionais da
# Maratona (um PDF impresso de 25 páginas; regras da Maratona SBC 2026) e
# gera um aviso se passar dele. O completo não tem limite.
cd "$(dirname "$0")/.."
NOME=${1:-caderno}
LIMITE=${LIMITE:-25}
paginas=$(grep -o 'newlabel{LastPage}{{[^}]*}{[0-9]*' "build/$NOME.aux" 2>/dev/null | grep -o '[0-9]*$')
[ -z "$paginas" ] && { echo "$NOME: número de páginas desconhecido (compile com make $NOME)."; exit 0; }
if [ "$NOME" != caderno ]; then
  echo "Caderno completo: $paginas página(s) (sem limite)."
  exit 0
fi
echo "Caderno: $paginas página(s) (limite das fases internacionais: $LIMITE)."
if [ "$paginas" -gt "$LIMITE" ]; then
  echo "AVISO: o caderno passou de $LIMITE páginas; não pode ser levado às fases internacionais."
  [ -n "${GITHUB_ACTIONS:-}" ] && echo "::warning title=Caderno::$paginas páginas (limite $LIMITE nas fases internacionais)"
fi
exit 0

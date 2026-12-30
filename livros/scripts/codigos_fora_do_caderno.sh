#!/usr/bin/env bash
# Confere as implementações da apostila contra caderno/conteudo.tex:
# - toda implementação deve estar no caderno COMPLETO (\codigocaderno ou
#   \codigocompleto); as que faltam são listadas;
# - mostra quantas estão só no completo (fora do caderno compacto).
# É só um aviso: não interrompe o "make codigos".
cd "$(dirname "$0")/.."
lista=$(grep -v '^\s*%' caderno/conteudo.tex)
faltando=(); so_completo=0; total=0
while IFS= read -r arq; do
  total=$((total + 1))
  linha=$(grep -F "{$arq}" <<< "$lista")
  if [ -z "$linha" ]; then faltando+=("$arq")
  elif ! grep -q 'codigocaderno' <<< "$linha"; then so_completo=$((so_completo + 1))
  fi
done < <(find capitulos apendices -path '*/codigos/*' \( -name '*.cpp' -o -name '*.sh' \) \
           ! -name '*.test.cpp' ! -name '*.test.sh' | sort)
if [ ${#faltando[@]} -eq 0 ]; then
  echo "Caderno completo: as $total implementações estão em caderno/conteudo.tex."
else
  echo "Caderno completo: ${#faltando[@]} implementação(ões) fora de caderno/conteudo.tex"
  echo "(acrescente com \\codigocaderno ou \\codigocompleto):"
  printf '  - %s\n' "${faltando[@]}"
  [ -n "${GITHUB_ACTIONS:-}" ] && echo "::warning title=Caderno::${#faltando[@]} implementação(ões) fora de caderno/conteudo.tex"
fi
echo "Caderno compacto: $((total - so_completo - ${#faltando[@]})) implementação(ões); $so_completo só no completo."
exit 0

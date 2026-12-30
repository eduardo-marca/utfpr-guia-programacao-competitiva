#!/usr/bin/env bash
# =====================================================================
#  testar_codigos.sh — verifica todos os códigos C++ da apostila
#
#  1. Todo arquivo  */codigos/*.cpp  (exceto *.test.cpp) precisa
#     compilar sozinho (checagem de sintaxe), com o prelúdio
#     scripts/prelude.hpp injetado (equivale ao template da apostila).
#  2. Todo arquivo  */codigos/*.test.cpp  é compilado e EXECUTADO;
#     deve terminar com código de saída 0 (use assert para testar).
#     Esses arquivos não aparecem no PDF: servem só para validar as
#     implementações (ex.: dijkstra.test.cpp faz #include "dijkstra.cpp").
#
#  2b. Se existir  X.in  ao lado de  X.cpp, o programa é compilado,
#     executado com X.in e a saída comparada com X.out (ignorando espaços).
#     Serve para programas completos (exemplos de entrada/saída).
#     Os Editoriais Comentados têm vários exemplos por problema, em
#     editoriais/<id>/testes/X-N.in; sem X-N.out, o problema aceita mais
#     de uma resposta e quem confere é testes/X.test.cpp.
#  3. Scripts  */codigos/*.sh  passam por checagem de sintaxe (bash -n);
#     scripts  */codigos/*.test.sh  são EXECUTADOS e devem sair com 0.
#
#  Para ser rápido:
#  - o prelúdio é PRÉ-COMPILADO uma vez (build/pch/prelude.hpp.gch), o
#    que evita reprocessar <bits/stdc++.h> em cada arquivo;
#  - os arquivos são verificados em PARALELO (JOBS=n; padrão: nº de CPUs);
#  - há CACHE: um arquivo que já passou só é verificado de novo se ele,
#    algum arquivo que ele inclui, o .in/.out, o prelúdio, as opções de
#    compilação, a versão do g++ ou este script mudarem (compara o
#    conteúdo, não a data). Para ignorar o cache: SEM_CACHE=1.
#
#  Uso: scripts/testar_codigos.sh [pasta ...]
#       (padrão: capitulos apendices pratica editoriais)
#       SEM_CACHE=1 JOBS=4 scripts/testar_codigos.sh
# =====================================================================
set -u
cd "$(dirname "$0")/.."

CXX=${CXX:-g++}
PADRAO=${PADRAO:-c++17}
# -iquote .: uma solução do livro de exercícios pode incluir um código da
# apostila pelo caminho desde a raiz (#include "capitulos/.../dsu.cpp")
FLAGS="-std=$PADRAO -Wall -Wextra -Wno-unused-const-variable -O2 -iquote ."
SAIDA=build/testes
CACHE=$SAIDA/cache
RES=$SAIDA/resultados

# hash do conteúdo de uma lista de arquivos (mais a chave global)
hash_de() {
  { echo "$CHAVE_GLOBAL"
    for f in "$@"; do echo "== $f"; cat "$f" 2>/dev/null || echo "(ausente)"; done
  } | sha1sum | cut -d' ' -f1
}

# =====================================================================
#  Modo trabalhador: verifica UM arquivo e grava o resultado em
#  $RES/<id>. Linhas "R <ok|falha> <tipo> <arquivo>", seguidas das
#  linhas de log ("L ...") de cada falha. Chamado em paralelo pelo
#  modo principal, com PRELUDIO e CHAVE_GLOBAL no ambiente.
# =====================================================================
if [ "${1:-}" = --um ]; then
  arq=$2
  id=$(echo "$arq" | tr '/' '_')
  out=$RES/$id; deps=$CACHE/$id.deps; carimbo=$CACHE/$id.hash
  : > "$out"
  falhou=0
  relatar() {  # relatar <ok|falha> <tipo> [log]
    echo "R $1 $2 $arq" >> "$out"
    if [ "$1" = falha ]; then
      falhou=1
      printf '%s\n' "${3:-}" | head -20 | sed 's/^/L /' >> "$out"
    fi
  }
  # cache: os mesmos arquivos, com o mesmo conteúdo, já passaram
  if [ -z "${SEM_CACHE:-}" ] && [ -s "$deps" ] && [ -s "$carimbo" ] &&
     [ -s "$CACHE/$id.res" ]; then
    mapfile -t lista < "$deps"
    if [ "$(hash_de "${lista[@]}")" = "$(cat "$carimbo")" ]; then
      sed 's/^R ok /R cache /' "$CACHE/$id.res" > "$out"
      exit 0
    fi
  fi
  dfile=$CACHE/$id.d
  lista=()
  case "$arq" in
    *.test.cpp)
      bin=$SAIDA/bin/$id
      if ! log=$($CXX $FLAGS -include "$PRELUDIO" -MMD -MF "$dfile" \
                 "$arq" -o "$bin" 2>&1); then
        relatar falha teste "$log"
      elif ! log=$(timeout 300 "$bin" 2>&1 >/dev/null); then
        relatar falha teste "${log:-erro de execução ou tempo esgotado}"
      else
        relatar ok teste
      fi ;;
    *.cpp)
      if log=$($CXX $FLAGS -include "$PRELUDIO" -fsyntax-only \
               -MMD -MF "$dfile" "$arq" 2>&1); then
        relatar ok compila
      else
        relatar falha compila "$log"
      fi
      entradas=()
      for ent in "${arq%.cpp}.in" \
                 "${arq%/codigos/*}/testes/$(basename "$arq" .cpp)"-*.in; do
        [ -e "$ent" ] && entradas+=("$ent")
      done
      if [ ${#entradas[@]} -gt 0 ] && [ $falhou -eq 0 ]; then
        bin=$SAIDA/bin/$id
        if ! log=$($CXX $FLAGS -include "$PRELUDIO" "$arq" -o "$bin" 2>&1); then
          relatar falha executa "$log"
          entradas=()
        fi
        for ent in "${entradas[@]}"; do
          esperado=${ent%.in}.out
          modo=-b; [[ $ent == */testes/* ]] && modo=-bB  # linhas vazias
          lista+=("$ent")
          # X.in sempre tem X.out; os exemplos em testes/ podem não ter
          [[ $ent == */testes/* && ! -e $esperado ]] || lista+=("$esperado")
          if ! saida=$(timeout 10 "$bin" < "$ent" 2>/dev/null); then
            relatar falha executa "$ent: erro de execução ou tempo esgotado"
          elif [[ $ent == */testes/* && ! -e $esperado ]]; then
            continue
          elif ! log=$(diff $modo <(printf '%s\n' "$saida") "$esperado" 2>&1); then
            relatar falha executa "$ent: $log"
          fi
        done
        [ $falhou -eq 0 ] && relatar ok executa
      fi ;;
    *.test.sh)
      # o teste pode usar qualquer arquivo da pasta
      mapfile -t lista < <(find "$(dirname "$arq")" -maxdepth 1 -type f | sort)
      if log=$(timeout 300 bash "$arq" 2>&1); then
        relatar ok teste
      else
        relatar falha teste "$log"
      fi ;;
    *.sh)
      lista+=("$arq")
      if log=$(bash -n "$arq" 2>&1); then
        relatar ok sintaxe
      else
        relatar falha sintaxe "$log"
      fi ;;
  esac
  # dependências de C++: as que o g++ listou (-MMD: sem as do sistema)
  if [ -s "$dfile" ]; then
    mapfile -t -O "${#lista[@]}" lista < <(sed 's/^[^:]*://; s/\\$//' "$dfile" |
                                          tr -s ' \t' '\n' | sed '/^$/d')
  fi
  if [ $falhou -eq 0 ] && [ ${#lista[@]} -gt 0 ]; then
    printf '%s\n' "${lista[@]}" | sort -u > "$deps"
    mapfile -t lista < "$deps"
    hash_de "${lista[@]}" > "$carimbo"
    cp "$out" "$CACHE/$id.res"
  else
    rm -f "$carimbo" "$CACHE/$id.res"
  fi
  exit 0
fi

# =====================================================================
#  Modo principal
# =====================================================================
inicio=$(date +%s)
pastas=("$@")
[ ${#pastas[@]} -eq 0 ] && pastas=(capitulos apendices pratica editoriais)
JOBS=${JOBS:-$(nproc 2>/dev/null || echo 2)}
mkdir -p "$CACHE" "$RES" "$SAIDA/bin" build/pch
find "$RES" -type f -delete

# Chave global: muda se o compilador, as opções, o prelúdio ou este
# script mudarem (e aí todo o cache é descartado).
CHAVE_GLOBAL=$({ $CXX --version | head -1; echo "$FLAGS"
                 cat scripts/prelude.hpp "$0"; } | sha1sum | cut -d' ' -f1)
export CHAVE_GLOBAL

# Prelúdio pré-compilado. Se falhar, usa o prelúdio normal (mais lento).
PRELUDIO=build/pch/prelude.hpp
if [ "$(cat build/pch/chave 2>/dev/null)" != "$CHAVE_GLOBAL" ]; then
  cp scripts/prelude.hpp "$PRELUDIO"
  if $CXX $FLAGS -x c++-header "$PRELUDIO" -o "$PRELUDIO.gch" 2>/dev/null; then
    echo "$CHAVE_GLOBAL" > build/pch/chave
  else
    rm -f "$PRELUDIO.gch" build/pch/chave
    PRELUDIO=scripts/prelude.hpp
  fi
fi
export PRELUDIO SEM_CACHE=${SEM_CACHE:-}

find "${pastas[@]}" \( -path '*/codigos/*' -o -path '*/testes/*' \) \
     \( -name '*.cpp' -o -name '*.sh' \) -print0 |
  sort -z | xargs -0 -n1 -P "$JOBS" bash "$0" --um

ok=0; cache=0; falhas=0
while IFS= read -r -d '' r; do
  while IFS= read -r linha; do
    case "$linha" in
      "R ok "*)    set -- $linha; printf '  [ok]    %-10s %s\n' "$3" "$4"; ok=$((ok+1)) ;;
      "R cache "*) cache=$((cache+1)) ;;
      "R falha "*) set -- $linha; printf '  [FALHA] %-10s %s\n' "$3" "$4"; falhas=$((falhas+1)) ;;
      "L "*)       printf '          %s\n' "${linha#L }" ;;
    esac
  done < "$r"
done < <(find "$RES" -type f -print0 | sort -z)

echo
echo "Resultado: $((ok+cache)) ok ($cache sem mudanças, do cache), $falhas falha(s)." \
     "Tempo: $(( $(date +%s) - inicio ))s."
[ "$falhas" -eq 0 ]

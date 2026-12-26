#!/usr/bin/env bash
# Testa localmente um problema interativo: a saída da solução vai para a
# entrada do interator, e a saída do interator para a da solução, por um
# pipe nomeado (FIFO). O código de saída é o do interator (0 = aceito).
# Uso: bash interagir.sh ./solucao ./interator [argumentos do interator]
sol=$1; int=$2; shift 2
fifo=$(mktemp -u); mkfifo "$fifo"
"$sol" < "$fifo" | "$int" "$@" > "$fifo"
status=${PIPESTATUS[1]}
rm -f "$fifo"
exit "$status"

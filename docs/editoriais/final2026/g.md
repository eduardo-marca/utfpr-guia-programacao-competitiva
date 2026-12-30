---
title: "Gratitude Loop"
description: "Editorial em português de Gratitude Loop, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Gratitude Loop

<!-- editorial:final2026/g -->

## Enunciado resumido

Quando alguém aperta o botão, manda uma mensagem para quem lhe escreveu por último ou, se nunca recebeu nada, para a pessoa seguinte (depois da $N$ vem a $1$). Dada a ordem dos apertos, diga quantas mensagens cada pessoa recebe. **Limites:** $N, M \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que você precisa lembrar de cada pessoa para saber a quem ela vai escrever?

??? dica "Dica 2"

    Que valor inicial faz com que quem nunca recebeu nada não seja um caso especial?

## Solução

Guarde um só valor por pessoa: o destinatário do próximo aperto. Ele começa como o vizinho seguinte e muda para $s$ quando a pessoa recebe uma mensagem de $s$. Assim o caso de quem nunca recebeu nada não precisa de um `if`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Gratitude Loop"
--8<-- "editoriais/final2026/g.cpp"
```

**No guia:** [Seção 2.3](../../02-cpp-e-stl/sequenciais.md).

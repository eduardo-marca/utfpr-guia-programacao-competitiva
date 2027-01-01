---
title: "Switches"
description: "Editorial em português de Switches, do AtCoder Beginner Contest 128, problema C."
problema: https://atcoder.jp/contests/abc128/tasks/abc128_c
---

# Switches

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ interruptores e $M$ lâmpadas. Cada lâmpada está ligada a alguns interruptores e acende quando a quantidade deles que está acionada tem resto $p_i$ na divisão por 2. De quantas formas os interruptores podem ficar para que todas as lâmpadas acendam?

**Limites:** $1 \le N, M \le 10$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada interruptor tem dois estados. Quantas combinações há com $N = 10$?

??? dica "Dica 2"

    Como representar uma combinação com um único número inteiro?

??? dica "Dica 3"

    Que operação de bits deixa só os interruptores de uma lâmpada?

## Solução

**O limite é a pista.** Com 10 interruptores, são $2^{10} = 1024$ combinações. Dá para testar todas.

**Uma combinação é um número.** Use um inteiro de 0 a $2^N - 1$, em que o bit $j$ diz se o interruptor $j$ está acionado. Um único `for` passa por todas.

**As lâmpadas também.** Guarde, para cada lâmpada, um número com os bits dos interruptores ligados a ela. Então:

- `estado & ligados[i]` mantém só os bits que interessam à lâmpada $i$;
- `__builtin_popcount` conta quantos deles estão em 1;
- o resto por 2 precisa ser $p_i$.

Se todas as lâmpadas passam no teste, a combinação conta.

!!! exemplo "Exemplo: o primeiro caso oficial"

    A lâmpada 1 usa os interruptores 1 e 2 e quer quantidade par. A lâmpada 2 usa só o interruptor 2 e quer quantidade ímpar.

    | Interruptor 1 | Interruptor 2 | Lâmpada 1 | Lâmpada 2 |
    |---|---|---|---|
    | não | não | 0, par: acende | 0: apagada |
    | sim | não | 1: apagada | 0: apagada |
    | não | sim | 1: apagada | 1, ímpar: acende |
    | sim | sim | 2, par: acende | 1, ímpar: acende |

    Só a última linha acende as duas. A resposta é 1.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^N \cdot M}$

**Memória:** $\bigO{M}$

</div>

Com $N$ muito maior, o problema vira um sistema de equações em que só importa se cada soma é par. Ele se resolve com eliminação de Gauss.

## Código

```cpp title="Switches"
--8<-- "editoriais/problemas/abc128-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `1 << s` sem descontar 1, já que os interruptores são numerados a partir de 1.

    -   Escrever `a & b % 2` sem parênteses. O `%` é calculado antes do `&`.

    -   Contar a combinação a cada lâmpada acesa, e não só quando todas acendem.

**No guia:** [Seção 3.8](../../03-tecnicas-fundamentais/bits.md) (manipulação de bits) e [Seção 4.1](../../04-paradigmas/busca-completa.md#gerando-subconjuntos) (gerando subconjuntos).

**Testes:** os 3 casos oficiais e 300 casos aleatórios contra uma versão sem bits. Sem envio ao juiz.

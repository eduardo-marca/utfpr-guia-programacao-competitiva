---
title: "Water Heater"
description: "Editorial em português de Water Heater, do AtCoder Beginner Contest 183, problema D."
problema: https://atcoder.jp/contests/abc183/tasks/abc183_d
---

# Water Heater

<!-- editorial:problema -->

## Enunciado resumido

Um aquecedor fornece até $W$ litros de água quente por minuto, sem guardar o que sobra. Cada uma de $N$ pessoas usa $P_i$ litros por minuto do instante $S_i$ até o instante $T_i$, sem incluir $T_i$. Diga se o aquecedor atende a todos (`Yes` ou `No`).

**Limites:** $1 \le N \le 2 \cdot 10^5$, $0 \le S_i < T_i \le 2 \cdot 10^5$ e $1 \le W, P_i \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que é preciso conferir em cada instante?

??? dica "Dica 2"

    Somar $P_i$ em todos os instantes de cada pessoa dá quantos passos?

??? dica "Dica 3"

    O uso total só muda quando alguém começa ou para. Como anotar só essas mudanças?

## Solução

**O que conferir.** Em cada minuto, o uso total das pessoas ativas precisa ser no máximo $W$. Como a água não pode ser guardada, uma folga em outro minuto não ajuda.

**Por que somar minuto a minuto falha.** Com $2 \cdot 10^5$ pessoas usando por até $2 \cdot 10^5$ minutos, são $4 \cdot 10^{10}$ somas.

**Anotar só as mudanças.** O uso sobe $P_i$ em $S_i$ e desce $P_i$ em $T_i$. Guarde essas mudanças em um **vetor de diferenças**:

- `muda[S] += P`;
- `muda[T] -= P`.

Cada pessoa custa dois passos. Depois, percorra o tempo somando as mudanças. A soma acumulada até $t$ é o uso no minuto que começa em $t$, porque cada pessoa ativa contribuiu com $+P$ e quem já parou contribuiu com $+P - P = 0$.

O intervalo não inclui $T_i$, e por isso a descida fica exatamente em $T_i$. Se incluísse, ela ficaria em $T_i + 1$.

<figure class="figura" markdown="span">
![Uso de água por minuto no primeiro caso oficial: 5 no minuto 1, 10 no minuto 2, 11 no minuto 3 e 6 do minuto 4 ao 9. O limite é 10.](../../assets/figuras/editoriais/problemas/abc183-d.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: o primeiro caso oficial, com $W = 10$"

    | $t$ | Mudanças | `muda[t]` | Uso |
    |---:|---|---:|---:|
    | 1 | pessoa 1 começa | +5 | 5 |
    | 2 | pessoas 2 e 4 começam | +4 + 1 | 10 |
    | 3 | pessoa 1 para, pessoa 3 começa | −5 + 6 | **11** |
    | 4 | pessoas 2 e 4 param | −4 − 1 | 6 |
    | 10 | pessoa 3 para | −6 | 0 |

    No minuto 3, o uso passa de 10. A resposta é `No`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{M}$

</div>

$M = 2 \cdot 10^5$ é o maior instante. Se os instantes fossem até $10^9$, bastaria ordenar as mudanças por tempo e percorrer só os instantes em que algo muda.

## Código

```cpp title="Water Heater"
--8<-- "editoriais/problemas/abc183-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Guardar as somas em `int`. O uso pode chegar a $2 \cdot 10^{14}$.

    -   Criar o vetor com $2 \cdot 10^5$ posições. O índice $2 \cdot 10^5$ também é usado.

    -   Subtrair em $T_i + 1$. Uma pessoa que para em $t$ e outra que começa em $t$ seriam somadas juntas.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) (somas de prefixo e vetor de diferenças).

**Testes:** os 3 casos oficiais, 300 casos aleatórios contra a soma minuto a minuto (131 com resposta `Yes`) e três casos especiais, dois deles com $N = 2 \cdot 10^5$ (0,05 s). Sem envio ao juiz.

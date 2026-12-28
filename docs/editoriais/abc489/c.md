---
title: "Meeting Room Reservation"
description: "Editorial em português de Meeting Room Reservation, do AtCoder Beginner Contest 489."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Meeting Room Reservation

<!-- editorial:abc489/c -->

## Enunciado resumido

Há $N$ salas de reunião, cada uma com uma única reserva, do instante $L_i$ ao instante $R_i$. Responda a $Q$ perguntas: quantas salas ficam livres durante todo o período de $S_j$ a $E_j$? Os períodos incluem o início e não incluem o fim. As perguntas não criam reservas.

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$; $0 \le L_i < R_i \le 10^9$; $0 \le S_j < E_j \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Olhe para uma sala livre durante o pedido. Onde a reserva dela pode estar em relação ao pedido?

??? dica "Dica 2"

    São só dois casos. Uma mesma sala pode estar nos dois?

??? dica "Dica 3"

    Para contar quantos valores são menores ou iguais a $S$, é preciso saber de qual sala veio cada um?

## Solução

**Dois casos.** Uma reserva não atrapalha o pedido $[S, E)$ quando está toda antes ou toda depois dele:

$$
R_i \le S \quad\text{ou}\quad L_i \ge E.
$$

As igualdades valem porque o fim não faz parte do período: uma reserva que termina em $3$ e um pedido que começa em $3$ não se cruzam.

**Os casos não se sobrepõem.** Se os dois valessem para a mesma sala, teríamos $R_i \le S < E \le L_i$, o que contradiz $L_i < R_i$. Então basta somar as duas contagens, sem descontar nada:

$$
\text{livres} = \unicode{35}\{i : R_i \le S\} + \unicode{35}\{i : L_i \ge E\}.
$$

**Contar rápido.** Cada parcela olha para um só dos vetores. Por isso podemos ordenar $L$ e $R$ *separadamente*, mesmo perdendo a ligação entre eles, e fazer uma busca binária em cada um.

**Por que a ideia ingênua falha.** Testar todas as salas em cada pergunta custa $N \cdot Q = 4 \cdot 10^{10}$ comparações. Contar direto as salas *ocupadas* também leva a um beco: a condição $L_i < E$ **e** $R_i > S$ usa os dois vetores ao mesmo tempo. O complemento transforma o “e” em “ou”, e o “ou” de casos disjuntos é uma soma.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As reservas são $[1, 3)$, $[2, 6)$ e $[5, 8)$. Depois de ordenar, $L = (1, 2, 5)$ e $R = (3, 6, 8)$.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc489/c-1.svg){ .diagrama }
    </figure>

    | Pedido | $R_i \le S$ | $L_i \ge E$ | Livres |
    |---|---|---|---|
    | $[3, 5)$ | 1 | 1 | 2 |
    | $[2, 4)$ | 0 | 1 | 1 |
    | $[1, 8)$ | 0 | 0 | 0 |
    | $[8, 9)$ | 3 | 0 | 3 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Meeting Room Reservation"
--8<-- "editoriais/abc489/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Trocar `upper_bound` por `lower_bound`. Para contar $R_i \le S$, queremos a primeira posição com valor *maior* que $S$. Para contar $L_i \ge E$, a primeira com valor *maior ou igual* a $E$.

    -   Testar só se o início e o fim do pedido caem dentro da reserva. No pedido $[1, 8)$, a reserva $[2, 6)$ fica inteira lá dentro.

**No guia:** Seções [3.2](../../03-tecnicas-fundamentais/ordenacao.md) e [3.6](../../03-tecnicas-fundamentais/busca-binaria.md).

**Testes:** os 2 exemplos oficiais, 3000 casos aleatórios com $N \le 8$ contra a verificação instante por instante e um caso com $N = Q = 2 \cdot 10^5$. Sem envio ao juiz.

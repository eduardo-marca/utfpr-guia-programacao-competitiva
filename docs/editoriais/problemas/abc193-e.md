---
title: "Oversleeping"
description: "Editorial em português de Oversleeping, do AtCoder Beginner Contest 193, problema E."
problema: https://atcoder.jp/contests/abc193/tasks/abc193_e
---

# Oversleeping

<!-- editorial:problema -->

## Enunciado resumido

Um trem sai da cidade A no instante 0, leva $X$ segundos até B, fica parado $Y$, leva $X$ para voltar a A, fica parado $Y$ e repete. Um passageiro dorme $P$ segundos, fica acordado $Q$ e repete. Qual é o primeiro instante em que o trem está parado em B e ele está acordado? Se não existe, imprima `infinity`. São $T$ casos.

**Limites:** $1 \le T \le 10$, $1 \le X, P \le 10^9$ e $1 \le Y, Q \le 500$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    De quanto em quanto tempo cada um dos dois repete?

??? dica "Dica 2"

    $Y$ e $Q$ são pequenos. Quantos pares (segundo da parada, segundo acordado) existem?

??? dica "Dica 3"

    Fixado um par, você procura um número que deixa dois restos dados em duas divisões. Que teorema trata disso?

## Solução

**Dois ciclos.** O trem repete a cada $M_1 = 2(X + Y)$ segundos e está em B nos restos $X, X + 1, \dots, X + Y - 1$. O passageiro repete a cada $M_2 = P + Q$ e está acordado nos restos $P, \dots, P + Q - 1$.

<figure class="figura" markdown="span">
![Linha do tempo com X = 5, Y = 2, P = 7 e Q = 6. O trem para em B em [5, 7) e [19, 21); o passageiro está acordado em [7, 13) e [20, 26). O primeiro instante comum é 20.](../../assets/figuras/editoriais/problemas/abc193-e.svg){ .diagrama }
</figure>

**O limite é a pista.** $Y$ e $Q$ são no máximo 500. Há até $250000$ pares $(a, b)$, com $a$ um resto do trem e $b$ um do passageiro. Para cada par, queremos o menor $t$ com

$$t \equiv a \pmod{M_1} \qquad t \equiv b \pmod{M_2}$$

A resposta é o menor $t$ entre todos os pares.

**Resolver um par.** Pela primeira condição, $t = a + M_1 k$. Colocando na segunda:

$$M_1 k \equiv b - a \pmod{M_2}$$

Seja $g = \text{mdc}(M_1, M_2)$. Se $g$ não divide $b - a$, não há solução. Senão, divida tudo por $g$ e multiplique pelo inverso de $M_1 / g$ módulo $M_2 / g$. O menor $k \ge 0$ dá o menor $t$. É o **teorema chinês do resto** para módulos quaisquer.

Os módulos são os mesmos para todos os pares. Calcule $g$ e o inverso uma vez por caso, e cada par custa poucas contas.

!!! exemplo "Exemplo: $X = 5$, $Y = 2$, $P = 7$ e $Q = 6$"

    $M_1 = 14$ e $M_2 = 13$. Os restos do trem são 5 e 6. Os do passageiro vão de 7 a 12.

    Para $a = 6$ e $b = 7$: $14k \equiv 1 \pmod{13}$, ou seja, $k = 1$ e $t = 20$.

    Para $a = 5$ e $b = 7$: $14k \equiv 2$, $k = 2$ e $t = 33$.

    O menor de todos os pares é 20.

<div class="complexidade" markdown>

**Tempo:** $\bigO{T (Y Q + \log M)}$

**Memória:** $\bigO{\log M}$

</div>

$M$ é o maior dos dois ciclos. A maior resposta é menor que $M_1 M_2 / g$, cerca de $2 \cdot 10^{18}$, e cabe em `long long`.

## Código

```cpp title="Oversleeping"
--8<-- "editoriais/problemas/abc193-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Simular ciclo por ciclo. O primeiro encontro pode levar $10^9$ voltas.

    -   Aplicar o teorema chinês na versão que exige módulos sem fatores em comum.

    -   Deixar $k$ negativo quando $b < a$. Some o módulo.

    -   Incluir os instantes $X + Y$ ou $P + Q$. Os intervalos não contêm o fim.

**No guia:** [Seção 10.7](../../10-teoria-dos-numeros/crt.md) (teorema chinês do resto).

**Testes:** o caso oficial, 1500 casos pequenos contra a simulação segundo a segundo e dois casos com todos os limites altos (0,02 s). Sem envio ao juiz.

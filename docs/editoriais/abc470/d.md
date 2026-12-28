---
title: "Inverse and Swap"
description: "Editorial em português de Inverse and Swap, do AtCoder Beginner Contest 470."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Inverse and Swap

<!-- editorial:abc470/d -->

## Enunciado resumido

É dada uma permutação $P$ de $1, \ldots, N$. Processe $Q$ operações, na ordem:

-   `1 x y`: troque os valores de $P_x$ e $P_y$;

-   `2`: substitua $P$ pela sua inversa, isto é, pela permutação $P'$ em que $P_{P'_i} = i$ para todo $i$.

Imprima $P$ depois de todas as operações.

**Limites:** $2 \le N \le 5 \cdot 10^5$; $1 \le Q \le 5 \cdot 10^5$; $1 \le x < y \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que acontece se a operação 2 for feita duas vezes seguidas?

??? dica "Dica 2"

    Suponha que você já tem $P$ e a inversa prontas. O que a operação 2 precisa fazer?

??? dica "Dica 3"

    Quando $P_x$ e $P_y$ são trocados, quantas posições da inversa mudam?

## Solução

**O que é a inversa.** Se $P_i = v$, a inversa responde à pergunta contrária: em que posição está o valor $v$? Ou seja, $\mathit{inv}_v = i$. A inversa da inversa é a própria $P$.

**Manter as duas.** Guardamos $P$ e $\mathit{inv}$ ao mesmo tempo e fazemos cada operação valer para as duas:

-   *Operação 2.* A nova $P$ é $\mathit{inv}$, e a nova inversa é a antiga $P$. Basta trocar os dois vetores de papel. Em C++, o `swap` de dois `vector` troca só os ponteiros internos e custa $\bigO{1}$.

-   *Operação 1.* Só os valores nas posições $x$ e $y$ mudam de lugar. Depois da troca, corrigimos a inversa nesses dois valores: $\mathit{inv}_{P_x} = x$ e $\mathit{inv}_{P_y} = y$.

Depois de cada operação, $\mathit{inv}$ continua sendo a inversa de $P$. Como isso vale no início, vale sempre, e no fim basta imprimir $P$.

**Por que a ideia ingênua falha.** Reconstruir a inversa a cada operação 2 custa $N$ passos, e o total chega a $N \cdot Q = 2{,}5 \cdot 10^{11}$. Também não adianta só contar as operações 2 e olhar a paridade no fim, porque as trocas feitas entre elas agem ora em $P$, ora na inversa.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | Operação | $P$ | $\mathit{inv}$ |
    |---|---|---|
    | início | $2, 1, 3, 5, 4$ | $2, 1, 3, 5, 4$ |
    | `1 2 4` | $2, 5, 3, 1, 4$ | $4, 1, 3, 5, 2$ |
    | `2` | $4, 1, 3, 5, 2$ | $2, 5, 3, 1, 4$ |
    | `1 2 3` | $4, 3, 1, 5, 2$ | $3, 5, 2, 1, 4$ |
    | `1 3 4` | $4, 3, 5, 1, 2$ | $4, 5, 2, 1, 3$ |
    | `2` | $4, 5, 2, 1, 3$ | $4, 3, 5, 1, 2$ |

    Na primeira operação, os valores $1$ e $5$ trocam de posição, e na inversa só mudam as posições $1$ e $5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Inverse and Swap"
--8<-- "editoriais/abc470/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Corrigir a inversa nas posições $x$ e $y$. O que muda nela são as posições $P_x$ e $P_y$, porque a inversa é indexada pelo valor.

    -   Copiar os vetores na operação 2, com uma variável auxiliar. Cada cópia custa $\bigO{N}$, e o ganho se perde.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/sequenciais.md), sobre `vector`. Permutações vistas como grafos aparecem na [Seção 7.11](../../07-grafos/funcionais.md).

**Testes:** os 3 exemplos oficiais, 10000 casos aleatórios com $N \le 8$ contra a simulação que reconstrói a inversa e um caso com $N = 5 \cdot 10^5$. Sem envio ao juiz.

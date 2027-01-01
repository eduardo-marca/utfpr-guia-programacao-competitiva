---
title: "Standings"
description: "Editorial em português de Standings, do AtCoder Beginner Contest 308, problema C."
problema: https://atcoder.jp/contests/abc308/tasks/abc308_c
---

# Standings

<!-- editorial:problema -->

## Enunciado resumido

Cada uma de $N$ pessoas jogou uma moeda e teve $A_i$ caras e $B_i$ coroas. A taxa de sucesso é $\frac{A_i}{A_i + B_i}$. Imprima os números das pessoas em ordem decrescente de taxa. Em caso de empate, o menor número vem primeiro.

**Limites:** $2 \le N \le 2 \cdot 10^5$, $0 \le A_i, B_i \le 10^9$ e $A_i + B_i \ge 1$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que ordenar: as taxas ou os números das pessoas?

??? dica "Dica 2"

    Duas taxas diferentes podem virar o mesmo `double`?

??? dica "Dica 3"

    Como comparar duas frações usando só multiplicações?

## Solução

**Ordenar os números das pessoas.** A saída pede os índices. Crie a lista $0, 1, \dots, N - 1$ e ordene com uma função que compara as taxas das pessoas $i$ e $j$.

**Por que `double` falha.** Ele guarda cerca de 16 algarismos, e duas taxas podem diferir só depois disso. Com $(999999998, 999999999)$ e $(999999999, 1000000000)$, a segunda taxa é maior por cerca de $2{,}5 \cdot 10^{-19}$. Em `double`, as duas ficam iguais, e o desempate daria a ordem errada.

**Comparar sem dividir.** Os denominadores são positivos, então podemos multiplicar em cruz:

$$\frac{A_i}{A_i + B_i} > \frac{A_j}{A_j + B_j} \iff A_i (A_j + B_j) > A_j (A_i + B_i)$$

O termo $A_i A_j$ aparece dos dois lados e some:

$$A_i B_j > A_j B_i$$

Os produtos vão até $10^{18}$ e cabem em `long long`. A comparação é exata.

**Empate.** Se os produtos são iguais, as taxas são iguais, e vem primeiro o menor índice.

!!! exemplo "Exemplo: o primeiro caso oficial"

    As pessoas são $(1, 3)$, $(3, 1)$ e $(2, 2)$.

    | Par | $A_i B_j$ | $A_j B_i$ | Quem vem antes |
    |---|---:|---:|---|
    | 1 e 2 | $1 \cdot 1 = 1$ | $3 \cdot 3 = 9$ | 2 |
    | 2 e 3 | $3 \cdot 2 = 6$ | $2 \cdot 1 = 2$ | 2 |
    | 1 e 3 | $1 \cdot 2 = 2$ | $2 \cdot 3 = 6$ | 3 |

    A ordem é 2, 3, 1.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Standings"
--8<-- "editoriais/problemas/abc308-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Guardar $A$ e $B$ em `int`. A multiplicação estoura antes de virar `long long`.

    -   Esquecer o desempate pelo número. O `sort` não mantém a ordem original dos iguais.

    -   Devolver `x >= y` na comparação. Para iguais, ela precisa dar falso nos dois sentidos.

**No guia:** [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) (ordenação e aplicações) e [Seção 2.2](../../02-cpp-e-stl/tipos.md) (tipos numéricos, *overflow* e precisão).

**Testes:** os 3 casos oficiais, 300 casos aleatórios contra a comparação com frações exatas, metade deles com valores perto de $10^9$, e dois casos com $N = 2 \cdot 10^5$ (0,07 s). Sem envio ao juiz.

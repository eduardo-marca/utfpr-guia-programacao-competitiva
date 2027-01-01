---
title: "Multiple Clocks"
description: "Editorial em português de Multiple Clocks, do AtCoder Beginner Contest 70, problema C."
problema: https://atcoder.jp/contests/abc070/tasks/abc070_c
---

# Multiple Clocks

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ relógios de um ponteiro, todos apontando para cima. O ponteiro do relógio $i$ dá uma volta em $T_i$ segundos. Depois de quantos segundos todos apontam para cima de novo, pela primeira vez?

**Limites:** $1 \le N \le 100$ e $1 \le T_i \le 10^{18}$. A resposta é no máximo $10^{18}$. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Em quais instantes o relógio $i$ aponta para cima?

??? dica "Dica 2"

    O instante procurado é múltiplo de todos os $T_i$. Como calcular o menor deles?

??? dica "Dica 3"

    A resposta cabe em `long long`. E as contas do caminho?

## Solução

**Traduzir.** O relógio $i$ aponta para cima nos múltiplos de $T_i$. O primeiro instante comum a todos é o **mínimo múltiplo comum** dos $T_i$.

**Dois números.** O MMC sai do MDC:

$$\text{mmc}(a, b) = \frac{a \cdot b}{\text{mdc}(a, b)}$$

O `gcd` do C++17, da biblioteca `<numeric>`, calcula o MDC em poucos passos, mesmo com números de $10^{18}$.

**Vários números.** O MMC de três números é o MMC do terceiro com o MMC dos dois primeiros. Comece com 1 e acrescente um relógio por vez.

**O cuidado com a ordem.** O produto $a \cdot b$ pode chegar a $10^{36}$ e estourar. Divida antes: $a / \text{mdc}(a, b)$ é exato, e multiplicar por $b$ dá o próprio MMC. Todo MMC intermediário divide a resposta final, então nenhum passa de $10^{18}$.

!!! exemplo "Exemplo: 2, 5, 10, $10^{18}$ e $10^{18}$"

    | Relógio | MMC antes | MDC | MMC depois |
    |---:|---:|---:|---:|
    | 2 | 1 | 1 | 2 |
    | 5 | 2 | 1 | 10 |
    | 10 | 10 | 10 | 10 |
    | $10^{18}$ | 10 | 10 | $10^{18}$ |
    | $10^{18}$ | $10^{18}$ | $10^{18}$ | $10^{18}$ |

    Na última linha, multiplicar antes daria $10^{36}$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log T}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Multiple Clocks"
--8<-- "editoriais/problemas/abc070-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Escrever `a * b / gcd(a, b)`. A multiplicação estoura, mesmo com a resposta pequena.

    -   Usar `int`.

    -   Multiplicar todos os $T_i$. Isso só dá o MMC quando eles não têm fatores em comum.

**No guia:** [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md) (divisibilidade, MDC e MMC).

**Testes:** os 2 casos oficiais e 300 listas aleatórias com MMC de até $10^{18}$. Sem envio ao juiz.

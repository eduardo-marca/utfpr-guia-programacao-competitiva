---
title: "LCM Sequence"
description: "Editorial em português de LCM Sequence, do AtCoder Beginner Contest 412, problema E."
problema: https://atcoder.jp/contests/abc412/tasks/abc412_e
---

# LCM Sequence

<!-- editorial:problema -->

## Enunciado resumido

Seja $A_n$ o mínimo múltiplo comum de $1, 2, \dots, n$. Dados $L$ e $R$, quantos valores diferentes há entre $A_L, A_{L+1}, \dots, A_R$?

**Limites:** $1 \le L \le R \le 10^{14}$ e $R - L \le 10^7$. Tempo de 4 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Os valores de $A_n$ são enormes. É preciso calculá-los? A sequência pode diminuir?

??? dica "Dica 2"

    Em quais $n$ o MMC muda? Veja $n = 6$, $n = 7$ e $n = 8$.

??? dica "Dica 3"

    Um número $n$ muda o MMC quando é uma potência de um único primo. Como achar todos em um intervalo tão alto?

## Solução

**Contar mudanças.** $A_n$ nunca diminui. Então a quantidade de valores diferentes é 1 mais o número de $n$, de $L + 1$ a $R$, em que $A_n \ne A_{n-1}$.

**Quando o MMC muda.** Ele muda em $n$ quando $n$ traz uma potência de primo que ainda não tinha aparecido.

- Se $n$ tem dois primos diferentes, como $12 = 4 \cdot 3$, cada potência já apareceu antes, em 4 e em 3. Não muda.
- Se $n = p^k$, nenhum número menor tem $k$ fatores $p$. Muda.

Basta contar quantos números de $L + 1$ a $R$ são primos ou potências de um primo.

**Primos em um intervalo alto.** Um crivo até $10^{14}$ é impossível, mas o intervalo só tem $10^7$ números. Um composto até $R$ tem um divisor primo de no máximo $\sqrt{R} \le 10^7$. O **crivo segmentado** faz:

1. um crivo comum até $\sqrt{R}$, para achar os primos pequenos;
2. para cada um, marca os múltiplos dentro do intervalo, guardado a partir de $L + 1$.

O que não foi marcado é primo.

**Potências.** Para $k \ge 2$, a base $p$ também é no máximo $\sqrt{R}$. Para cada primo pequeno, gere $p^2, p^3, \dots$ até $R$ e conte as que caem no intervalo.

!!! exemplo "Exemplo: $L = 4$ e $R = 12$"

    | $n$ | Fatoração | Muda? |
    |---:|---|---|
    | 5 | primo | sim |
    | 6 | $2 \cdot 3$ | não |
    | 7 | primo | sim |
    | 8 | $2^3$ | sim |
    | 9 | $3^2$ | sim |
    | 10 | $2 \cdot 5$ | não |
    | 11 | primo | sim |
    | 12 | $2^2 \cdot 3$ | não |

    São 5 mudanças, e a resposta é $5 + 1 = 6$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(\sqrt{R} + D) \log \log R}$

**Memória:** $\bigO{\sqrt{R} + D}$

</div>

$D = R - L$ é o tamanho do intervalo.

## Código

```cpp title="LCM Sequence"
--8<-- "editoriais/problemas/abc412-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar as potências marcadas pelo crivo como compostos e esquecê-las. $8$ e $9$ também mudam o MMC.

    -   Marcar o próprio primo como composto quando ele está no intervalo. Comece em $p^2$.

    -   Contar $L$. A primeira posição não é uma mudança, e por isso o intervalo começa em $L + 1$.

    -   Calcular $q \cdot p$ além do limite. Teste `q <= r / p` antes.

**No guia:** [Seção 10.4](../../10-teoria-dos-numeros/crivo.md) (crivo de Eratóstenes e crivo segmentado).

**Testes:** os 3 casos oficiais, 300 intervalos pequenos contra o cálculo direto do MMC, 10 intervalos altos contra outro teste de primalidade e dois casos com $R - L = 10^7$ (0,17 s). Sem envio ao juiz.

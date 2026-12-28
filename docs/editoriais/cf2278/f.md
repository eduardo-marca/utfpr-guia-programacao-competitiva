---
title: "Modulo and Counting"
description: "Editorial em português de Modulo and Counting, do Codeforces Round 1131 (Div. 3)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Modulo and Counting

<!-- editorial:cf2278/f -->

## Enunciado resumido

Dados $n$ e $m$, conte os vetores de $n$ inteiros que satisfazem

$$
m + 2 \ge a_1 \ge a_2 \ge \cdots \ge a_n \ge 1 \quad\text{e}\quad
\sum_{i=1}^{n-1} (a_i \bmod a_{i+1}) = m.
$$

Imprima a quantidade módulo $998\,244\,353$.

**Limites:** até $2000$ casos de teste; $2 \le n \le 4000$; $1 \le m \le 4000$; a soma dos $n$ é no máximo $4000$, e a dos $m$ também. Limite de memória de $512$ MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O limite $m + 2$ para $a_1$ é suspeito. Compare $a \bmod b$ com $a - b$ e estime a maior soma possível dos restos.

??? dica "Dica 2"

    A soma dos restos é no máximo $a_1 - a_n$. Quanta folga sobra entre esse valor e $m$?

??? dica "Dica 3"

    Quando $a \bmod b$ é exatamente $a - b$? E o que acontece no passo em que a sequência chega ao valor $1$?

## Solução

**Um limitante.** Para $a \ge b$, escreva $a = qb + r$, com $0 \le r < b$ e $q \ge 1$. Então

$$
(a - b) - (a \bmod b) = (q - 1)\,b \ge 0.
$$

Chame essa diferença de *desperdício* do passo. Somando todos os passos, as diferenças $a_i - a_{i+1}$ se cancelam em cadeia, e

$$
m = (a_1 - a_n) - (\text{desperdício total}).
$$

Como $a_1 \le m + 2$ e $a_n \ge 1$, temos $a_1 - a_n \le m + 1$. O desperdício total é, no máximo, $\mathbf{1}$. O problema parece ter muita liberdade e quase não tem nenhuma.

**Passos sem desperdício.** O desperdício é zero quando $q = 1$, ou seja, quando $b \le a < 2b$. Caso contrário, ele é pelo menos $b$.

**Caso $a_n \ge 2$.** Aqui $a_1 - a_n \le m$. Só há igualdade com $a_1 = m + 2$, $a_n = 2$ e nenhum desperdício.

**Caso $a_n = 1$.** Como a soma é $m \ge 1$, os valores não são todos $1$. Em algum passo, a sequência vai de $v \ge 2$ para $1$. Ali o resto é $0$ e o desperdício é $v - 1 \ge 1$. Como o total permitido é $1$, temos $v = 2$ e $a_1 = m + 2$, e todos os outros passos têm desperdício zero.

**Juntando.** Nos dois casos, o vetor tem a mesma forma:

1.  começa em $m + 2$ e chega a $2$ só com passos em que $b \le a < 2b$;

2.  depois do último $2$, tem zero ou mais uns.

Seja $f(t)$ o número de sequências de tamanho $t$ que cumprem o item 1. O resto do vetor são $n - t$ uns, sem escolha. A resposta é

$$
f(2) + f(3) + \cdots + f(n).
$$

O termo $f(1)$ é zero, porque $m + 2 \ne 2$.

**A DP.** Seja $dp_t[v]$ o número de sequências de tamanho $t$ que começam em $m + 2$, terminam em $v$ e só têm passos sem desperdício. No início, $dp_1[m + 2] = 1$. O valor antes de $b$ é algum $a$ de $b$ a $2b - 1$:

$$
dp_{t+1}[b] = \sum_{a=b}^{\min(2b - 1,\, m + 2)} dp_t[a], \qquad
f(t) = dp_t[2].
$$

Essa é a soma de um intervalo contíguo, que as somas de prefixo respondem em $\bigO{1}$. Cada tamanho custa $\bigO{m}$, e bastam duas linhas de memória.

**Por que a DP direta falha.** Sem a observação do desperdício, o estado seria (posição, valor, soma dos restos), com $4000^3 = 6{,}4 \cdot 10^{10}$ combinações.

!!! exemplo "Exemplo: $n = 4$ e $m = 3$"

    As sequências começam em $5$. A tabela mostra $dp_t[v]$:

    | $t$ | $v = 2$ | $v = 3$ | $v = 4$ | $v = 5$ |
    |---|---|---|---|---|
    | 1 | 0 | 0 | 0 | 1 |
    | 2 | 0 | 1 | 1 | 1 |
    | 3 | 1 | 3 | 2 | 1 |
    | 4 | 4 | 6 | 3 | 1 |

    Por exemplo, $dp_4[2] = dp_3[2] + dp_3[3] = 1 + 3 = 4$. A resposta é a soma da coluna $v = 2$: $0 + 0 + 1 + 4 = 5$. Os vetores são:

    -   de $t = 3$: $(5, 3, 2, 1)$;

    -   de $t = 4$: $(5, 5, 3, 2)$, $(5, 3, 3, 2)$, $(5, 3, 2, 2)$ e $(5, 4, 3, 2)$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n m}$

**Memória:** $\bigO{m}$

</div>

Como as somas dos $n$ e dos $m$ são limitadas a $4000$, o total de todos os casos não passa de cerca de $1{,}6 \cdot 10^7$ passos.

## Código

```cpp title="Modulo and Counting"
--8<-- "editoriais/cf2278/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer os vetores que terminam em $1$ e responder só $f(n)$.

    -   Permitir $a = 2b$. Nesse caso o resto é $0$, e não $b$. O passo de $4$ para $2$ é proibido.

    -   Deixar o valor $1$ entrar na DP. O passo de $2$ para $1$ tem desperdício $1$ e é tratado à parte, na soma final.

    -   Passar do topo: $2b - 1$ pode ser maior que $m + 2$.

    -   Esquecer de somar o módulo quando a diferença de prefixos fica negativa.

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md), [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) e [Seção 10.3](../../10-teoria-dos-numeros/modular.md).

**Testes:** o exemplo oficial (6 casos), todos os pares com $n \le 7$ e $m \le 8$ contra a enumeração dos vetores, e o tempo com $n = m = 4000$, de cerca de $0{,}05$ s. Sem envio ao juiz.

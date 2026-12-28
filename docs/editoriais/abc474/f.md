---
title: "Increment All Divisors"
description: "Editorial em português de Increment All Divisors, do AtCoder Beginner Contest 474."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Increment All Divisors

<!-- editorial:abc474/f -->

## Enunciado resumido

É dada uma sequência $A_1, \ldots, A_N$. Uma operação escolhe um índice $i$ e soma $1$ a $A_j$ para *todo* divisor positivo $j$ de $i$. Calcule o menor número de operações que deixa todos os elementos iguais, ou imprima $-1$ se isso for impossível.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $1 \le A_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Suponha que você já sabe o valor final $T$ de todos os elementos. Quantas vezes a operação $N$ precisa ser feita? E a operação $N - 1$?

??? dica "Dica 2"

    Percorra os índices do maior para o menor. Ao chegar em $i$, quais operações que mexem em $A_i$ já estão decididas?

??? dica "Dica 3"

    A quantidade de vezes da operação $i$ é uma expressão da forma $c_i T - d_i$. O que cada uma delas exige de $T$?

## Solução

Seja $x_i \ge 0$ o número de vezes que a operação $i$ é feita e $T$ o valor final comum. O elemento $A_i$ aumenta nas operações cujos índices são múltiplos de $i$, então precisamos de

$$
x_i + x_{2i} + x_{3i} + \cdots = T - A_i \quad \text{para todo } i.
$$

**Observação 1: fixado $T$, não há escolha.** Vamos do maior índice para o menor. Ao chegar em $i$, os valores $x_{2i}, x_{3i}, \ldots$ já são conhecidos, e

$$
x_i = T - A_i - (x_{2i} + x_{3i} + \cdots).
$$

Se algum $x_i$ for negativo, esse $T$ não serve.

**Observação 2: basta minimizar $T$.** O índice $1$ divide todos os outros, então toda operação soma $1$ a $A_1$. O total de operações é exatamente $T - A_1$, e queremos o menor $T$ válido.

**Observação 3: cada $x_i$ é linear em $T$.** Testar os valores de $T$ um a um seria lento, pois eles podem passar de $10^9$. Em vez de fixar $T$, deixamos a letra na conta. Escrevendo $x_i = c_i T - d_i$, a fórmula acima vira

$$
c_i = 1 - (c_{2i} + c_{3i} + \cdots), \qquad
d_i = A_i - (d_{2i} + d_{3i} + \cdots).
$$

Os dois vetores saem em um só laço, do fim para o começo.

**O que cada índice exige.** A condição é $c_i T \ge d_i$:

-   se $c_i > 0$, então $T \ge \ceil{d_i / c_i}$: um limite inferior;

-   se $c_i < 0$, então $T \le \floor{(-d_i) / (-c_i)}$: um limite superior;

-   se $c_i = 0$, o valor de $T$ não importa, e é preciso ter $d_i \le 0$.

Os valores válidos formam um intervalo. Se ele não é vazio, a resposta usa o menor deles; se é vazio, a resposta é $-1$.

**Por que está correto.** As condições são equivalentes ao problema: dado $T$, os $x_i$ são únicos, e a sequência de operações existe exatamente quando nenhum deles é negativo. A condição $T \ge A_i$ não precisa ser verificada à parte, porque $T - A_i$ é uma soma de valores $x$ que já são não negativos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $A = (4, 7, 4)$, do último índice para o primeiro:

    $$
    \begin{aligned}
    x_3 &= T - 4, \\
    x_2 &= T - 7, \\
    x_1 &= T - 4 - (T - 7) - (T - 4) = 7 - T.
    \end{aligned}
    $$

    Os dois primeiros pedem $T \ge 4$ e $T \ge 7$, e o último pede $T \le 7$. O único valor possível é $T = 7$, com $x = (0, 0, 3)$. O total é $7 - A_1 = 3$ operações.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    Para $A = (5, 2)$, temos $x_2 = T - 2$ e $x_1 = T - 5 - (T - 2) = -3$. O valor de $T$ sumiu da conta: aqui $c_1 = 0$ e $d_1 = 3 > 0$. Nenhum $T$ serve, e a resposta é $-1$. Faz sentido, porque toda operação que aumenta $A_2$ também aumenta $A_1$.

**Complexidade.** O índice $i$ tem $N / i$ múltiplos. A soma $N/1 + N/2 + \cdots + N/N$ é a série harmônica vezes $N$, ou seja, $\bigO{N \log N}$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Increment All Divisors"
--8<-- "editoriais/abc474/f.cpp"
```

!!! nota "Observação"

    Resolver esse sistema é fazer a **inversão de Möbius** sobre os múltiplos: $d_i = \sum_k \mu(k) A_{ki}$, e $c_i$ é a soma $\mu(1) + \cdots + \mu(\floor{N / i})$. O código não usa isso, mas a fórmula mostra que nada estoura: $\abs{c_i} \le N$ e $\abs{d_i} \le 2 \cdot 10^5 \cdot 10^9 = 2 \cdot 10^{14}$.

!!! cuidado "Erros comuns"

    -   Testar só $T = \max A$. Isso funciona para $N \le 93$, porque até aí $c_i > 0$ só acontece quando $i$ não tem outro múltiplo até $N$. A partir de $N = 94$, o menor $T$ válido pode ser maior que todos os elementos, e os exemplos não mostram esse caso.

    -   Esquecer o limite superior. Um $T$ maior nem sempre ajuda: no primeiro exemplo, $T = 8$ exigiria $x_1 = -1$.

    -   Arredondar o limite inferior para baixo quando $c_i > 1$.

    -   Usar `int` em $d_i$ ou nos limites de $T$.

**No guia:** [Seção 10.4](../../10-teoria-dos-numeros/crivo.md), com o laço sobre os múltiplos, e [Seção 10.10](../../10-teoria-dos-numeros/multiplicativas.md), com a inversão de Möbius.

**Testes:** os 3 exemplos oficiais, 300 casos com $N \le 4$ contra uma busca em largura nas sequências, 20 000 casos com $N \le 12$ contra a simulação de cada $T$, um caso com $N = 94$ em que o melhor $T$ é $\max A + 1$ e 2 casos com $N = 2 \cdot 10^5$. Sem envio ao juiz.

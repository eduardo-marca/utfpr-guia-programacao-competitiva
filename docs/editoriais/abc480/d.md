---
title: "Concatenation of Prefixes"
description: "Editorial em português de Concatenation of Prefixes, do AtCoder Beginner Contest 480."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Concatenation of Prefixes

<!-- editorial:abc480/d -->

## Enunciado resumido

Dada uma sequência $A_1, \ldots, A_N$, a sequência $B$ é formada escrevendo, um depois do outro, os prefixos de $A$ de tamanho $1, 2, \ldots, N$. Ela tem $N(N+1)/2$ elementos. Responda a $Q$ consultas: dados $L$ e $R$, calcule $B_L + B_{L+1} + \cdots + B_R$.

**Limites:** $1 \le N, Q \le 10^5$; $-10^8 \le A_i \le 10^8$; $1 \le L \le R \le N(N+1)/2$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se você soubesse calcular $f(x) = B_1 + \cdots + B_x$, como responderia a uma consulta?

??? dica "Dica 2"

    Os $x$ primeiros elementos de $B$ são alguns blocos inteiros e um pedaço do bloco seguinte. Quanto vale a soma de um bloco? E a do pedaço?

??? dica "Dica 3"

    Quantos blocos inteiros cabem em $x$ elementos? Os $k$ primeiros blocos têm $k(k+1)/2$ elementos ao todo.

## Solução

**Observação 1: basta saber somar um começo de $B$.** Se $f(x) = B_1 + \cdots + B_x$, a resposta de uma consulta é $f(R) - f(L - 1)$.

**Observação 2: tudo em $B$ é prefixo de $A$.** Chame de bloco $i$ o trecho $(A_1, \ldots, A_i)$. Com $P_i = A_1 + \cdots + A_i$, a soma do bloco $i$ é $P_i$. E o *começo* de um bloco, com $j$ elementos, também é um prefixo de $A$: a sua soma é $P_j$, qualquer que seja o bloco.

**Juntando as duas.** Seja $k$ o maior número com $k(k+1)/2 \le x$, ou seja, quantos blocos inteiros cabem em $x$ elementos. Sobram $j = x - k(k+1)/2$ elementos, que são o começo do bloco $k + 1$. Então

$$
f(x) = \underbrace{P_1 + P_2 + \cdots + P_k}_{\text{blocos inteiros}}
+ \underbrace{P_j}_{\text{pedaço}}.
$$

A primeira parte é uma soma de prefixo *das somas de prefixo*. Com $\mathit{PP}_k = P_1 + \cdots + P_k$ também calculado de antemão,

$$
f(x) = \mathit{PP}_k + P_j.
$$

Para achar $k$, fazemos busca binária: $k(k+1)/2$ cresce com $k$.

**Por que a ideia ingênua falha.** Montar $B$ e fazer as somas de prefixo nela seria imediato, mas $B$ pode ter $5\,000\,050\,000$ elementos. Não cabe na memória nem no tempo.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $A = (1, 10, 100, 1000)$, os blocos de $B$ são:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc480/d-1.svg){ .diagrama }
    </figure>

    Temos $P = (1, 11, 111, 1111)$ e $\mathit{PP} = (1, 12, 123, 1234)$. Na consulta $L = 3$, $R = 6$:

    -   $f(6)$: cabem $k = 3$ blocos e nada sobra, então $f(6) = \mathit{PP}_3 = 123$;

    -   $f(2)$: cabe $k = 1$ bloco e sobra $j = 1$ elemento, então $f(2) = \mathit{PP}_1 + P_1 = 2$.

    A resposta é $123 - 2 = 121$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Concatenation of Prefixes"
--8<-- "editoriais/abc480/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Ler $L$ e $R$ em `int`. Eles chegam a cerca de $5 \cdot 10^9$.

    -   Calcular $k(k+1)/2$ em `int`: com $k = 10^5$, o produto é cerca de $10^{10}$. A resposta também precisa de `long long`, pois chega a cerca de $5 \cdot 10^{17}$ em módulo.

    -   Achar $k$ com `sqrt` sem corrigir o resultado. Se usar a raiz, ajuste $k$ em uma unidade para cima ou para baixo depois.

    -   Acessar $P_{N+1}$ quando $x$ é o tamanho total de $B$. Na fórmula acima isso não acontece, porque nesse caso $k = N$ e $j = 0$.

**No guia:** Seções [3.3](../../03-tecnicas-fundamentais/prefixos.md) e [3.6](../../03-tecnicas-fundamentais/busca-binaria.md).

**Testes:** os 2 exemplos oficiais, todas as consultas de 300 sequências aleatórias com $N \le 8$ contra a sequência $B$ montada por inteiro e 2 casos com $N = Q = 10^5$ e valores extremos. Sem envio ao juiz.

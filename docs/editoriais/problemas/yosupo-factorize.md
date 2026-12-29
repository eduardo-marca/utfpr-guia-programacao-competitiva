---
title: "Factorize"
description: "Editorial em português de Factorize, do Library Checker."
problema: https://judge.yosupo.jp/problem/factorize
---

# Factorize

<!-- editorial:problema -->

## Enunciado resumido

Para cada um dos $Q$ números, imprima a quantidade de fatores primos, contando repetições, e os fatores em ordem crescente. Para $1$, imprima só $0$.

**Limites:** $1 \le Q \le 100$ e $1 \le a_i \le 10^{18}$. Tempo de 10 segundos. A página não informa a memória.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Dividir por todos os números até a raiz faz $10^9$ divisões por número. Você precisa de dois testes separados: saber se $n$ é primo e, se não for, achar **um** divisor qualquer.

??? dica "Dica 2"

    Para achar um divisor: se dois números $x$ e $y$ têm o mesmo resto módulo um primo $p$ que divide $n$, o que $\gcd(|x - y|, n)$ revela?

??? dica "Dica 3"

    Gere uma sequência com $x \to x^2 + c \bmod n$. Módulo $p$ ela se repete bem antes do que módulo $n$. Como perceber a repetição sem conhecer $p$?

## Solução

**Por que a divisão até a raiz falha.** Para $n = 10^{18}$, a raiz é $10^9$. Com $100$ números, seriam até $10^{11}$ divisões.

**O plano.** Uma função recursiva:

1. se $n = 1$, não há nada a fazer;
2. se $n$ é primo, anote $n$;
3. senão, ache um divisor $d$ com $1 < d < n$ e resolva $d$ e $n / d$.

**Parte 1: $n$ é primo? (Miller-Rabin)** Escreva $n - 1 = d \cdot 2^s$, com $d$ ímpar. Escolha uma base $a$ e olhe a sequência

$$
a^d, \; a^{2d}, \; a^{4d}, \; \dots, \; a^{n-1} \pmod n.
$$

Cada termo é o quadrado do anterior. Se $n$ é primo, valem duas coisas: o último termo é $1$, e os únicos números com quadrado $1$ são $1$ e $-1$. Então a sequência começa em $1$ ou passa por $-1$. Se nada disso acontece, $n$ **não** é primo com certeza. Se acontece, $n$ pode ter enganado essa base. Testar as $12$ bases primas de $2$ a $37$ é suficiente para qualquer $n < 2^{64}$, um resultado conhecido.

**Parte 2: achar um divisor (rho de Pollard).** Seja $p$ o menor primo que divide $n$. Não sabemos quem ele é, mas sabemos que $p \le \sqrt{n}$. Gere a sequência

$$
x_0 = 2, \qquad x_{k+1} = x_k^2 + c \bmod n.
$$

Olhe os mesmos números **módulo $p$**. Só há $p$ restos possíveis, então a sequência acaba repetindo um deles e entra em um ciclo. Como ela se comporta quase como um sorteio, a repetição costuma vir depois de cerca de $\sqrt{p}$ passos, como no paradoxo do aniversário.

Quando $x \equiv y \pmod p$, mas $x \ne y$, a diferença é múltipla de $p$, e $\gcd(|x - y|, n)$ é um divisor de $n$ maior que $1$. O primo aparece sem que a gente o conheça.

**Achar a repetição sem guardar tudo.** Usamos dois ponteiros na mesma sequência. O lento anda um passo, e o rápido anda dois. Dentro do ciclo, o rápido se aproxima do lento um passo por vez, e eles se encontram.

!!! exemplo "Exemplo: $n = 1343$, com $c = 1$"

    Os números módulo $1343$ são $2, 5, 26, 677, 367, \dots$. Os dois ponteiros passam por:

    | Passo | Lento | Rápido | Diferença | MDC com 1343 |
    |---|---|---|---|---|
    | 1 | 5 | 26 | 21 | 1 |
    | 2 | 26 | 367 | 341 | 1 |
    | 3 | 677 | 342 | 335 | 1 |
    | 4 | 367 | 604 | 237 | **79** |

    De fato, $1343 = 17 \cdot 79$. A figura mostra a mesma sequência módulo $79$. O desenho lembra a letra grega $\rho$ (rô), que dá nome ao método.

    <figure class="figura" markdown="span">
    ![Sequência módulo 79: 2 vai para 5, que vai para 26. Depois vem o ciclo 26, 45, 51, 74.](../../assets/figuras/editoriais/problemas/yosupo-factorize.svg){ .diagrama }
    </figure>

**Menos MDCs.** Calcular o MDC a cada passo é lento. Em vez disso, multiplicamos até $128$ diferenças, módulo $n$, e calculamos um MDC só. Se uma delas tem o fator $p$, o produto também tem.

O produto pode virar $0$, e aí o MDC seria $n$, que não serve. Quando isso vai acontecer, paramos **antes** de multiplicar. Há duas possibilidades:

- a diferença não é $0$. Então o produto anterior já tinha parte dos fatores de $n$, e o MDC dele é um divisor válido;
- a diferença é $0$. Os ponteiros se encontraram também módulo $n$. Se o produto anterior não revelou nada, tentamos outro valor de $c$.

**O custo.** São cerca de $\sqrt{p} \le n^{1/4}$ passos, perto de $32\,000$ para $n = 10^{18}$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^{1/4} \log n}$

**Memória:** $\bigO{\log n}$

</div>

O tempo é o esperado, por número. O rho depende de a sequência se comportar como um sorteio. Isso não está provado, mas funciona muito bem na prática.

## Código

```cpp title="Factorize"
--8<-- "editoriais/problemas/yosupo-factorize.cpp"
```

!!! cuidado "Erros comuns"

    -   Multiplicar com `long long`. O produto chega a $10^{36}$, por isso o código usa `__uint128_t`.

    -   Chamar o rho com $n$ primo. Ele nunca acha um divisor, e o laço não termina.

    -   Esquecer de tratar o $2$ à parte.

    -   Não trocar $c$ quando os ponteiros se encontram sem revelar um divisor.

    -   Imprimir $1$ como fator quando $a_i = 1$.

**No guia:** [Seção 10.8](../../10-teoria-dos-numeros/primalidade.md) (Miller-Rabin e rho de Pollard).

**Testes:** o caso oficial, todos os números de $1$ a $200\,000$ contra um crivo, 100 produtos de dois primos perto de $10^9$ (0,09 s), 100 produtos de primos aleatórios de vários tamanhos e casos especiais, como potências de primos e números que enganam testes de primalidade mais fracos. Sem envio ao juiz.

---
title: "Discrete Logarithm Problems"
description: "Editorial em português de Discrete Logarithm Problems, do AtCoder Beginner Contest 335, problema G."
problema: https://atcoder.jp/contests/abc335/tasks/abc335_g
---

# Discrete Logarithm Problems

<!-- editorial:problema -->

## Enunciado resumido

São dados $N$ inteiros $A_i$ e um primo $P$. Conte os pares $(i, j)$ em que alguma potência de $A_i$, com expoente positivo, deixa o mesmo resto que $A_j$ na divisão por $P$.

**Limites:** $2 \le N \le 2 \cdot 10^5$, $1 \le A_i < P$ e $2 \le P \le 10^{13}$. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolver um logaritmo discreto para cada par é viável?

??? dica "Dica 2"

    Seja a **ordem** de $a$ o menor $k \ge 1$ com $a^k = 1$. Quantos valores diferentes as potências de $a$ assumem?

??? dica "Dica 3"

    Se $b$ é uma potência de $a$, o que se pode dizer da ordem de $b$? E a volta também vale?

## Solução

**A ordem decide tudo.** A ordem de $a$ é o menor $k \ge 1$ com $a^k \equiv 1$. As potências de $a$ formam um conjunto com exatamente $k$ elementos.

**Afirmação:** $b$ é potência de $a$ quando a ordem de $b$ divide a de $a$.

Isso usa um fato sobre primos: existe um número $r$, a raiz primitiva, cujas potências geram todos de 1 a $P - 1$. Por causa disso, para cada divisor $d$ de $P - 1$, existe **um único** conjunto de $d$ elementos fechado para multiplicação, formado por todos os $x$ com $x^d \equiv 1$.

- Se $b$ é potência de $a$, e a ordem de $a$ é $d$, então $b^d \equiv 1$, e a ordem de $b$ divide $d$.
- Se a ordem de $b$ divide $d$, então $b^d \equiv 1$. Logo $b$ está no único conjunto de tamanho $d$, que é o das potências de $a$.

O problema vira contar pares em que $\text{ord}(A_j)$ divide $\text{ord}(A_i)$.

**Calcular a ordem.** Ela divide $P - 1$. Fatore $P - 1$ e comece com $k = P - 1$. Para cada primo $q$ da fatoração, enquanto $a^{k/q} \equiv 1$, troque $k$ por $k / q$. O que sobra é a ordem. As multiplicações passam de 64 bits, e o código usa `__int128`.

**Contar os pares.** As ordens são divisores de $P - 1$, e um número até $10^{13}$ tem no máximo cerca de dez mil. Conte quantos elementos há em cada ordem. Para saber quantos têm ordem que divide $d$, faça uma soma sobre divisores, um primo por vez:

`soma[d] += soma[d / q]`, para $d$ em ordem crescente.

É a mesma ideia da soma sobre subconjuntos, com primos no lugar de bits.

!!! exemplo "Exemplo: $P = 13$ e os números 2, 3 e 5"

    | $a$ | Potências | Ordem | Ordens que dividem |
    |---:|---|---:|---|
    | 2 | todas de 1 a 12 | 12 | 12, 3 e 4: três números |
    | 3 | 3, 9, 1 | 3 | 3: um número |
    | 5 | 5, 12, 8, 1 | 4 | 4: um número |

    O total é $3 + 1 + 1 = 5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt{P} + N \log^2 P + D \log^2 P}$

**Memória:** $\bigO{N + D}$

</div>

$D$ é a quantidade de divisores de $P - 1$. O termo de $N$ é o pior caso. Para números aleatórios, são poucas potências por elemento.

## Código

```cpp title="Discrete Logarithm Problems"
--8<-- "editoriais/problemas/abc335-g.cpp"
```

!!! cuidado "Erros comuns"

    -   Multiplicar em `long long`. O produto chega a $10^{26}$.

    -   Parar de dividir $k$ por $q$ depois da primeira vez. O fator pode sair várias vezes.

    -   Esquecer os pares com $i = j$ e os dois sentidos de cada par. O problema conta pares ordenados.

    -   Fatorar $P - 1$ de novo para cada elemento.

**No guia:** [Seção 10.9](../../10-teoria-dos-numeros/log-discreto.md) (ordem e raízes primitivas) e [Seção 6.9](../../06-programacao-dinamica/sos.md) (DP sobre subconjuntos).

**Testes:** os 3 casos oficiais, 300 casos com $P < 80$ contra a geração de todas as potências e sete casos com $N = 2 \cdot 10^5$ e primos grandes, inclusive com $P - 1$ cheio de divisores (até 1,3 s). Sem envio ao juiz.

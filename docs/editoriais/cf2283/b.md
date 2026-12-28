---
title: "Rhythmic String"
description: "Editorial em português de Rhythmic String, do Educational Codeforces Round 196."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Rhythmic String

<!-- editorial:cf2283/b -->

## Enunciado resumido

O *período* de uma string binária $s$ de tamanho $m$ é o menor $k$, com $1 \le k < m$, tal que $s_i = s_{i+k}$ para todo $i$ de $1$ a $m - k$. A string é *rítmica* se tem um período $p$ e há exatamente um `1` entre os seus $p$ primeiros caracteres.

É dado um vetor $a$ com $n$ inteiros. Começamos com uma string de $10^{18}$ zeros e, para cada $a_i$, trocamos por `1` todos os caracteres em posições múltiplas de $a_i$. As posições começam em $1$. Calcule quantos elementos de $a$, no mínimo, devem ser removidos antes disso para que a string final seja rítmica.

**Limites:** até $5000$ casos de teste; $1 \le n \le 5000$, e a soma dos $n$ também é no máximo $5000$; $1 \le a_i \le 10^9$; tempo limite de 2 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Onde fica o primeiro `1` da string? E que outra posição certamente tem `1`?

??? dica "Dica 2"

    Mostre que o período de uma string rítmica só pode ser o menor elemento mantido. O que isso exige dos outros elementos?

??? dica "Dica 3"

    Compare o limite de $n$ com o tempo: $n^2$ é aceitável.

## Solução

**Qual é o período.** Seja $m$ o menor elemento mantido. O primeiro `1` da string está na posição $m$. Suponha que ela seja rítmica, com período $p$:

-   os $p$ primeiros caracteres têm um `1`, então $p \ge m$, e esse `1` é o da posição $m$;

-   pela repetição, os `1` estão exatamente em $m, m + p, m + 2p, \dots$;

-   a posição $2m$ também tem `1`, então $2m = m + jp$ para algum $j \ge 1$. Logo $m = jp \ge p$.

Portanto $p = m$, e os `1` são exatamente os múltiplos de $m$.

**Condição simples.** Cada elemento mantido $x$ põe um `1` na posição $x$, então $x$ é múltiplo de $m$. Vale também a volta: se todos são múltiplos de $m$, os `1` são exatamente os múltiplos de $m$, e a string é rítmica. A string de $10^{18}$ caracteres some do problema:

!!! ideia "Ideia principal"

    Mantenha o maior número possível de elementos que sejam múltiplos de um deles.

**Algoritmo.** Para cada $m$ do vetor, conte os múltiplos de $m$ no vetor. A resposta é $n$ menos a maior contagem. São $n^2 \le 2{,}5 \cdot 10^7$ restos.

**Por que a ideia ingênua falha.** É tentador fixar $m$ como o menor elemento do vetor *original*. Só que ele próprio pode ser o elemento a remover, como no exemplo.

!!! exemplo "Exemplo: terceiro caso do enunciado"

    Em $a = (6, 10, 20, 30)$:

    | $m$ | múltiplos de $m$ em $a$ | quantos ficam |
    |---|---|---|
    | $6$ | $6, 30$ | $2$ |
    | $10$ | $10, 20, 30$ | $3$ |
    | $20$ | $20$ | $1$ |
    | $30$ | $30$ | $1$ |

    O melhor é $m = 10$, e a resposta é $4 - 3 = 1$: removemos o $6$, que é justamente o menor.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Rhythmic String"
--8<-- "editoriais/cf2283/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar sempre o menor elemento do vetor como $m$.

    -   Contar valores repetidos uma vez só. Dois elementos iguais podem ficar juntos, pois um é múltiplo do outro.

    -   Remover tudo. Sem elementos, a string só tem zeros e não é rítmica; manter um elemento sempre funciona.

    -   Trocar a ordem do resto: o teste é `x % m == 0`, com `m` no papel do período.

**No guia:** [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md) e [Seção 4.1](../../04-paradigmas/busca-completa.md).

**Testes:** o exemplo oficial; todos os vetores com $n \le 4$ e $a_i \le 6$, montando a string de cada subconjunto e aplicando a definição de período; um caso com $n = 5000$, só para o tempo. Sem envio ao juiz.

---
title: "Desafio do Chefão"
description: "Editorial em português de Desafio do Chefão, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Desafio do Chefão

<!-- editorial:sbc2024/d -->

## Enunciado resumido

O chefão tem vida $n$. Há $m$ magias; a magia $i$ tira $a_i$ de vida, mas só pode ser usada se a vida atual é pelo menos $a_i$ e é divisível por $2^{b_i}$. De quantas formas, módulo $10^9 + 7$, uma sequência de magias zera a vida? **Limites:** $n \le 10^{18}$; $m \le 10^5$; $a_i \le 100$; $b_i \le 60$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Sem a condição da divisibilidade, como você contaria as formas com $n$ até $10^{18}$ e golpes de até $100$?

??? dica "Dica 2"

    Com ela, a matriz de cada passo só depende do expoente de $2$ na vida atual. Quantas matrizes diferentes existem?

??? dica "Dica 3"

    Escreva os expoentes de $2$ em $1, 2, 3, \ldots$ e procure a repetição. Como montar o produto de um bloco de tamanho $2^{k+1}$ com o de $2^k$?

## Solução

**A recorrência.** Seja $f(x)$ o número de formas com vida $x$: $f(0) = 1$ e $f(x) = \sum f(x - a_i)$ sobre as magias com $2^{b_i} \mid x$. Sem a divisibilidade, seria uma recorrência linear com $100$ termos, resolvida por exponenciação de matrizes. Com ela, a matriz de cada passo depende de $x$, mas só pelo expoente de $2$ em $x$: são cerca de $60$ matrizes diferentes, $M_0, M_1, \ldots$

**A sequência de passos se repete.** Os expoentes de $2$ em $1, 2, 3, \ldots$ são $0, 1, 0, 2, 0, 1, 0, 3, \ldots$ Seja $P_k$ o produto dos passos pelos números que ficam *estritamente entre* dois múltiplos seguidos de $2^k$. O expoente deles não depende de quais múltiplos são. No meio de um bloco de $2^{k+1}$ há um número com expoente exatamente $k$:

$$
P_0 = I, \qquad P_{k+1} = P_k \, M_k \, P_k.
$$

**Chegar a $n$.** Some os bits de $n$ do maior para o menor. Estando num múltiplo de $2^{k+1}$, o bit $k$ avança $2^k$: aplique $P_k$ e depois $M_k$, pois o número a que chegamos tem expoente exatamente $k$.

**Custo.** Multiplicar por $M_k$ é barato: uma linha nova e um deslocamento. Sobra um produto de matrizes $100 \times 100$ por nível, uns $6 \cdot 10^7$ passos no total. As magias iguais são contadas juntas, em `qtd[b][a]`. O estado inicial tem $f(0) = 1$ e zeros nos valores negativos, o que cuida da condição $a_i \le x$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{100^3 \log n + m}$

**Memória:** $\bigO{100^2 \log n}$

</div>

## Código

```cpp title="Desafio do Chefão"
--8<-- "editoriais/sbc2024/d.cpp"
```

**No guia:** [Seção 12.1](../../12-matrizes-e-polinomios/matrizes.md).

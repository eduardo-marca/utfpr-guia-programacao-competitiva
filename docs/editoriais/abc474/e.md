---
title: "One Time Coupon"
description: "Editorial em português de One Time Coupon, do AtCoder Beginner Contest 474."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# One Time Coupon

<!-- editorial:abc474/e -->

## Enunciado resumido

Uma loja vende $N$ produtos, e cada um pode ser comprado quantas vezes você quiser. Há duas formas de comprar o produto $i$:

-   sem cupom, por $A_i$ ienes, e você *ganha* um cupom;

-   *gastando* um cupom, por $B_i$ ienes.

Você começa sem cupons. Qual é o menor gasto para comprar cada produto pelo menos uma vez? São $T$ casos de teste.

**Limites:** $1 \le T, N \le 2 \cdot 10^5$, com soma dos $N$ até $2 \cdot 10^5$; $1 \le B_i < A_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A ordem das compras atrapalha? Quando um conjunto de compras pode ser posto em uma ordem válida?

??? dica "Dica 2"

    Suponha que exatamente $k$ produtos serão comprados com cupom. Quais devem ser?

??? dica "Dica 3"

    Os outros $N - k$ produtos dão $N - k$ cupons. Se $k$ for maior que isso, de onde vêm os cupons que faltam, e quanto custa cada um?

## Solução

**Observação 1: a ordem não é problema.** Fazemos primeiro todas as compras sem cupom e depois as com cupom. Um conjunto de compras é possível exatamente quando o número de compras com cupom não passa do número de compras sem cupom.

**Observação 2: compras repetidas só servem para ganhar cupom.** Repetir um produto gastando cupom custa dinheiro e não ajuda em nada. Repetir sem cupom dá um cupom, e nesse caso o melhor é repetir sempre o produto de menor $A_i$. Chame esse menor preço de $m$: um cupom extra custa $m$.

**Observação 3: fixado $k$, a escolha é gulosa.** Seja $k$ o número de produtos comprados com cupom. Partimos do gasto de comprar tudo sem cupom, $A_1 + \cdots + A_N$. Usar cupom no produto $i$ economiza $A_i - B_i$. O número de cupons necessários depende só de $k$, e não de quais produtos foram escolhidos. Então escolhemos as $k$ maiores economias.

**O custo para cada $k$.** Os outros $N - k$ produtos dão $N - k$ cupons, e faltam $\max(0,\; 2k - N)$. Com as economias em ordem decrescente, $e_1 \ge e_2 \ge \cdots \ge e_N$, o gasto é

$$
f(k) = \sum_{i=1}^{N} A_i - \sum_{i=1}^{k} e_i
+ \max(0,\; 2k - N) \cdot m.
$$

Testamos todos os $k$ de $0$ a $N$, atualizando a soma das economias a cada passo, e ficamos com o menor.

**Por que está correto.** Pegue uma solução ótima e seja $k$ o número de produtos que ela só compra com cupom. Os outros $N - k$ são comprados sem cupom pelo menos uma vez. Como são gastos pelo menos $k$ cupons, há pelo menos $k$ compras sem cupom, e as que passam das $N - k$ obrigatórias custam no mínimo $m$ cada. O gasto é, portanto, pelo menos $f(k)$. No sentido contrário, cada $f(k)$ corresponde a uma lista de compras possível.

**Por que a ideia ingênua falha.** É natural usar cupom em no máximo metade dos produtos e nunca comprar nada repetido. O exemplo abaixo mostra que isso não basta: um produto barato pode valer a pena só pelo cupom.

!!! exemplo "Exemplo: primeiro caso do exemplo"

    Os produtos $(A_i, B_i)$ são $(11, 6)$, $(6, 5)$, $(2, 1)$, $(8, 3)$ e $(7, 4)$. As economias em ordem são $5, 5, 3, 1, 1$, a soma dos $A_i$ é $34$ e $m = 2$.

    | $k$ | $34 - (e_1 + \cdots + e_k)$ | **cupons que faltam** | **custo deles** | $f(k)$ |
    |---|---|---|---|---|
    | 0 | 34 | 0 | 0 | 34 |
    | 1 | 29 | 0 | 0 | 29 |
    | 2 | 24 | 0 | 0 | 24 |
    | 3 | 21 | 1 | 2 | **23** |
    | 4 | 20 | 3 | 6 | 26 |
    | 5 | 19 | 5 | 10 | 29 |

    O mínimo é $23$, com $k = 3$: compramos o terceiro produto duas vezes para ter três cupons. Sem repetir nada, o melhor seria $24$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N} \text{ por caso}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="One Time Coupon"
--8<-- "editoriais/abc474/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Ordenar por $B_i$ ou por $A_i$. O que importa é a economia $A_i - B_i$.

    -   Parar em $k = \floor{N / 2}$, ou seja, nunca comprar cupons extras.

    -   Procurar o menor $A_i$ só entre os produtos comprados sem cupom. Qualquer produto pode ser comprado de novo, inclusive um que também será comprado com cupom.

    -   Usar `int`. A soma dos preços chega a $2 \cdot 10^{14}$.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md).

**Testes:** o exemplo oficial, 6000 casos aleatórios com $N \le 6$ contra o algoritmo de Dijkstra nos estados (produtos já comprados, cupons), um caso com $N = 2 \cdot 10^5$ e outro com $T = 2 \cdot 10^5$. Sem envio ao juiz.

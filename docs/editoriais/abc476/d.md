---
title: "Automat"
description: "Editorial em português de Automat, do AtCoder Beginner Contest 476."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Automat

<!-- editorial:abc476/d -->

## Enunciado resumido

Existem notas de $1$ dólar e de $K$ dólares. Temos $X$ notas de $1$ e $Y$ notas de $K$. Uma máquina vende $N$ sobremesas, de preços $A_i$, e aceita os dois tipos de nota. Outra vende $M$ bebidas, de preços $B_j$, e aceita só notas de $K$. As duas dão o troco inteiro em notas de $1$. Cada produto pode ser comprado no máximo uma vez, e as compras são feitas na ordem que quisermos. Calcule o maior número de produtos que dá para comprar.

**Limites:** $1 \le N, M \le 2 \cdot 10^5$; $2 \le K \le 10^9$; $0 \le X \le 10^{15}$; $0 \le Y \le 10^9$; $1 \le A_i, B_j \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O troco de uma bebida serve para comprar sobremesas. O troco de uma sobremesa serve para comprar bebidas? O que isso diz sobre a ordem?

??? dica "Dica 2"

    Fixe o conjunto de produtos. Quais são as duas condições para conseguir comprar todos? Uma fala das notas de $K$, e a outra, do dinheiro total.

??? dica "Dica 3"

    Fixe a *quantidade* de bebidas, $j$. Quais escolher? E quantas sobremesas cabem depois?

## Solução

**Observação 1: bebidas primeiro.** As notas de $K$ nunca voltam: o troco vem sempre em notas de $1$. Só as bebidas exigem notas de $K$, então é melhor comprá-las enquanto ainda temos todas. O troco delas continua disponível para as sobremesas.

**Observação 2: duas condições bastam.** Uma bebida de preço $b$ gasta pelo menos $\ceil{b/K}$ notas de $K$. Um conjunto de produtos pode ser comprado se e só se:

1.  a soma de $\ceil{b/K}$ nas bebidas escolhidas é no máximo $Y$;

2.  a soma de todos os preços é no máximo $X + K Y$, o dinheiro total.

As duas são claramente necessárias. Também são suficientes: pela primeira, compramos todas as bebidas, pagando cada uma com $\ceil{b/K}$ notas. O que sobra é $X + KY$ menos o preço delas, em notas dos dois tipos. A máquina de sobremesas aceita qualquer nota, e cada compra diminui o dinheiro em exatamente o preço. Assim, nas sobremesas só importa o total.

**Observação 3: as mais baratas.** Fixada a quantidade $j$ de bebidas, as $j$ mais baratas têm a menor soma de preços. Elas também têm a menor soma de $\ceil{b/K}$, porque um preço maior nunca precisa de menos notas. As duas condições ficam o mais folgadas possível ao mesmo tempo. Nas sobremesas, também escolhemos as mais baratas.

**Algoritmo.** Ordenamos $A$ e $B$. Para $j = 0, 1, 2, \ldots$, enquanto as notas de $K$ bastam, calculamos o dinheiro que sobra e quantas sobremesas, das mais baratas, cabem nele. A resposta é o maior valor de $j$ mais essa quantidade. Quando $j$ cresce, o dinheiro diminui, e a quantidade de sobremesas também. Por isso, um ponteiro que só anda para trás resolve, sem busca binária.

**Por que as ideias ingênuas falham.**

-   *Comprar sempre o produto mais barato.* Com $K = 10$, $X = 0$ e $Y = 1$, uma sobremesa de $3$ e uma bebida de $5$: quem compra a sobremesa primeiro gasta a única nota de $10$ e fica sem a bebida. Comprando a bebida, o troco de $5$ paga a sobremesa.

-   *Comprar o máximo de bebidas.* Com $K = 10$, $X = 0$ e $Y = 1$, duas sobremesas de $1$ e uma bebida de $10$: a bebida consome tudo, e o melhor é comprar as duas sobremesas.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $K = 10$, $X = 50$ e $Y = 6$, com $110$ dólares no total. Em ordem, as sobremesas custam $22$ e $30$, e as bebidas, $12$, $20$ e $24$, que gastam $2$, $2$ e $3$ notas de $10$.

    | $j$ | notas de $K$ que sobram | dinheiro | sobremesas | total |
    |---|---|---|---|---|
    | 0 | 6 | 110 | 2 | 2 |
    | 1 | 4 | 98 | 2 | 3 |
    | 2 | 2 | 78 | 2 | 4 |
    | 3 | $-1$ | — | — | impossível |

    A resposta é $4$. Com três bebidas ainda haveria dinheiro, mas faltaria uma nota de $10$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N + M \log M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Automat"
--8<-- "editoriais/abc476/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int`. O dinheiro total chega a $10^{15} + 10^{18}$, que cabe em `long long`.

    -   Calcular $\ceil{b/K}$ com ponto flutuante. Use `(b + k - 1) / k`.

    -   Verificar só o dinheiro total e esquecer a quantidade de notas de $K$. No exemplo 2, há $677677677766666$ notas de $1$ e nenhuma de $K$, e nenhuma bebida pode ser comprada.

    -   Começar em $j = 1$. Pode ser melhor, ou obrigatório, não comprar nenhuma bebida.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) e [Seção 3.4](../../03-tecnicas-fundamentais/dois-ponteiros.md).

**Testes:** os 3 exemplos oficiais, 3000 casos aleatórios com $N, M \le 3$ contra uma busca em todas as ordens de compra e formas de pagar, os dois contraexemplos do texto e 3 casos com $N = M = 2 \cdot 10^5$. Sem envio ao juiz.

---
title: "Grapes"
description: "Editorial em português de Grapes, do AtCoder Beginner Contest 478."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Grapes

<!-- editorial:abc478/a -->

## Enunciado resumido

Há $N$ pessoas em fila, numeradas de $1$ a $N$, e $M$ uvas. As uvas são entregues uma a uma, na ordem $1, 2, \ldots, N$, e depois da pessoa $N$ a entrega recomeça na pessoa $1$, até as uvas acabarem. Diga quantas uvas cada pessoa recebe.

**Limites:** $1 \le N \le 100$; $1 \le M \le 10000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas voltas completas a entrega dá?

??? dica "Dica 2"

    Na última volta, incompleta, quem ainda recebe uma uva?

## Solução

Cada volta completa gasta $N$ uvas e dá uma a cada pessoa. São $\floor{M / N}$ voltas completas, e sobram $M \bmod N$ uvas, que vão para as primeiras pessoas da fila. Portanto, a pessoa $i$ recebe $\floor{M / N} + 1$ uvas se $i \le M \bmod N$ e $\floor{M / N}$ uvas caso contrário.

Os limites são pequenos, e simular a entrega com um vetor de contadores também funciona: a uva $k$, contando a partir de $0$, vai para a pessoa $k \bmod N + 1$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $N = 3$ e $M = 5$, há $\floor{5 / 3} = 1$ volta completa e sobram $2$ uvas. As pessoas $1$ e $2$ recebem $2$ uvas, e a pessoa $3$ recebe $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Grapes"
--8<-- "editoriais/abc478/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Escrever `i < m % n` com $i$ a partir de $1$: uma pessoa fica sem a uva dela. Essa comparação só vale com $i$ a partir de $0$.

    -   Omitir os parênteses em `(i <= m % n)`. Sem eles, o `<<` é aplicado antes da comparação, e o código não compila.

**No guia:** [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md), sobre divisão e resto.

**Testes:** os 3 exemplos oficiais e todas as entradas com $N \le 100$ e $M \le 400$ contra a simulação da entrega. Sem envio ao juiz.

---
title: "Not X"
description: "Editorial em português de Not X, do AtCoder Beginner Contest 474."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Not X

<!-- editorial:abc474/a -->

## Enunciado resumido

Dado um inteiro $X$ entre $1$ e $3$, imprima um inteiro entre $1$ e $3$ diferente de $X$. Se houver mais de um, qualquer um é aceito.

**Limites:** $1 \le X \le 3$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Sempre há duas respostas certas. Você só precisa de uma regra que nunca devolva o próprio $X$.

??? dica "Dica 2"

    Imagine os números $1$, $2$ e $3$ em um círculo. O que acontece se você sempre andar uma posição?

## Solução

Coloque $1$, $2$ e $3$ em um círculo e responda o número seguinte a $X$. Como o círculo tem três números, o seguinte nunca é o próprio $X$.

A conta $X \bmod 3 + 1$ faz isso sem nenhum `if`. Para $X = 1$ e $X = 2$, ela dá $X + 1$. Para $X = 3$, o resto é $0$ e a resposta volta para $1$.

!!! exemplo "Exemplo: os três exemplos do enunciado"

    Para $X = 1$ a conta dá $2$, para $X = 2$ dá $3$ e para $X = 3$ dá $1$. No terceiro exemplo, a saída oficial é $2$, mas $1$ também é aceito.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Not X"
--8<-- "editoriais/abc474/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Imprimir $X + 1$ sem tratar o $3$. A resposta $4$ está fora do intervalo.

    -   Usar $(X + 1) \bmod 3$. Para $X = 2$, o resultado é $0$, também fora do intervalo.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md), sobre a leitura do enunciado.

**Testes:** as 3 entradas possíveis, que são os 3 exemplos oficiais. O teste confere se a resposta é válida. Sem envio ao juiz.

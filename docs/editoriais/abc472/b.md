---
title: "Break a Stick"
description: "Editorial em português de Break a Stick, do AtCoder Beginner Contest 472."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Break a Stick

<!-- editorial:abc472/b -->

## Enunciado resumido

Uma vareta tem $N - 1$ marcas, que a dividem em $N$ partes de comprimentos $L_1, \ldots, L_N$, nessa ordem. Escolha uma marca e quebre a vareta ali. Qual é a menor diferença possível, em valor absoluto, entre os comprimentos dos dois pedaços?

**Limites:** $2 \le N \le 100$; $1 \le L_i \le 10^5$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    São só $N - 1$ lugares para quebrar. Dá para testar todos?

??? dica "Dica 2"

    Se você conhece o comprimento total e o do pedaço da esquerda, o da direita sai de uma subtração.

## Solução

Seja $T$ a soma de todas as partes. Se quebramos depois da parte $i$, o pedaço da esquerda mede $E = L_1 + \cdots + L_i$, e o da direita mede $T - E$. A diferença é

$$
|E - (T - E)|.
$$

Percorremos $i$ de $1$ a $N - 1$, somando $L_i$ a $E$ em cada passo, e guardamos a menor diferença. Todas as quebras possíveis são testadas, e por isso o mínimo está certo.

Com $N \le 100$, refazer as duas somas em cada marca também passa: são menos de $10^4$ parcelas. A soma acumulada é mais curta e serviria até para $N$ muito maior.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $L = (5, 2, 3, 8)$ e $T = 18$.

    | quebra depois da parte | $E$ | $T - E$ | diferença |
    |---|---|---|---|
    | 1 | 5 | 13 | 8 |
    | 2 | 7 | 11 | 4 |
    | 3 | 10 | 8 | **2** |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Break a Stick"
--8<-- "editoriais/abc472/b.cpp"
```

A soma máxima é $100 \cdot 10^5 = 10^7$, que cabe em `int`.

!!! cuidado "Erros comuns"

    -   Deixar o laço ir até $i = N$. Essa “quebra” deixaria um pedaço vazio, e não existe marca ali.

    -   Ordenar as partes. A ordem delas na vareta é fixa.

    -   Esquecer o valor absoluto: quando a esquerda é menor, a diferença fica negativa e ganha o mínimo indevidamente.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md).

**Testes:** os 3 exemplos oficiais, $20000$ casos aleatórios contra a conta refeita em cada marca, e um caso com $N = 99$ e todas as partes iguais a $10^5$. Sem envio ao juiz.

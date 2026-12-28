---
title: "Topping"
description: "Editorial em português de Topping, do AtCoder Beginner Contest 478."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Topping

<!-- editorial:abc478/b -->

## Enunciado resumido

Uma loja de lámen tem $N$ coberturas. A cobertura $i$ custa $i$ e dá felicidade $W_i$. Escolha exatamente três coberturas diferentes com preço total no máximo $V$ e maximize a soma das felicidades. A entrada garante que existe uma escolha possível.

**Limites:** $3 \le N \le 100$; $6 \le V \le 3N - 3$; $1 \le W_i \le 10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos trios de coberturas existem quando $N = 100$?

??? dica "Dica 2"

    Como percorrer cada trio uma única vez, sem repetir coberturas?

## Solução

Há no máximo $\binom{100}{3} = 161700$ trios, e dá para testar todos. Três laços com $i < j < k$ visitam cada trio uma única vez e já garantem que as coberturas são diferentes. Se $i + j + k \le V$, o trio é um candidato, e guardamos a maior soma $W_i + W_j + W_k$.

**Por que não escolher as três maiores felicidades.** Elas podem ser caras demais, como no exemplo abaixo. Também não dá para fixar a cobertura de maior felicidade e completar o trio: com $V = 9$ e $W = (1, 9, 9, 9, 10)$, a cobertura $5$ só cabe em trios de soma $20$, enquanto $(2, 3, 4)$ soma $27$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $V = 9$ e $W = (31, 41, 59, 26, 53)$, as três maiores felicidades são as das coberturas $2$, $3$ e $5$, que custam $10$. O trio $(1, 3, 5)$ custa $9$ e soma $31 + 59 + 53 = 143$. Os outros trios que cabem são

    | Trio | Preço | Felicidade |
    |---|---|---|
    | $(1, 2, 3)$ | 6 | 131 |
    | $(1, 2, 4)$ | 7 | 98 |
    | $(1, 2, 5)$ | 8 | 125 |
    | $(1, 3, 4)$ | 8 | 116 |
    | $(2, 3, 4)$ | 9 | 126 |

    e a resposta é $143$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^3}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Topping"
--8<-- "editoriais/abc478/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Ler $W$ a partir do índice $0$ e usar o índice como preço. A primeira cobertura custa $1$, e não $0$.

    -   Aceitar trios com repetição, por começar $j$ em $i$ ou $k$ em $j$.

    -   Exigir preço exatamente igual a $V$. No segundo exemplo, $V = 16$ e a melhor escolha custa $15$.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md), sobre busca completa.

**Testes:** os 2 exemplos oficiais, 2000 casos aleatórios com $N \le 10$ contra todos os subconjuntos de três coberturas e um caso com $N = 100$. Sem envio ao juiz.

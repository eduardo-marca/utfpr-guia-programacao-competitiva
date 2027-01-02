---
title: "Count Order"
description: "Editorial em português de Count Order, do AtCoder Beginner Contest 150, problema C."
problema: https://atcoder.jp/contests/abc150/tasks/abc150_c
---

# Count Order

<!-- editorial:problema -->

## Enunciado resumido

São dadas duas permutações, $P$ e $Q$, dos números de 1 a $N$. Coloque todas as permutações em ordem lexicográfica. Se $P$ é a $a$-ésima e $Q$ é a $b$-ésima, imprima $|a - b|$.

**Limites:** $2 \le N \le 8$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas permutações existem com $N = 8$? Dá para passar por todas?

??? dica "Dica 2"

    Como gerar as permutações já em ordem lexicográfica?

## Solução

**O limite é a pista.** Com $N = 8$, existem $8! = 40320$ permutações. Passar por todas é rápido.

**Gerar em ordem.** A função `next_permutation` troca o vetor pela próxima permutação na ordem lexicográfica. Quando não há próxima, ela devolve `false`. Comece pela primeira de todas, $1, 2, \dots, N$, e conte.

Cada permutação gerada recebe um número: 1, 2, 3, … Quando ela for igual a $P$, guarde o número em $a$. Quando for igual a $Q$, guarde em $b$. Em C++, `==` compara dois vetores inteiros.

O laço é `do … while` porque a primeira permutação também precisa ser examinada antes de avançar.

!!! exemplo "Exemplo: $P = (1, 3, 2)$ e $Q = (3, 1, 2)$"

    | Número | Permutação | |
    |---:|---|---|
    | 1 | 1 2 3 | |
    | 2 | 1 3 2 | é $P$: $a = 2$ |
    | 3 | 2 1 3 | |
    | 4 | 2 3 1 | |
    | 5 | 3 1 2 | é $Q$: $b = 5$ |
    | 6 | 3 2 1 | |

    A resposta é $|2 - 5| = 3$.

**E se $N$ fosse grande?** Dá para calcular a posição sem gerar nada. Para cada posição, conte quantos números ainda livres são menores que o escolhido e multiplique pelo fatorial do que falta. Aqui não é necessário.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N! \cdot N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Count Order"
--8<-- "editoriais/problemas/abc150-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Começar de um vetor que não está em ordem crescente. O `next_permutation` só avança, e as anteriores ficam de fora.

    -   Usar `if … else if` nos dois testes. Com $P = Q$, o segundo nunca roda, e $b$ fica com 0.

    -   Usar `while` no lugar de `do … while` e pular a primeira permutação.

**No guia:** [Seção 2.7](../../02-cpp-e-stl/algoritmos.md) (algoritmos da biblioteca padrão) e [Seção 4.1](../../04-paradigmas/busca-completa.md#gerando-permutações) (gerando permutações).

**Testes:** os 3 casos oficiais, 180 pares aleatórios com $N$ até 4 contra a lista completa e a maior distância com $N = 8$. Sem envio ao juiz.

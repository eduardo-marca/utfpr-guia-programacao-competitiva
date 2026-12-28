---
title: "Old Maid"
description: "Editorial em português de Old Maid, do AtCoder Beginner Contest 473."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Old Maid

<!-- editorial:abc473/b -->

## Enunciado resumido

Takahashi tem $N$ cartas, e a carta $i$ traz o número $A_i$. Enquanto for possível, ele escolhe duas cartas com o mesmo número e as come. Calcule a soma dos números das cartas que sobram no fim.

**Limites:** $1 \le N \le 100$; $1 \le A_i \le 100$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As cartas com o número $5$ influenciam as cartas com o número $8$?

??? dica "Dica 2"

    Se há $7$ cartas com o mesmo número, quantas sobram? E se há $6$?

## Solução

Uma operação só mexe em cartas de um mesmo número, então cada número pode ser tratado sozinho.

Suponha que haja $q$ cartas com o número $v$. Cada operação tira duas, e elas continuam enquanto houver pelo menos duas. No fim:

-   se $q$ é par, não sobra nenhuma;

-   se $q$ é ímpar, sobra exatamente uma, que soma $v$.

As escolhas de Takahashi não mudam o resultado, e por isso o enunciado pode pedir “a” soma. A resposta é a soma dos números que aparecem uma quantidade ímpar de vezes.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $A = (2, 7, 1, 8, 2, 8, 1, 8)$:

    | número | quantidade | sobram | soma |
    |---|---|---|---|
    | 1 | 2 | 0 | 0 |
    | 2 | 2 | 0 | 0 |
    | 7 | 1 | 1 | 7 |
    | 8 | 3 | 1 | 8 |

    A resposta é $7 + 8 = 15$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + V}$

**Memória:** $\bigO{V}$

</div>

Aqui, $V = 100$ é o maior número possível numa carta.

## Código

```cpp title="Old Maid"
--8<-- "editoriais/abc473/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar só os números que aparecem uma única vez. Com três cartas iguais, uma também sobra.

    -   Somar $v$ vezes a quantidade original. Sobra no máximo uma carta de cada número.

    -   Criar o vetor de contagem com $100$ posições e acessar a posição $100$. São necessárias $101$.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/sequenciais.md).

**Testes:** os 3 exemplos oficiais e $5000$ casos aleatórios contra uma simulação que escolhe os pares ao acaso. Sem envio ao juiz.

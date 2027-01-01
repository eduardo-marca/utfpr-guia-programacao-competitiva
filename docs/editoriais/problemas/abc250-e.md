---
title: "Prefix Equality"
description: "Editorial em português de Prefix Equality, do AtCoder Beginner Contest 250, problema E."
problema: https://atcoder.jp/contests/abc250/tasks/abc250_e
---

# Prefix Equality

<!-- editorial:problema -->

## Enunciado resumido

São dadas duas sequências $A$ e $B$ de tamanho $N$. Em cada uma de $Q$ consultas $(x, y)$, diga se o conjunto de valores dos $x$ primeiros de $A$ é igual ao dos $y$ primeiros de $B$. Repetições não importam.

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$ e valores de 1 a $10^9$. Tempo de 4 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Comparar dois conjuntos por consulta custa quanto? Dá para resumir um conjunto em um número?

??? dica "Dica 2"

    A soma dos valores serve de resumo? Ache dois conjuntos diferentes com a mesma soma.

??? dica "Dica 3"

    E se cada valor recebesse um código aleatório de 64 bits?

## Solução

**Por que comparar direto falha.** Cada consulta pode envolver $2 \cdot 10^5$ valores.

**Resumir o conjunto em um número.** Se cada conjunto tivesse um número que o identificasse, bastaria comparar dois números. A soma dos valores não serve: $\{1, 4\}$ e $\{2, 3\}$ têm a mesma soma. O XOR também não: $\{1, 2\}$ e $\{3\}$ dão 3.

**Códigos aleatórios.** Sorteie um código de 64 bits para cada valor diferente. O resumo do conjunto é o XOR dos códigos.

- Conjuntos iguais sempre dão o mesmo resumo, em qualquer ordem.
- Conjuntos diferentes dão o mesmo resumo com chance de 1 em $2^{64}$. Os valores que estão em um só dos dois deixam no resultado o XOR de códigos sorteados, que é um número aleatório. Ele só é zero por azar.

Com $2 \cdot 10^5$ consultas, a chance de algum erro é cerca de $10^{-14}$.

**Repetições.** Aplicar o mesmo código duas vezes o apagaria. Por isso, ao percorrer a sequência, faça o XOR só na **primeira** vez que o valor aparece. O resumo de cada prefixo sai do anterior.

!!! exemplo "Exemplo: $A = 1, 2, 3, 4, 5$ e $B = 1, 2, 2, 4, 3$"

    Com códigos pequenos, só para ver a conta: 1 → `00001`, 2 → `00010`, 3 → `00100`, 4 → `01000` e 5 → `10000`.

    | Prefixo | 1 | 2 | 3 | 4 | 5 |
    |---|---|---|---|---|---|
    | $A$ | `00001` | `00011` | `00111` | `01111` | `11111` |
    | $B$ | `00001` | `00011` | `00011` | `01011` | `01111` |

    - $(2, 3)$: `00011` dos dois lados, `Yes`.
    - $(3, 3)$: `00111` e `00011`, `No`.
    - $(4, 5)$: `01111` dos dois lados, `Yes`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N}$

</div>

O tempo é o esperado para as tabelas hash.

**Sem sorteio.** Para cada $x$, os $y$ que servem formam um intervalo. Também dá para encontrá-los com dois ponteiros, porque os conjuntos só crescem.

## Código

```cpp title="Prefix Equality"
--8<-- "editoriais/problemas/abc250-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Fazer o XOR em toda aparição. O valor repetido duas vezes sumiria.

    -   Sortear códigos separados para $A$ e para $B$. O mesmo valor precisa do mesmo código.

    -   Usar `rand()`, que pode ter só 15 bits. Use `mt19937_64`.

**No guia:** [Seção 16.3](../../16-topicos-adicionais/aleatorizacao.md) (algoritmos aleatorizados e hashing de conjuntos).

**Testes:** o caso oficial, 300 casos aleatórios com todas as consultas possíveis contra a comparação dos conjuntos e dois casos com $N = Q = 2 \cdot 10^5$ (0,3 s). Sem envio ao juiz.

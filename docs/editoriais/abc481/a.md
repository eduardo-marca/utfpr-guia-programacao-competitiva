---
title: "Digits of A+B"
description: "Editorial em português de Digits of A+B, do AtCoder Beginner Contest 481."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Digits of A+B

<!-- editorial:abc481/a -->

## Enunciado resumido

Dados dois inteiros $A$ e $B$, diga quantos dígitos tem o número $A + B$.

**Limites:** $1 \le A, B \le 9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Qual é a menor soma possível? E a maior?

??? dica "Dica 2"

    A partir de que valor um número passa a ter dois dígitos?

## Solução

A soma vai de $1 + 1 = 2$ a $9 + 9 = 18$, então ela tem um ou dois dígitos. Os números de $10$ a $18$ têm dois, e os menores que $10$ têm um. Basta uma comparação: a resposta é $2$ se $A + B \ge 10$ e $1$ caso contrário.

!!! exemplo "Exemplo: os três exemplos do enunciado"

    $4 + 9 = 13$ tem $2$ dígitos, $7 + 1 = 8$ tem $1$ e $7 + 3 = 10$ tem $2$. O último é o caso de borda.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Digits of A+B"
--8<-- "editoriais/abc481/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Escrever `a + b > 10`. A soma $10$ já tem dois dígitos.

    -   Esquecer os parênteses em volta do operador `?:` ao imprimir. O `<<` tem precedência maior, e o programa nem compila.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md), sobre a leitura dos limites.

**Testes:** os 3 exemplos oficiais e as 81 entradas possíveis. Sem envio ao juiz.

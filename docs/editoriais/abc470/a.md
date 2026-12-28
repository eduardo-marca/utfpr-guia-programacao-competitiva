---
title: "Fizz"
description: "Editorial em português de Fizz, do AtCoder Beginner Contest 470."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Fizz

<!-- editorial:abc470/a -->

## Enunciado resumido

É dado um inteiro $N$. Imprima $N$ linhas. A linha $i$ deve ter a palavra `Fizz` se $i$ é múltiplo de $3$ e o próprio número $i$ caso contrário.

**Limites:** $1 \le N \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Como testar, em C++, se um número é múltiplo de $3$?

??? dica "Dica 2"

    Cada linha depende só do próprio $i$. Um laço de $1$ a $N$ resolve.

## Solução

Um número é múltiplo de $3$ exatamente quando o resto da divisão dele por $3$ é zero, o que em C++ se escreve `i % 3 == 0`. Percorremos $i$ de $1$ a $N$ e, em cada linha, escolhemos entre a palavra e o número.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $N = 4$, os restos de $1, 2, 3, 4$ por $3$ são $1, 2, 0, 1$. Só o $3$ tem resto zero, e a saída é `1`, `2`, `Fizz`, `4`, um por linha.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Fizz"
--8<-- "editoriais/abc470/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Começar o laço em $0$. O zero é múltiplo de $3$, e sairia um `Fizz` a mais.

    -   Imprimir também `Buzz` nos múltiplos de $5$, por hábito. Este enunciado só trata do $3$: na linha $5$ sai `5`.

**No guia:** [Seção 2.1](../../02-cpp-e-stl/recursos.md).

**Testes:** os 2 exemplos oficiais e todos os valores de $N$, contra uma lista marcada de três em três. Sem envio ao juiz.

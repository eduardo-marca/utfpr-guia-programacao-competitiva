---
title: "Second Half Sum"
description: "Editorial em português de Second Half Sum, do AtCoder Beginner Contest 473."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Second Half Sum

<!-- editorial:abc473/a -->

## Enunciado resumido

É dada uma sequência $A_1, \ldots, A_N$, com $N$ par. Calcule a soma dos elementos da segunda metade, isto é, de $A_{N/2+1}$ até $A_N$.

**Limites:** $2 \le N \le 100$, com $N$ par; $1 \le A_i \le 100$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Contando a partir de $1$, qual é a primeira posição que entra na soma?

??? dica "Dica 2"

    É preciso guardar a sequência, ou dá para decidir durante a leitura?

## Solução

A primeira metade tem as posições de $1$ a $N/2$. Entram na soma as posições $i$ com $i > N/2$. Basta ler os valores em ordem e somar os que satisfazem essa condição, sem guardar a sequência.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $N = 8$, a segunda metade começa na posição $5$ e soma $4 + 2 + 5 + 6 = 17$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc473/a-1.svg){ .diagrama }
    </figure>

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Second Half Sum"
--8<-- "editoriais/abc473/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Errar o começo em uma posição. Com índices a partir de $1$, a condição é `i > n / 2`. Num vetor indexado a partir de $0$, ela é `i >= n / 2`.

    -   Somar a primeira metade em vez da segunda.

**No guia:** [Seção 2.1](../../02-cpp-e-stl/recursos.md).

**Testes:** os 3 exemplos oficiais e $5000$ sequências aleatórias, contra a soma dos $N/2$ últimos elementos retirados do fim do vetor. Sem envio ao juiz.

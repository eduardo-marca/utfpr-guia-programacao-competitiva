---
title: "Odd Index Sum"
description: "Editorial em português de Odd Index Sum, do AtCoder Beginner Contest 479."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Odd Index Sum

<!-- editorial:abc479/a -->

## Enunciado resumido

É dada uma sequência $A_1, \ldots, A_N$. Imprima a soma dos termos de índice ímpar: $A_1 + A_3 + A_5 + \cdots$

**Limites:** $1 \le N \le 100$; $1 \le A_i \le 100$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que precisa ser ímpar: o valor ou a posição?

??? dica "Dica 2"

    Se o seu laço começa em $0$, quais índices correspondem às posições $1, 3, 5, \ldots$ do enunciado?

## Solução

Lemos os termos em ordem, com o índice $i$ de $1$ a $N$, e somamos $A_i$ quando $i$ é ímpar. Contar a partir de $1$ deixa o código igual ao enunciado. Quem guarda a sequência em um vetor de C++, que começa em $0$, deve somar os índices *pares* do vetor.

!!! exemplo "Exemplo: segundo exemplo do enunciado"

    $A = (2, 7, 1, 8, 2, 8)$. As posições ímpares são $1$, $3$ e $5$, com valores $2$, $1$ e $2$. A soma é $5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Odd Index Sum"
--8<-- "editoriais/abc479/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar os *valores* ímpares. No segundo exemplo, isso daria $7 + 1 = 8$.

    -   Usar índices a partir de $0$ e somar os índices ímpares do vetor. O resultado seria a soma das posições pares.

**No guia:** [Seção 2.1](../../02-cpp-e-stl/recursos.md).

**Testes:** os 3 exemplos oficiais e 2000 sequências aleatórias, contra um laço de passo 2. Sem envio ao juiz.

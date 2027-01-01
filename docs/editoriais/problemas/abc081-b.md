---
title: "Shift only"
description: "Editorial em português de Shift only, do AtCoder Beginner Contest 81, problema B."
problema: https://atcoder.jp/contests/abc081/tasks/abc081_b
---

# Shift only

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ inteiros positivos em um quadro. Enquanto **todos** forem pares, uma operação divide todos por 2. Quantas operações dá para fazer, no máximo?

**Limites:** $1 \le N \le 200$ e $1 \le A_i \le 10^9$. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Simule com poucos números. Quem faz o processo parar?

??? dica "Dica 2"

    Quantas vezes o número 40 pode ser dividido por 2 antes de ficar ímpar?

## Solução

**Quem manda é o primeiro a ficar ímpar.** Cada número aguenta uma certa quantidade de divisões por 2. O número 12, por exemplo, aguenta duas: $12 \to 6 \to 3$. O processo para assim que **algum** número fica ímpar. Então a resposta é a **menor** dessas quantidades.

!!! exemplo "Exemplo: o primeiro caso oficial, com 8, 12 e 40"

    | Número | Divisões | Quantidade |
    |---:|---|---:|
    | 8 | $8 \to 4 \to 2 \to 1$ | 3 |
    | 12 | $12 \to 6 \to 3$ | 2 |
    | 40 | $40 \to 20 \to 10 \to 5$ | 3 |

    O menor valor é 2, e a resposta é 2.

**Simular também serve.** Cada operação divide tudo por 2, e $2^{30} > 10^9$, então há no máximo 29 operações. Com 200 números, são poucos milhares de passos. Nos dois casos, o importante é perceber que dividir por 2 encolhe os números muito depressa.

**Em bits.** Dividir por 2 apaga o último bit do número, e a quantidade de divisões é o número de zeros no fim da escrita em binário.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log A}$

**Memória:** $\bigO{1}$

</div>

$A$ é o maior número.

## Código

```cpp title="Shift only"
--8<-- "editoriais/problemas/abc081-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Continuar dividindo depois que um dos números ficou ímpar.

    -   Responder o maior valor em vez do menor.

    -   Usar `while (x % 2 == 0)` com $x = 0$: o laço nunca termina. Aqui os números são positivos.

**No guia:** [Seção 2.7](../../02-cpp-e-stl/bits.md) (funções de bits) e [Seção 3.1](../../03-tecnicas-fundamentais/complexidade.md) (análise de complexidade).

**Testes:** os 3 casos oficiais, 300 casos aleatórios contra a simulação e o maior número de operações possível, 29. Sem envio ao juiz.

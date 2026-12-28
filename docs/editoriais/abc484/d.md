---
title: "Move One Card Left"
description: "Editorial em português de Move One Card Left, do AtCoder Beginner Contest 484."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Move One Card Left

<!-- editorial:abc484/d -->

## Enunciado resumido

É dada uma lista $A$ de $N$ inteiros. Você faz *exatamente uma* operação: retira um elemento e o insere na mesma posição ou em alguma posição mais à esquerda. Conte quantas listas diferentes podem resultar. Duas operações que produzem a mesma lista contam uma vez só.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $1 \le A_i \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se todos os valores fossem diferentes, quantas listas haveria?

??? dica "Dica 2"

    Resolva antes o problema C. Dada uma lista obtida, compare-a com $A$: o que a primeira e a última diferença dizem sobre o movimento?

??? dica "Dica 3"

    Conte pares $(l, r)$ em que levar $A_r$ até $l$ muda *de fato* as posições $l$ e $r$.

## Solução

**De onde vêm as repetições.** Levar $A_r$ para a posição $l < r$ gira o trecho de $l$ a $r$: a posição $l$ recebe $A_r$, e cada posição $k$ de $l + 1$ a $r$ recebe $A_{k-1}$. Se há valores iguais, pares $(l, r)$ diferentes podem dar a mesma lista. Em $(1, 1, 2)$, por exemplo, levar o segundo $1$ para o começo não muda nada.

**Uma descrição única.** Tome uma lista obtida $B \ne A$ e sejam $l$ e $r$ a primeira e a última posição em que ela difere de $A$. Pelo argumento do problema C, levar $A_r$ até $l$ produz $B$. Assim, cada lista diferente de $A$ corresponde a um par $(l, r)$, e só a um. Falta saber quais pares aparecem. São aqueles em que as duas pontas mudam:

-   a posição $l$ recebe $A_r$, então precisamos de $A_l \ne A_r$;

-   a posição $r$ recebe $A_{r-1}$, então precisamos de $A_{r-1} \ne A_r$.

A resposta é o número desses pares mais $1$, pela própria lista $A$, que sempre pode ser obtida.

**Contar os pares.** Fixe $r$. Se $A_{r-1} = A_r$, ele não contribui. Senão, contribui com o número de posições $l < r$ em que $A_l \ne A_r$, que é $(r - 1)$ menos a quantidade de vezes que o valor $A_r$ já apareceu. Um vetor de frequências, atualizado da esquerda para a direita, dá esse número na hora.

**Por que a ideia ingênua falha.** Gerar todas as listas e guardá-las num conjunto exigiria até $2 \cdot 10^{10}$ listas de $2 \cdot 10^5$ elementos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $A = (1, 4, 1, 4, 2, 1)$, nenhum elemento é igual ao vizinho da esquerda:

    | $r$ | $A_r$ | Posições antes | Iguais a $A_r$ | Contribuição |
    |---|---|---|---|---|
    | 2 | 4 | 1 | 0 | 1 |
    | 3 | 1 | 2 | 1 | 1 |
    | 4 | 4 | 3 | 1 | 2 |
    | 5 | 2 | 4 | 0 | 4 |
    | 6 | 1 | 5 | 2 | 3 |

    A soma é $11$ e, com a lista original, a resposta é $12$. No segundo exemplo, todos os elementos são iguais, nenhum $r$ contribui, e a resposta é $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Move One Card Left"
--8<-- "editoriais/abc484/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o $+1$ da lista original, que é obtida ao devolver um elemento ao seu lugar.

    -   Conferir só $A_l \ne A_r$. Em $(1, 2, 2)$, os pares $(1, 2)$ e $(1, 3)$ geram a mesma lista, $(2, 1, 2)$, e ela seria contada duas vezes.

    -   Guardar a resposta em `int`. Com valores todos diferentes, ela é $1 + N(N-1)/2$, quase $2 \cdot 10^{10}$.

**No guia:** [Seção 11.1](../../11-combinatoria-e-probabilidade/principios.md), sobre os princípios de contagem.

**Testes:** os 3 exemplos oficiais, todas as listas com $N \le 6$ e valores até $\min(N, 4)$ contra o conjunto das listas obtidas e um caso com $N = 2 \cdot 10^5$ valores diferentes. Sem envio ao juiz.

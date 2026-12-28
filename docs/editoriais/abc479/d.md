---
title: "Back and Forth Distance"
description: "Editorial em português de Back and Forth Distance, do AtCoder Beginner Contest 479."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Back and Forth Distance

<!-- editorial:abc479/d -->

## Enunciado resumido

Há $N$ casas em fila, numeradas de $1$ a $N$ da esquerda para a direita. A partir da casa $i$, podemos ir para qualquer casa à esquerda, com custo $L_i$, ou para qualquer casa à direita, com custo $R_i$. O custo só depende da casa de saída e do sentido. Responda a $Q$ consultas: dados $s$ e $t$, com $s \ne t$, qual é o menor custo para ir de $s$ até $t$?

**Limites:** $2 \le N \le 3 \cdot 10^5$; $1 \le Q \le 3 \cdot 10^5$; $1 \le L_i, R_i \le 10^9$. A entrada traz $L_2, \ldots, L_N$ e $R_1, \ldots, R_{N-1}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Suponha $s < t$. Se o primeiro movimento é para a direita, vale a pena parar antes de $t$?

??? dica "Dica 2"

    Se o primeiro movimento é para a esquerda, em algum momento será preciso voltar para a direita. Quais casas podem ser o ponto de volta?

??? dica "Dica 3"

    Com isso, só sobram caminhos de um ou dois movimentos. O que precisamos pré-calcular para achar o melhor deles em tempo constante?

## Solução

Vamos resolver o caso $s < t$. O outro é o espelho deste.

**Caso 1: o primeiro movimento é para a direita.** Ele custa $R_s$ e pode ir a qualquer casa à direita, inclusive a $t$. Ir direto já termina o caminho, então o melhor custo deste caso é $R_s$.

**Caso 2: o primeiro movimento é para a esquerda.** Ele custa $L_s$. Depois dele estamos à esquerda de $s$, e o destino está à direita. Logo, haverá um movimento para a direita. Considere o primeiro deles, que sai de alguma casa $k$. Até ali só andamos para a esquerda, então $k < s$. O caminho custa pelo menos $L_s + R_k$. E esse valor é possível: basta ir de $s$ direto para $k$, e de $k$ direto para $t$. O melhor custo deste caso é

$$
L_s + \min_{k < s} R_k.
$$

A resposta para $s < t$ é o menor dos dois casos:

$$
\min\Bigl(R_s,\; L_s + \min_{k < s} R_k\Bigr).
$$

Para $s > t$, trocando os sentidos:

$$
\min\Bigl(L_s,\; R_s + \min_{k > s} L_k\Bigr).
$$

O destino $t$ só importa para decidir o sentido. Os mínimos vêm de um mínimo de prefixo de $R$ e de um mínimo de sufixo de $L$, calculados uma única vez.

**Por que a ideia ingênua falha.** Há um arco entre cada par de casas, nos dois sentidos, cerca de $9 \cdot 10^{10}$ no total. Não dá nem para montar o grafo, e ainda seria preciso um Dijkstra para cada origem.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | casa $i$ | 1 | 2 | 3 | 4 | 5 |
    |---|---|---|---|---|---|
    | $L_i$ | — | 5 | 6 | 2 | 9 |
    | $R_i$ | 3 | 1 | 3 | 8 | — |
    | menor $R$ antes de $i$ | — | 3 | 1 | 1 | 1 |
    | menor $L$ depois de $i$ | 2 | 2 | 2 | 9 | — |

    -   De $2$ para $1$: direto custa $L_2 = 5$. Avançar e voltar custa $R_2 + 2 = 3$, passando pela casa $4$. A resposta é $3$.

    -   De $2$ para $4$: direto custa $R_2 = 1$. Recuar e avançar custa $L_2 + 3 = 8$. A resposta é $1$.

    -   De $3$ para $2$: direto custa $L_3 = 6$. Avançar e voltar custa $R_3 + 2 = 5$. A resposta é $5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Back and Forth Distance"
--8<-- "editoriais/abc479/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Responder só com o movimento direto. A consulta de $2$ para $1$ do exemplo mostra que ir na direção contrária pode ser melhor.

    -   Limitar o ponto de volta às casas entre $s$ e $t$. No caso $s > t$, a volta sai de uma casa à direita de $s$, fora desse trecho.

    -   Errar a leitura. A lista de $L$ começa em $L_2$, e a de $R$ termina em $R_{N-1}$.

    -   Usar os movimentos que não existem, $L_1$ e $R_N$. No código eles valem um infinito, e os testes `s > 1` e `s < n` evitam somar com ele.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md), trocando a soma pelo mínimo. A definição de menor caminho está em [Seção 7.5](../../07-grafos/menor-caminho.md).

**Testes:** o exemplo oficial e 5000 casos com $N \le 8$, com todos os pares $(s, t)$, contra o algoritmo de Floyd-Warshall. Sem envio ao juiz.

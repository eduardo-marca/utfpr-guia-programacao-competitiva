---
title: "Min-First Search"
description: "Editorial em português de Min-First Search, do AtCoder Beginner Contest 478."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Min-First Search

<!-- editorial:abc478/f -->

## Enunciado resumido

Uma busca percorre uma árvore com vértices de $1$ a $N$ a partir do vértice $1$. Ela mantém um conjunto $S$, que começa com $\{1\}$. A cada passo, retira de $S$ o *menor* vértice, anota-o no fim de uma lista e coloca em $S$ os vizinhos dele que ainda não foram anotados. A lista final é uma permutação dos vértices.

É dada uma permutação $Q$, com $Q_1 = 1$. Conte, módulo $998244353$, em quantas árvores a busca produz exatamente $Q$. Duas árvores são diferentes quando têm conjuntos de arestas diferentes.

**Limites:** $1 \le N \le 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Pendure a árvore pelo vértice $1$. Quando um vértice entra em $S$? Descrever a árvore é o mesmo que escolher o pai de cada vértice.

??? dica "Dica 2"

    Suponha que $Q_k$ saiu antes de $Q_j$, mas $Q_k > Q_j$. O que isso diz sobre o pai de $Q_j$?

??? dica "Dica 3"

    Para cada $j$, as posições possíveis do pai formam um intervalo. A escolha de um vértice atrapalha a dos outros?

## Solução

**Contar pais.** Com a raiz no vértice $1$, cada vértice entra em $S$ no momento em que o pai dele sai. Uma árvore fica determinada pelo pai de cada um dos outros $N - 1$ vértices. Vamos ver quais pais $Q_j$ pode ter para que a busca produza $Q$.

**As duas condições sobre o pai.** Seja $i$ a posição do pai de $Q_j$ na permutação.

-   O pai sai antes do filho, então $i < j$.

-   Seja $k < j$ uma posição com $Q_k > Q_j$. No passo $k$, a busca escolheu $Q_k$, que não é o menor dos dois. Logo, $Q_j$ ainda não estava em $S$, e o pai dele não tinha saído: $i \ge k$.

A segunda condição precisa valer para todo $k$ desse tipo, e o mais exigente é o último. Seja $m_j$ a posição do *maior anterior* de $j$, isto é, a maior posição $k < j$ com $Q_k > Q_j$. Se não há nenhuma, tomamos $m_j = 1$. O pai precisa estar em

$$
m_j \le i \le j - 1,
$$

o que dá $j - m_j$ opções. O próprio $Q_{m_j}$ é uma delas: ao sair, ele libera $Q_j$, que é menor.

**As condições bastam.** Suponha que todos os pais respeitam os intervalos e que os primeiros $k - 1$ passos da busca deram $Q_1, \ldots, Q_{k-1}$. No passo $k$, o vértice $Q_k$ está em $S$, porque o pai dele já saiu. Qualquer vértice menor que ainda não saiu tem o pai na posição $k$ ou depois, então não está em $S$. Portanto, a busca escolhe $Q_k$.

**A resposta.** O intervalo de cada $j$ depende só de $Q$, e não dos pais dos outros vértices. As escolhas são independentes, e a resposta é

$$
\prod_{j=2}^{N} (j - m_j) \bmod 998244353.
$$

**Calcular $m_j$.** Guardamos numa pilha as posições que ainda podem ser o maior anterior de alguém. Ao chegar em $j$, retiramos do topo as posições com valor menor que $Q_j$: para quem vem depois, $Q_j$ é maior e está mais perto. O topo que sobra é $m_j$. Cada posição entra e sai no máximo uma vez, e o total é linear.

**Por que a ideia ingênua falha.** Há $N^{N-2}$ árvores. Já com $N = 10$ são $10^8$. Procurar $m_j$ andando para trás a partir de cada $j$ também não serve: numa permutação crescente, são cerca de $2 \cdot 10^{10}$ passos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $Q = (1, 3, 4, 2, 5)$:

    | $j$ | $Q_j$ | $m_j$ | Pais possíveis | Opções |
    |---|---|---|---|---|
    | 2 | 3 | 1 (não há maior) | 1 | 1 |
    | 3 | 4 | 1 (não há maior) | 1, 3 | 2 |
    | 4 | 2 | 3 ($Q_3 = 4$) | 4 | 1 |
    | 5 | 5 | 1 (não há maior) | 1, 3, 4, 2 | 4 |

    O produto é $1 \cdot 2 \cdot 1 \cdot 4 = 8$. O vértice $2$ só pode ser filho do $4$: se já estivesse em $S$ quando o $4$ saiu, teria saído antes dele.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Min-First Search"
--8<-- "editoriais/abc478/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $m_j = 0$ quando não há maior anterior. O pai mais antigo possível é a raiz, na posição $1$, e o fator é $j - 1$.

    -   Tomar o *menor* anterior, ou o primeiro valor maior da permutação, em vez do último.

    -   Comparar posições com valores. O fator é uma diferença de posições, e a comparação que esvazia a pilha é entre os valores de $Q$.

    -   Multiplicar em `int`: o produto parcial chega a $998244352 \cdot (2 \cdot 10^5)$ antes do módulo.

**No guia:** [Seção 5.1](../../05-estruturas-de-dados/monotonica.md), sobre a pilha monotônica, e [Seção 11.1](../../11-combinatoria-e-probabilidade/principios.md), sobre o princípio multiplicativo.

**Testes:** os 3 exemplos oficiais; para $N \le 7$, a busca foi executada em todas as árvores, e a contagem de cada permutação foi comparada com a solução; e 2 casos com $N = 2 \cdot 10^5$ de resposta conhecida. Sem envio ao juiz.

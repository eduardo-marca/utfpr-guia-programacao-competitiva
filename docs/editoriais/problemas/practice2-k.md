---
title: "Range Affine Range Sum"
description: "Editorial em português de Range Affine Range Sum, do AtCoder Library Practice Contest, problema K."
problema: https://atcoder.jp/contests/practice2/tasks/practice2_k
---

# Range Affine Range Sum

<!-- editorial:problema -->

## Enunciado resumido

Dado um vetor, processe $Q$ operações: trocar cada $a_i$ de um trecho $[l, r)$ por $b \cdot a_i + c$ ou calcular a soma de um trecho, módulo 998244353.

**Limites:** $1 \le N, Q \le 5 \cdot 10^5$, $0 \le a_i, c < 998244353$ e $1 \le b < 998244353$. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se você sabe a soma de um trecho e o tamanho dele, qual é a soma depois de aplicar $b \cdot x + c$ em todos?

??? dica "Dica 2"

    Aplicar duas operações seguidas é o mesmo que aplicar uma só. Qual?

??? dica "Dica 3"

    A ordem das duas importa?

## Solução

**Por que atualizar um por um falha.** Cada operação pode mexer em $5 \cdot 10^5$ elementos. Precisamos atualizar blocos inteiros de uma vez.

**O que acontece com a soma.** Se um trecho tem $t$ elementos e soma $s$, depois da operação a soma é

$$\sum (b \cdot a_i + c) = b \cdot s + c \cdot t$$

Basta a soma e o tamanho. É o que permite usar *segment tree* com propagação preguiçosa.

**A marca.** Cada nó guarda o par $(b, c)$ que ainda falta aplicar nos filhos. Sem nada pendente, a marca é $(1, 0)$, já que $1 \cdot x + 0 = x$.

**Duas marcas seguidas.** Suponha que o nó já tenha $(b_1, c_1)$ pendente e chegue $(b_2, c_2)$. A antiga foi pedida antes, então é aplicada primeiro:

$$b_2 (b_1 x + c_1) + c_2 = (b_1 b_2)\, x + (b_2 c_1 + c_2)$$

A nova marca é $(b_1 b_2,\ b_2 c_1 + c_2)$. A ordem importa: multiplicar por 2 e somar 3 não é o mesmo que somar 3 e multiplicar por 2.

!!! exemplo "Exemplo: o vetor 1, 2, 3, 4, 5"

    | Operação | Vetor | Resposta |
    |---|---|---:|
    | soma de [0, 5) | 1, 2, 3, 4, 5 | 15 |
    | [2, 4): $100x + 101$ | 1, 2, 401, 501, 5 | |
    | soma de [0, 3) | | 404 |
    | [1, 3): $102x + 103$ | 1, 307, 41005, 501, 5 | |
    | soma de [2, 5) | | 41511 |

    Na primeira mudança, a soma do trecho era 7. A fórmula dá $100 \cdot 7 + 101 \cdot 2 = 902$, que é $401 + 501$.

    O 3 recebeu as duas mudanças. Juntas, são $10200x + (102 \cdot 101 + 103) = 10200x + 10405$, e $10200 \cdot 3 + 10405 = 41005$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log N}$

**Memória:** $\bigO{N}$

</div>

Soma em trecho é o caso $b = 1$. Atribuição seria $b = 0$, que esta mesma árvore aceita.

## Código

```cpp title="Range Affine Range Sum"
--8<-- "editoriais/problemas/practice2-k.cpp"
```

!!! cuidado "Erros comuns"

    -   Juntar as marcas na ordem trocada.

    -   Somar $c$ sem multiplicar pelo tamanho do trecho.

    -   Começar a marca com $b = 0$. Os filhos seriam zerados na primeira descida.

    -   Ler sem acelerar a entrada. São até 3 milhões de números.

**No guia:** [Seção 5.7](../../05-estruturas-de-dados/segtree-adaptar.md#a-receita-com-lazy) (escolher o nó e a marca).

**Testes:** o caso oficial, 300 sequências aleatórias contra a conta direta e um caso com $N = Q = 5 \cdot 10^5$ (0,7 s). Sem envio ao juiz.

---
title: "Coefficient Stair"
description: "Editorial em português de Coefficient Stair, do AtCoder Beginner Contest 473."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Coefficient Stair

<!-- editorial:abc473/d -->

## Enunciado resumido

Dados $N$ e $K$, imprima, em ordem lexicográfica crescente, todas as sequências de inteiros não negativos $(A_1, \ldots, A_N)$ com

$$
1 \cdot A_1 + 2 \cdot A_2 + \cdots + N \cdot A_N = K.
$$

**Limites:** $1 \le N \le 10$; $1 \le K \le 2 \cdot 10^5$. A entrada garante que há no máximo $3 \cdot 10^5$ sequências.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escolha $A_1$, depois $A_2$, e assim por diante. Em que ordem testar os valores para que a saída já saia ordenada?

??? dica "Dica 2"

    Quanto ainda falta para $K$ depois de cada escolha? Isso limita o próximo valor.

??? dica "Dica 3"

    O último elemento precisa ser testado? Quantas vezes a busca chega até ele sem conseguir completar a soma?

## Solução

**A busca.** Uma função recursiva escolhe os elementos da esquerda para a direita e carrega o *resto*, isto é, quanto ainda falta para a soma chegar a $K$. Na posição $i$, testamos $A_i = 0, 1, 2, \ldots$ enquanto $i \cdot A_i$ não passa do resto.

**A ordem sai de graça.** Duas sequências diferentes se separam na primeira posição em que diferem. Como nela o menor valor é testado antes, todas as sequências com esse valor são impressas antes das outras. Não é preciso ordenar nada.

**O último elemento é forçado.** Na posição $N$, só serve $A_N = \text{resto} / N$, e só se a divisão for exata. Não há laço.

**A busca é rápida?** Ela pode chegar à posição $N$ e descobrir que a divisão não é exata. Falta ver se isso acontece demais. Seja $P(s)$ a quantidade de sequências de tamanho $N$ com soma $s$, e seja $q = P(K)$ a quantidade de linhas da saída.

-   Cada chegada à posição $N$ tem um resto $R$. Se $r$ é o resto da divisão de $R$ por $N$, então $A_N = (R - r)/N$ completa uma sequência de soma $K - r$. Escolhas diferentes dão sequências diferentes. Logo, as chegadas são no máximo

    $$
    P(K) + P(K-1) + \cdots + P(K-N+1),
    $$

    em que $P$ de um número negativo é $0$.

-   $P(s) \le P(s + 1)$: somar $1$ em $A_1$ leva cada sequência de soma $s$ a uma sequência diferente de soma $s + 1$.

Cada parcela é no máximo $q$, e a busca chega à última posição no máximo $N q \le 3 \cdot 10^6$ vezes. As posições anteriores não são visitadas mais vezes do que isso, porque toda escolha parcial pode continuar com zeros até a posição $N$. São, no total, no máximo $N^2 q$ chamadas. Na prática são bem menos: no pior caso com $N = 10$, que é $K = 64$, há $1\,931\,266$ chegadas para $296\,320$ linhas.

**Por que a ideia ingênua falha.** Dez laços encaixados, cada um de $0$ a $K/i$, sem descontar o que já foi usado, testam cerca de $5{,}8 \cdot 10^{11}$ sequências com $N = 10$ e $K = 64$. Descontar o resto é o que mantém a busca perto do tamanho da saída.

!!! exemplo "Exemplo: primeiro exemplo do enunciado, com $A_1 = 0$"

    Com $N = 3$ e $K = 8$, depois de $A_1 = 0$ ainda faltam $8$. Testamos $A_2$:

    | $A_2$ | resto | divisível por $3$? | sequência |
    |---|---|---|---|
    | 0 | 8 | não | — |
    | 1 | 6 | sim | $(0, 1, 2)$ |
    | 2 | 4 | não | — |
    | 3 | 2 | não | — |
    | 4 | 0 | sim | $(0, 4, 0)$ |

    São as duas primeiras linhas da saída. Depois a busca segue com $A_1 = 1$, em que faltam $7$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2 q}$

**Memória:** $\bigO{N q}$

</div>

Aqui, $q$ é a quantidade de sequências impressas. A memória é a do texto de saída, que o código junta para imprimir de uma vez.

## Código

```cpp title="Coefficient Stair"
--8<-- "editoriais/abc473/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Fazer um laço também para $A_N$. Cada chegada à última posição passaria a custar até $K/N$ passos.

    -   Escolher os elementos de $A_N$ para $A_1$. A busca funciona, mas a saída não fica em ordem lexicográfica.

    -   Imprimir com `endl`. São até $3 \cdot 10^5$ linhas, e esvaziar o buffer em cada uma é lento.

    -   Desistir da busca por causa do $K$ grande. Com $K = 2 \cdot 10^5$, a garantia sobre a saída só permite $N \le 2$.

**No guia:** [Seção 4.2](../../04-paradigmas/backtracking.md).

**Testes:** os 3 exemplos oficiais; todos os casos com $N \le 3$ e $K \le 25$ e com $N \le 5$ e $K \le 9$, contra todas as sequências com elementos de $0$ a $K$; e, para cada $N$, o maior $K$ permitido, com a quantidade de linhas conferida por uma DP. O mais lento levou menos de $0{,}1$ s. Sem envio ao juiz.

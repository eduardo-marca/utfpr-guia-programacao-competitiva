---
title: "Min-Max Swap"
description: "Editorial em português de Min-Max Swap, do AtCoder Beginner Contest 476."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Min-Max Swap

<!-- editorial:abc476/e -->

## Enunciado resumido

É dada uma permutação $P$ de $1, \ldots, N$ e $M$ operações. A operação $(L_i, R_i)$ olha o trecho $P_{L_i}, \ldots, P_{R_i}$ e troca de lugar o menor e o maior elemento dele. As operações são feitas em ordem, cada uma sobre o resultado da anterior. Imprima a permutação final.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le M \le 2 \cdot 10^5$; $1 \le L_i < R_i \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas posições de $P$ mudam em cada operação?

??? dica "Dica 2"

    Que estrutura responde ao mínimo e ao máximo de um trecho e aceita alterações?

??? dica "Dica 3"

    A estrutura devolve os *valores* mínimo e máximo, mas a troca precisa das *posições*. O que ajuda o fato de $P$ ser uma permutação?

## Solução

**Observação 1: cada operação muda pouco.** Só duas posições de $P$ são alteradas. O trabalho está em encontrá-las, não em trocá-las.

**Observação 2: consulta em trecho e alteração em um ponto.** Uma *segment tree* que guarda em cada nó o menor e o maior valor do trecho faz as duas coisas em $\bigO{\log N}$. Uma *sparse table* não serve, porque ela não aceita alterações.

**Observação 3: do valor para a posição.** Em uma permutação, cada valor aparece uma única vez. Mantemos o vetor $\mathit{pos}$, em que $\mathit{pos}[v]$ é a posição atual do valor $v$. Com o menor valor $\mathit{mn}$ e o maior $\mathit{mx}$, as posições são $i = \mathit{pos}[\mathit{mn}]$ e $j = \mathit{pos}[\mathit{mx}]$.

Cada operação faz, então:

1.  uma consulta em $[L, R]$, que dá $\mathit{mn}$ e $\mathit{mx}$;

2.  a troca de $P_i$ com $P_j$ e de $\mathit{pos}[\mathit{mn}]$ com $\mathit{pos}[\mathit{mx}]$;

3.  duas alterações na árvore, nas posições $i$ e $j$.

Como estamos apenas simulando o enunciado, não há mais nada a provar.

**Por que a ideia ingênua falha.** Percorrer o trecho em cada operação custa até $N \cdot M = 4 \cdot 10^{10}$ passos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | operação | $P$ antes | $\mathit{mn}$ (posição) | $\mathit{mx}$ (posição) | $P$ depois |
    |---|---|---|---|---|
    | $[1, 3]$ | $3, 1, 4, 2, 5$ | 1 (2) | 4 (3) | $3, 4, 1, 2, 5$ |
    | $[1, 5]$ | $3, 4, 1, 2, 5$ | 1 (3) | 5 (5) | $3, 4, 5, 2, 1$ |
    | $[1, 4]$ | $3, 4, 5, 2, 1$ | 2 (4) | 5 (3) | $3, 4, 2, 5, 1$ |

    Na última operação, o valor $1$ está na posição $5$, fora do trecho, e o menor é $2$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Min-Max Swap"
--8<-- "editoriais/abc476/e.cpp"
```

A árvore é a versão iterativa: as folhas ficam nas posições de $N$ a $2N - 1$, e o pai do nó $x$ é $\floor{x/2}$. Ela funciona para qualquer $N$, sem completar até uma potência de $2$, porque o mínimo e o máximo não dependem da ordem em que os trechos são juntados.

!!! cuidado "Erros comuns"

    -   Atualizar $P$ e a árvore, mas esquecer o vetor $\mathit{pos}$. As operações seguintes trocam posições erradas.

    -   Guardar as posições $i$ e $j$ só depois de alterar $\mathit{pos}$. Leia as duas antes da troca.

    -   Misturar os índices. A entrada usa $[L, R]$ a partir de $1$, e a função do código usa $[l, r)$ a partir de $0$. Por isso a chamada é `consulta(l - 1, r)`.

    -   Tentar fazer as operações fora de ordem ou agrupá-las. Cada troca pode mudar o mínimo e o máximo das próximas.

**No guia:** [Seção 5.5](../../05-estruturas-de-dados/segtree.md). A comparação com a tabela que não aceita alterações está na [Seção 5.3](../../05-estruturas-de-dados/sparse-table.md).

**Testes:** os 2 exemplos oficiais, todas as permutações com $N \le 6$ e operações aleatórias, 3000 casos aleatórios com $N \le 50$ contra a simulação direta e 2 casos com $N = 2 \cdot 10^5$. Com $N = M = 2 \cdot 10^5$ aleatórios, o tempo ficou perto de $0{,}15$ s. Sem envio ao juiz.

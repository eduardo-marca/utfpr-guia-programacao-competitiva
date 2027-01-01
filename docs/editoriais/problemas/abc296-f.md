---
title: "Simultaneous Swap"
description: "Editorial em português de Simultaneous Swap, do AtCoder Beginner Contest 296, problema F."
problema: https://atcoder.jp/contests/abc296/tasks/abc296_f
---

# Simultaneous Swap

<!-- editorial:problema -->

## Enunciado resumido

São dadas duas sequências $A$ e $B$ de tamanho $N$. Em cada operação, escolha três posições diferentes $i$, $j$ e $k$, troque $A_i$ com $A_j$ e troque $B_i$ com $B_k$. É possível deixar $A$ igual a $B$?

**Limites:** $3 \le N \le 2 \cdot 10^5$ e $1 \le A_i, B_i \le N$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que precisa valer sobre os valores de $A$ e de $B$, qualquer que seja a ordem?

??? dica "Dica 2"

    Se todos os valores são diferentes, cada operação faz uma troca em cada sequência. O que isso diz sobre a paridade das trocas?

??? dica "Dica 3"

    E se há dois valores iguais? O que acontece ao trocar um pelo outro?

## Solução

**Primeiro requisito.** As trocas não mudam quais valores existem. Se $A$ e $B$ ordenadas são diferentes, a resposta é `No`.

**Valores todos diferentes.** Olhe quantas trocas são necessárias para levar $A$ até $B$. O número pode variar, mas a **paridade** dele não: uma ordem é sempre alcançada com um número par de trocas, ou sempre com um número ímpar.

Cada operação faz uma troca em $A$ e outra em $B$. São duas trocas no total, e a paridade da diferença entre elas não muda. No fim, a diferença é zero trocas, que é par. Então, se $A$ e $B$ diferem por um número ímpar, é impossível.

**E se é par, sempre dá?** Sim. Faça duas operações: $(i, j, k)$ e depois $(k, j, i)$.

- Em $B$, as duas trocam $i$ com $k$, e nada muda no final.
- Em $A$, troca-se $i$ com $j$ e depois $k$ com $j$. Três elementos giram entre si, e os outros ficam no lugar.

Girar três elementos quaisquer basta para fazer toda reordenação par.

**Com valores repetidos.** Se há dois iguais, trocá-los entre si não muda a sequência, mas conta como uma troca. Isso conserta a paridade quando ela é ímpar. A resposta é sempre `Yes`.

**Calcular a paridade.** Ligue cada posição $j$ à posição em que o valor $B_j$ está em $A$. Isso forma ciclos, e um ciclo de tamanho $t$ se resolve com $t - 1$ trocas. Some e veja se é par.

!!! exemplo "Exemplo: $A = 1, 2, \dots, 8$ e $B = 7, 8, 5, 6, 4, 3, 1, 2$"

    | Ciclo | Tamanho | Trocas |
    |---|---:|---:|
    | 1 → 7 → 1 | 2 | 1 |
    | 2 → 8 → 2 | 2 | 1 |
    | 3 → 5 → 4 → 6 → 3 | 4 | 3 |

    São 5 trocas, um número ímpar: `No`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

O $\log N$ é da ordenação. A paridade também pode sair do número de inversões, contado com uma Fenwick tree.

## Código

```cpp title="Simultaneous Swap"
--8<-- "editoriais/problemas/abc296-f.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular a paridade mesmo com repetidos. Com eles, a resposta já é `Yes`.

    -   Tentar simular as operações.

    -   Testar só se os conjuntos são iguais, sem contar quantas vezes cada valor aparece.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md) (problemas ad hoc e invariantes).

**Testes:** os 4 casos oficiais, 300 casos com $N$ de 3 a 5 contra a busca de todos os estados possíveis (190 com resposta `Yes`) e três casos com $N = 2 \cdot 10^5$. Sem envio ao juiz.

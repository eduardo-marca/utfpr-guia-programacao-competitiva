---
title: "Number of Substrings"
description: "Editorial em português de Number of Substrings, do AtCoder Library Practice Contest, problema I."
problema: https://atcoder.jp/contests/practice2/tasks/practice2_i
---

# Number of Substrings

<!-- editorial:problema -->

## Enunciado resumido

Dado um texto com $N$ letras minúsculas, conte os trechos contínuos **diferentes** que ele tem. Um trecho que aparece várias vezes conta uma só.

**Limites:** $1 \le N \le 5 \cdot 10^5$. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Todo trecho é o começo de algum sufixo. Quantos começos tem um sufixo com $t$ letras?

??? dica "Dica 2"

    Coloque os sufixos em ordem alfabética. Onde estão os trechos repetidos?

??? dica "Dica 3"

    Se dois sufixos vizinhos nessa ordem têm as 3 primeiras letras iguais, quantos trechos do segundo já apareceram?

## Solução

**Por que guardar os trechos falha.** São cerca de $1{,}25 \cdot 10^{11}$ trechos.

**Sufixos.** Um trecho que começa na posição $i$ é um começo do sufixo que vai de $i$ até o fim. Somando os começos de todos os sufixos, são $N(N+1)/2$, com repetições.

**Ordem alfabética.** Com os sufixos ordenados, todos os que começam com um mesmo trecho ficam juntos. Conte cada trecho só na primeira vez. Os começos de um sufixo que já apareceram são exatamente os que ele tem em comum com o sufixo **anterior** na ordem. Se os dois têm $h$ letras iguais no começo, são $h$ trechos repetidos:

$$
\text{resposta} = \frac{N(N+1)}{2} - \sum h.
$$

!!! exemplo "Exemplo: o texto `ababa`"

    | Sufixo, em ordem | Em comum com o anterior | Trechos novos |
    |---|---:|---:|
    | `a` | 0 | 1 |
    | `aba` | 1 | 2 |
    | `ababa` | 3 | 2 |
    | `ba` | 0 | 2 |
    | `baba` | 2 | 2 |

    São $15 - 6 = 9$ trechos diferentes.

**As duas ferramentas.** O *suffix array* ordena os sufixos em $\bigO{N \log N}$, comparando por blocos que dobram de tamanho. O algoritmo de Kasai calcula os valores $h$ em $\bigO{N}$. O código é o mesmo do editorial de [Distinct Substrings](cses-2105.md), que explica os dois com mais detalhes. Aqui o texto é 5 vezes maior, e o tempo limite também.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

Um autômato de sufixos também resolve, em $\bigO{N}$.

## Código

```cpp title="Number of Substrings"
--8<-- "editoriais/problemas/practice2-i.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int` na resposta, que passa de $10^{11}$.

    -   Ordenar os sufixos com `sort` e comparação direta. Em um texto só com `a`, cada comparação olha até $N$ letras.

    -   Guardar os trechos em um `set`, mesmo com *hash*. São muitos.

**No guia:** [Seção 14.7](../../14-strings/suffix-array.md) (*suffix array* e LCP) e [Seção 14.8](../../14-strings/suffix-automaton.md) (autômato de sufixos).

**Testes:** os 4 casos oficiais, 900 textos aleatórios com até 25 letras contra o conjunto de todos os trechos e 5 textos com $N = 5 \cdot 10^5$, entre eles um só com `a` e um texto de Fibonacci (0,19 s). Sem envio ao juiz.

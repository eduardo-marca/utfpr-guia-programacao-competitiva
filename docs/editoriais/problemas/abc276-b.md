---
title: "Adjacency List"
description: "Editorial em português de Adjacency List, do AtCoder Beginner Contest 276, problema B."
problema: https://atcoder.jp/contests/abc276/tasks/abc276_b
---

# Adjacency List

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ cidades e $M$ estradas, sem repetição. Para cada cidade, imprima quantas cidades são vizinhas dela e quais são, em ordem crescente.

**Limites:** $2 \le N \le 10^5$, $1 \le M \le 10^5$ e $1 \le A_i < B_i \le N$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma tabela $N \times N$ de sim e não cabe na memória?

??? dica "Dica 2"

    Somando todas as cidades, quantos vizinhos há no total?

## Solução

**Por que a matriz falha.** Uma matriz de adjacência teria $10^{10}$ posições. Mas são só $10^5$ estradas, e cada uma cria dois vizinhos: $2 \cdot 10^5$ no total.

**Lista de adjacência.** Guarde um `vector` para cada cidade, só com os vizinhos dela. Ao ler a estrada entre $a$ e $b$, coloque $b$ na lista de $a$ e $a$ na lista de $b$.

Depois, ordene cada lista e imprima o tamanho seguido dos elementos. Ordenar todas é rápido, porque a soma dos tamanhos é $2M$.

Essa é a forma de guardar grafos usada em quase todos os problemas: percorrer os vizinhos de um vértice custa só o número de vizinhos.

!!! exemplo "Exemplo: o primeiro caso oficial"

    As estradas são 3-6, 1-3, 5-6, 2-5, 1-2 e 1-6.

    | Cidade | Lista na ordem de leitura | Linha impressa |
    |---:|---|---|
    | 1 | 3, 2, 6 | `3 2 3 6` |
    | 2 | 5, 1 | `2 1 5` |
    | 3 | 6, 1 | `2 1 6` |
    | 4 | vazia | `0` |
    | 5 | 6, 2 | `2 2 6` |
    | 6 | 3, 5, 1 | `3 1 3 5` |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M \log M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Adjacency List"
--8<-- "editoriais/problemas/abc276-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer uma das duas inserções.

    -   Não ordenar as listas.

    -   Pular as cidades sem vizinhos. Elas também têm uma linha, com o número 0.

    -   Usar `endl` em $10^5$ linhas, o que deixa a saída lenta.

**No guia:** [Seção 7.1](../../07-grafos/conceitos.md) (representação de grafos).

**Testes:** os 2 casos oficiais, 300 grafos aleatórios e um caso com $N = 10^5$ em que uma cidade é vizinha de todas (0,02 s). Sem envio ao juiz.

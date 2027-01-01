---
title: "Counting Roads"
description: "Editorial em português de Counting Roads, do AtCoder Beginner Contest 61, problema B."
problema: https://atcoder.jp/contests/abc061/tasks/abc061_b
---

# Counting Roads

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ cidades e $M$ estradas de mão dupla, e pode haver mais de uma entre as mesmas cidades. Para cada cidade, diga quantas estradas chegam a ela.

**Limites:** $2 \le N, M \le 50$ e $a_i \ne b_i$. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada estrada aparece na contagem de quantas cidades?

??? dica "Dica 2"

    É preciso guardar as estradas?

## Solução

**Um contador por cidade.** A estrada entre $a$ e $b$ chega às duas cidades. Ao ler cada uma, some 1 no contador de $a$ e no de $b$. No fim, imprima os contadores.

Em grafos, esse número é o **grau** do vértice. Estradas repetidas contam de novo, e o contador já faz isso sozinho.

!!! exemplo "Exemplo: o primeiro caso oficial"

    | Estrada | Cidade 1 | Cidade 2 | Cidade 3 | Cidade 4 |
    |---|---:|---:|---:|---:|
    | 1 e 2 | 1 | 1 | 0 | 0 |
    | 2 e 3 | 1 | 2 | 1 | 0 |
    | 1 e 4 | 2 | 2 | 1 | 1 |

    **Conferência:** a soma dos graus é sempre o dobro do número de estradas. Aqui, $2 + 2 + 1 + 1 = 6 = 2 \cdot 3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Counting Roads"
--8<-- "editoriais/problemas/abc061-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar só em $a$. A estrada é de mão dupla e conta para as duas pontas.

    -   Criar o vetor com $N$ posições e usar o índice $N$. Com cidades de 1 a $N$, são $N + 1$ posições.

**No guia:** [Seção 7.1](../../07-grafos/conceitos.md) (representação de grafos).

**Testes:** os 3 casos oficiais e 300 casos aleatórios, com estradas repetidas. Sem envio ao juiz.

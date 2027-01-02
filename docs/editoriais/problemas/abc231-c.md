---
title: "Counting 2"
description: "Editorial em português de Counting 2, do AtCoder Beginner Contest 231, problema C."
problema: https://atcoder.jp/contests/abc231/tasks/abc231_c
---

# Counting 2

<!-- editorial:problema -->

## Enunciado resumido

Uma turma tem $N$ alunos, com alturas $A_i$. Para cada uma de $Q$ consultas $x$, diga quantos têm altura maior ou igual a $x$.

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$ e $1 \le A_i, x_j \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Comparar cada consulta com todos os alunos dá quantos passos?

??? dica "Dica 2"

    Se as alturas estiverem em ordem crescente, onde ficam as que servem?

??? dica "Dica 3"

    Basta achar uma posição. Qual? Como achá-la sem percorrer o vetor?

## Solução

**Por que comparar com todos falha.** São $4 \cdot 10^{10}$ comparações no pior caso.

**Ordenar uma vez.** Com as alturas em ordem crescente, as que são maiores ou iguais a $x$ formam um bloco no fim do vetor. Se o bloco começa na posição $p$, ele tem $N - p$ alunos.

**Achar $p$ com busca binária.** Olhe o elemento do meio. Se ele é menor que $x$, o bloco começa depois dele. Senão, começa nele ou antes. Cada passo descarta metade do vetor, e 18 passos bastam para $2 \cdot 10^5$ elementos.

A função `lower_bound` faz isso: devolve a primeira posição com valor maior ou igual a $x$. Se não há nenhuma, devolve o fim do vetor, e a conta dá $N - N = 0$.

<figure class="figura" markdown="span">
![Vetor ordenado 100, 130, 160. O valor x = 120 entraria na posição 1, e as duas alturas a partir dali servem.](../../assets/figuras/editoriais/problemas/abc231-c.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: o segundo caso oficial, com alturas de 1 a 5"

    | $x$ | Posição $p$ | $N - p$ |
    |---:|---:|---:|
    | 6 | 5 (fim) | 0 |
    | 5 | 4 | 1 |
    | 4 | 3 | 2 |
    | 3 | 2 | 3 |
    | 2 | 1 | 4 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log N}$

**Memória:** $\bigO{N}$

</div>

**Para treinar.** Escreva a busca binária você mesmo, sem `lower_bound`:

```cpp
int lo = 0, hi = n;  // a resposta está entre lo e hi
while (lo < hi) {
    int meio = (lo + hi) / 2;
    if (a[meio] < x) lo = meio + 1;
    else hi = meio;
}
// lo é a primeira posição com a[lo] >= x
```

## Código

```cpp title="Counting 2"
--8<-- "editoriais/problemas/abc231-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de ordenar. A busca binária devolve qualquer coisa em um vetor fora de ordem.

    -   Usar `upper_bound`, que deixa de fora os alunos com altura igual a $x$.

    -   Ordenar de novo a cada consulta.

**No guia:** [Seção 2.7](../../02-cpp-e-stl/algoritmos.md) (algoritmos da biblioteca padrão) e [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md#busca-em-vetor-ordenado) (busca em vetor ordenado).

**Testes:** os 3 casos oficiais, 300 casos aleatórios contra a contagem direta e um caso com $N = Q = 2 \cdot 10^5$ (0,07 s). Sem envio ao juiz.

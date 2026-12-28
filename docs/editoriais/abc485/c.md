---
title: "Different Neighbor"
description: "Editorial em português de Different Neighbor, do AtCoder Beginner Contest 485."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Different Neighbor

<!-- editorial:abc485/c -->

## Enunciado resumido

Há $N$ pontos nas coordenadas $1, 2, \ldots, N$, e o ponto $i$ tem a cor $C_i$. Para cada ponto, calcule a distância até o ponto mais próximo de cor diferente da dele. Há pelo menos duas cores distintas.

**Limites:** $2 \le N \le 3 \cdot 10^5$; $1 \le C_i \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva primeiro só para a esquerda: qual é a distância até a cor diferente mais próxima antes de $i$?

??? dica "Dica 2"

    Suponha que você já sabe essa distância para o ponto $i - 1$. O que muda se $C_i = C_{i-1}$? E se $C_i \ne C_{i-1}$?

## Solução

**Observação: a resposta vem do vizinho.** Seja $\mathit{esq}_i$ a distância de $i$ até o ponto de cor diferente mais próximo à esquerda.

-   Se $C_i \ne C_{i-1}$, o próprio vizinho serve, e $\mathit{esq}_i = 1$.

-   Se $C_i = C_{i-1}$, os dois pontos procuram a mesma coisa: alguém à esquerda cuja cor não seja $C_i$. O vizinho não serve, e o ponto que ele encontrou está um passo mais longe de $i$. Logo, $\mathit{esq}_i = \mathit{esq}_{i-1} + 1$.

O ponto $1$ não tem ninguém à esquerda, e seu valor é infinito. O infinito se propaga enquanto a cor não muda.

O vetor $\mathit{dir}$ é o mesmo cálculo da direita para a esquerda. A resposta de cada ponto é o menor dos dois valores. Como existem duas cores distintas, ao menos um deles é finito.

**Por que a ideia ingênua falha.** Sair de cada ponto e andar para os dois lados até a cor mudar é correto, mas lento: com $N - 1$ pontos de uma cor e um de outra, na ponta, o total de passos é da ordem de $N^2/2$, ou $4{,}5 \cdot 10^{10}$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | $i$ | 1 | 2 | 3 | 4 | 5 | 6 |
    |---|---|---|---|---|---|---|
    | $C_i$ | 1 | 1 | 2 | 3 | 3 | 3 |
    | $\mathit{esq}_i$ | $\infty$ | $\infty$ | 1 | 1 | 2 | 3 |
    | $\mathit{dir}_i$ | 2 | 1 | 1 | $\infty$ | $\infty$ | $\infty$ |
    | resposta | 2 | 1 | 1 | 1 | 2 | 3 |

    No ponto $5$, a cor é igual à do ponto $4$, e por isso $\mathit{esq}_5 = \mathit{esq}_4 + 1 = 2$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Different Neighbor"
--8<-- "editoriais/abc485/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Olhar só para um dos lados. No exemplo, o ponto $1$ não tem nada à esquerda, e o ponto $6$ não tem nada à direita.

    -   Usar $0$ para “não existe”. O mínimo escolheria esse $0$.

    -   Usar `INT_MAX` como infinito e somar $1$ sem testar: a conta transborda e vira um número negativo.

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md), porque cada valor sai do valor do vizinho. A ideia de combinar uma passada em cada sentido também aparece em [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md).

**Testes:** os 2 exemplos oficiais, todas as sequências válidas com $N \le 6$ contra a busca direta e 3 casos com $N = 3 \cdot 10^5$. Sem envio ao juiz.

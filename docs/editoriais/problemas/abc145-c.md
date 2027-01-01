---
title: "Average Length"
description: "Editorial em português de Average Length, do AtCoder Beginner Contest 145, problema C."
problema: https://atcoder.jp/contests/abc145/tasks/abc145_c
---

# Average Length

<!-- editorial:problema -->

## Enunciado resumido

São dados $N$ pontos no plano. Um caminho visita todos, em alguma ordem, andando em linha reta de um ao próximo. Qual é o comprimento médio dos $N!$ caminhos?

**Limites:** $2 \le N \le 8$ e coordenadas de $-1000$ a 1000. Erro absoluto de até $10^{-6}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas ordens existem com $N = 8$?

??? dica "Dica 2"

    Como gerar todas as ordens dos pontos?

## Solução

**Seguir o enunciado.** Com $N = 8$, são $8! = 40320$ ordens, cada uma com 7 trechos. Dá para somar o comprimento de todas e dividir pela quantidade.

Coloque os índices $0, 1, \dots, N - 1$ em um vetor e use `next_permutation` para passar por todas as ordens. Para cada uma, some as distâncias entre vizinhos. A função `hypot(dx, dy)` calcula $\sqrt{dx^2 + dy^2}$.

!!! exemplo "Exemplo: pontos 1 em $(0, 0)$, 2 em $(1, 0)$ e 3 em $(0, 1)$"

    As distâncias são 1 entre 1 e 2, 1 entre 1 e 3, e $\sqrt{2}$ entre 2 e 3.

    | Ordem | Comprimento |
    |---|---|
    | 1, 2, 3 | $1 + \sqrt{2}$ |
    | 1, 3, 2 | $1 + \sqrt{2}$ |
    | 2, 1, 3 | $1 + 1$ |
    | 2, 3, 1 | $\sqrt{2} + 1$ |
    | 3, 1, 2 | $1 + 1$ |
    | 3, 2, 1 | $\sqrt{2} + 1$ |

    A soma é $8 + 4\sqrt{2}$. Dividida por 6, dá 2,2761…

<div class="complexidade" markdown>

**Tempo:** $\bigO{N! \cdot N}$

**Memória:** $\bigO{N}$

</div>

**Sem gerar as ordens.** Em quantos caminhos os pontos $i$ e $j$ são vizinhos? O par ocupa uma de $N - 1$ posições, em 2 ordens, e os outros se organizam de $(N - 2)!$ formas. São $2 (N - 1)!$ caminhos entre $N!$, ou seja, uma fração $\frac{2}{N}$. Então a média é

$$\frac{2}{N} \sum_{i < j} \text{dist}(i, j)$$

No exemplo: $\frac{2}{3} (2 + \sqrt{2}) = 2{,}2761\dots$ Essa versão serve para milhares de pontos.

## Código

```cpp title="Average Length"
--8<-- "editoriais/problemas/abc145-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Permutar só as coordenadas $x$. Permute os índices, para cada ponto levar as duas.

    -   Imprimir com as 6 casas padrão do `cout`. Use `fixed` e `setprecision`.

    -   Somar a volta ao ponto inicial. O caminho termina no último ponto.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md#gerando-permutações) (gerando permutações).

**Testes:** os 3 casos oficiais e 150 casos aleatórios com até 8 pontos, contra a fórmula acima. Sem envio ao juiz.

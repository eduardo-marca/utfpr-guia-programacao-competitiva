---
title: "Longest Segment"
description: "Editorial em português de Longest Segment, do AtCoder Beginner Contest 234, problema B."
problema: https://atcoder.jp/contests/abc234/tasks/abc234_b
---

# Longest Segment

<!-- editorial:problema -->

## Enunciado resumido

Dados $N$ pontos do plano, encontre o comprimento do maior segmento que liga dois deles.

**Limites:** $2 \le N \le 100$ e coordenadas inteiras de $-1000$ a 1000. Erro de até $10^{-6}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos pares de pontos existem?

??? dica "Dica 2"

    Para saber qual par é o mais distante, é preciso calcular a raiz quadrada?

## Solução

**Testar todos os pares.** Com 100 pontos, são $\frac{100 \cdot 99}{2} = 4950$ pares. Pelo teorema de Pitágoras, a distância entre dois pontos é

$$\sqrt{(x_i - x_j)^2 + (y_i - y_j)^2}$$

**Deixar a raiz para o fim.** Se $d_1^2 > d_2^2$, então $d_1 > d_2$. Basta guardar o maior **quadrado**, que é inteiro e não tem erro de arredondamento. A raiz é calculada uma vez só, na hora de imprimir.

O maior quadrado é $2000^2 + 2000^2 = 8 \cdot 10^6$, e cabe em `int`.

!!! exemplo "Exemplo: (0, 0), (0, 1) e (1, 1)"

    | Par | Quadrado da distância |
    |---|---:|
    | (0, 0) e (0, 1) | 1 |
    | (0, 0) e (1, 1) | 2 |
    | (0, 1) e (1, 1) | 1 |

    A resposta é $\sqrt{2} \approx 1{,}414214$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N}$

</div>

Com $10^5$ pontos, os dois mais distantes estão sempre no fecho convexo, e a técnica *rotating calipers* os encontra em tempo $N \log N$.

## Código

```cpp title="Longest Segment"
--8<-- "editoriais/problemas/abc234-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Imprimir com `cout` sem `setprecision`. O padrão mostra só 6 algarismos.

    -   Testar só pontos com maior ou menor $x$. O par mais distante pode estar em diagonal.

**No guia:** [Seção 15.2](../../15-geometria/vetores.md) (pontos e vetores) e [Seção 15.8](../../15-geometria/calipers.md) (rotating calipers).

**Testes:** os casos oficiais e 300 casos aleatórios contra a distância com números complexos. Sem envio ao juiz.

---
title: "Triangle"
description: "Editorial em português de Triangle, do AtCoder Beginner Contest 258, problema G."
problema: https://atcoder.jp/contests/abc258/tasks/abc258_g
---

# Triangle

<!-- editorial:problema -->

## Enunciado resumido

Um grafo simples com $N$ vértices é dado pela matriz de adjacência. Conte os triângulos: trios de vértices ligados dois a dois.

**Limites:** $3 \le N \le 3000$. Tempo de 3 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos trios existem com $N = 3000$?

??? dica "Dica 2"

    Fixe uma aresta. Quais vértices fecham um triângulo com ela?

??? dica "Dica 3"

    Como contar as posições em que duas linhas da matriz têm 1, olhando 64 colunas por vez?

## Solução

**Por que três laços falham.** São cerca de $4{,}5 \cdot 10^9$ trios.

**Fixar uma aresta.** Se $i$ e $j$ são ligados, um vértice $k$ fecha um triângulo quando é vizinho dos dois. Na matriz, são as colunas em que as linhas $i$ e $j$ têm 1 ao mesmo tempo.

**Muitas colunas por vez.** Guarde cada linha em um `bitset<3000>`. A operação `&` entre duas linhas marca os vizinhos em comum, e `count()` conta os bits ligados. O processador trabalha com 64 bits de cada vez, então uma linha custa 47 passos em vez de 3000.

Com até $4{,}5 \cdot 10^6$ arestas, são cerca de $2 \cdot 10^8$ passos muito simples.

**Repetição.** Cada triângulo tem três arestas e é contado uma vez por cada uma. Divida o total por 3.

!!! exemplo "Exemplo: o primeiro caso oficial"

    | Vértice | Linha |
    |---:|---|
    | 1 | `0011` |
    | 2 | `0011` |
    | 3 | `1101` |
    | 4 | `1110` |

    | Aresta | `&` das linhas | Vizinhos em comum |
    |---|---|---:|
    | 1 – 3 | `0001` | 1 |
    | 1 – 4 | `0010` | 1 |
    | 2 – 3 | `0001` | 1 |
    | 2 – 4 | `0010` | 1 |
    | 3 – 4 | `1100` | 2 |

    O total é 6, e $6 / 3 = 2$ triângulos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\frac{N^3}{64}}$

**Memória:** $\bigO{N^2}$

</div>

A matriz ocupa $N^2$ **bits**, pouco mais de 1 MB.

## Código

```cpp title="Triangle"
--8<-- "editoriais/problemas/abc258-g.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de dividir por 3.

    -   Somar em `int`. Com o grafo completo, são $4{,}5 \cdot 10^9$ triângulos, e o total antes da divisão é o triplo.

    -   Ler a matriz número por número com `cin >> int`. As linhas vêm sem espaços.

**No guia:** [Seção 16.4](../../16-topicos-adicionais/bitset.md) (otimizações com bitset).

**Testes:** os 2 casos oficiais, 300 grafos aleatórios contra o teste de todos os trios e o grafo completo com $N = 3000$ (0,6 s). Sem envio ao juiz.

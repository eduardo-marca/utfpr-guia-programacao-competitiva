---
title: "The Kth Time Query"
description: "Editorial em português de The Kth Time Query, do AtCoder Beginner Contest 235, problema C."
problema: https://atcoder.jp/contests/abc235/tasks/abc235_c
---

# The Kth Time Query

<!-- editorial:problema -->

## Enunciado resumido

Dado um vetor com $N$ números, responda a $Q$ consultas $(x, k)$: em que posição o número $x$ aparece pela $k$-ésima vez? Se ele aparece menos de $k$ vezes, a resposta é −1.

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$, $0 \le a_i, x_i \le 10^9$ e $1 \le k_i \le N$. Tempo de 3 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quanto custa percorrer o vetor a cada consulta?

??? dica "Dica 2"

    As consultas não mudam o vetor. O que dá para preparar antes, para cada valor?

??? dica "Dica 3"

    Os valores vão até $10^9$. Um vetor indexado pelo valor cabe na memória?

## Solução

**Por que percorrer a cada consulta falha.** São $2 \cdot 10^5$ consultas sobre $2 \cdot 10^5$ números: $4 \cdot 10^{10}$ passos.

**Uma lista para cada valor.** Percorra o vetor uma vez e, para cada valor, anote as posições em que ele aparece. Como o percurso é da esquerda para a direita, cada lista já sai em ordem. A $k$-ésima ocorrência de $x$ é o $k$-ésimo item da lista de $x$.

**Onde guardar as listas.** Com valores até $10^9$, um vetor indexado pelo valor não cabe. Use `map<int, vector<int>>`, que só guarda os valores que aparecem.

**Responder.** Procure $x$ com `find`. Se ele não existe ou a lista tem menos de $k$ itens, a resposta é −1. Senão, é `lista[k - 1]`, porque os índices do C++ começam em 0.

!!! exemplo "Exemplo: o vetor 1, 1, 2, 3, 1, 2"

    | Valor | Posições |
    |---:|---|
    | 1 | 1, 2, 5 |
    | 2 | 3, 6 |
    | 3 | 4 |

    - $(1, 3)$: o terceiro item da lista do 1 é 5.
    - $(1, 4)$: a lista do 1 só tem 3 itens. Resposta −1.
    - $(4, 1)$: o 4 não aparece. Resposta −1.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="The Kth Time Query"
--8<-- "editoriais/problemas/abc235-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Consultar com `posicoes[x]`. O colchete cria uma lista vazia para cada valor que não existe. O resultado ainda sai certo, mas gasta memória e tempo à toa.

    -   Esquecer o $-1$ no índice ou guardar as posições a partir de 0.

    -   Copiar a lista a cada consulta (`vector<int> v = posicoes[x]`). Com uma lista grande, isso volta a ser lento.

**No guia:** [Seção 2.6](../../02-cpp-e-stl/associativos.md) (contêineres associativos).

**Testes:** os 2 casos oficiais, 300 casos aleatórios contra a busca direta e um caso com $N = Q = 2 \cdot 10^5$ e quase todos os valores diferentes (0,3 s). Sem envio ao juiz.

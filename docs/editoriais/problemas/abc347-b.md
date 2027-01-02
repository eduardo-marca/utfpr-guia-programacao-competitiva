---
title: "Substring"
description: "Editorial em português de Substring, do AtCoder Beginner Contest 347, problema B."
problema: https://atcoder.jp/contests/abc347/tasks/abc347_b
---

# Substring

<!-- editorial:problema -->

## Enunciado resumido

Quantas substrings diferentes e não vazias tem a string $S$? Uma substring é um trecho de letras seguidas.

**Limites:** $S$ tem de 1 a 100 letras minúsculas. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma substring fica definida por onde começa e onde termina. Quantas são, com 100 letras?

??? dica "Dica 2"

    Como contar só uma vez as que se repetem?

## Solução

**Gerar todas.** Uma substring é definida pelo começo e pelo tamanho. Com $n$ letras, são $\frac{n(n+1)}{2}$, no máximo 5050.

**Contar sem repetir.** Coloque todas em um `set<string>`. Ele guarda cada string uma vez só, e o tamanho dele no fim é a resposta.

Em C++, `s.substr(i, tam)` devolve o trecho que começa em $i$ e tem `tam` letras. O segundo número é o **tamanho**, e não a posição final.

!!! exemplo "Exemplo: `yay`"

    | Começo | Tamanho 1 | Tamanho 2 | Tamanho 3 |
    |---:|---|---|---|
    | 0 | `y` | `ya` | `yay` |
    | 1 | `a` | `ay` | |
    | 2 | `y` (repetida) | | |

    São 6 trechos e 5 diferentes.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^3 \log n}$

**Memória:** $\bigO{n^3}$

</div>

Para strings longas, o *suffix array* e o autômato de sufixos contam as substrings distintas sem gerá-las.

## Código

```cpp title="Substring"
--8<-- "editoriais/problemas/abc347-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Passar a posição final no segundo argumento de `substr`.

    -   Gerar subsequências, com letras que não são vizinhas.

    -   Responder $\frac{n(n+1)}{2}$, que conta as repetidas.

**No guia:** [Seção 14.1](../../14-strings/fundamentos.md) (fundamentos de strings) e [Seção 2.6](../../02-cpp-e-stl/associativos.md) (contêineres associativos).

**Testes:** os 3 casos oficiais, 300 strings aleatórias de até 20 letras contra a contagem em Python e dois casos com 100 letras. Sem envio ao juiz.

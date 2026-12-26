# Algoritmos da biblioteca padrão

<!-- apostila:inicio -->

A biblioteca `<algorithm>` traz funções que operam sobre intervalos `[first, last)` de iteradores; com o template, basta escrever `all(v)`.

| **Função** | **O que faz** | **Custo** |
|---|---|---|
| `sort(all(v))` | ordena (aceita comparador) | $\bigO{n \log n}$ |
| `stable_sort` | ordena mantendo a ordem relativa dos empates | $\bigO{n \log n}$ |
| `lower_bound`, `upper_bound` | primeiro $\ge x$ / primeiro $> x$ em vetor ordenado | $\bigO{\log n}$ |
| `binary_search` | $x$ está no vetor ordenado? | $\bigO{\log n}$ |
| `unique` | junta repetidos *consecutivos* no início; use com `erase` | $\bigO{n}$ |
| `reverse`, `fill`, `count` | inverter, preencher, contar ocorrências | $\bigO{n}$ |
| `min_element`, `max_element` | iterador para o menor/maior | $\bigO{n}$ |
| `accumulate(all(v), 0LL)` | soma (o tipo do valor inicial define o tipo da soma) | $\bigO{n}$ |
| `iota(all(v), x)` | preenche com $x, x+1, x+2, \ldots$ | $\bigO{n}$ |
| `next_permutation` | próxima permutação em ordem lexicográfica | $\bigO{n}$ |
| `nth_element` | coloca o $k$-ésimo menor na posição $k$ | $\bigO{n}$ em média |

<a id="cod-algoritmos" class="ancora"></a>

```cpp title="Código 2.8 · Algoritmos da STL"
--8<-- "02-cpp-e-stl/algoritmos.cpp"
```

**Comparadores.** Um comparador `cmp(a, b)` deve devolver `true` se, e somente se, `a` deve vir *antes* de `b`. Ele precisa ser uma **ordem fraca estrita**: em particular, `cmp(a, a)` tem de ser `false`. Pares e tuplas já são comparados lexicograficamente (primeiro pelo primeiro elemento, depois pelo segundo), o que muitas vezes dispensa um comparador.

!!! cuidado "Cuidado"

    Usar `<=` em vez de `<` num comparador viola a ordem fraca estrita. O resultado é comportamento indefinido: o `sort` pode acessar posições fora do vetor e causar **RE**, mesmo em testes pequenos com elementos repetidos.

!!! cuidado "Cuidado"

    `memset(v, x, sizeof v)` preenche *bytes*, não inteiros: só funciona para $x = 0$ e $x = -1$. Para outros valores, use `fill` ou o construtor do `vector`.

<!-- apostila:fim -->

# Armadilhas comuns

<!-- apostila:inicio -->

Erros que custam **WA**, **TLE** ou **RE** mesmo com a ideia certa. Os detalhes estão nas seções citadas: tipos e *overflow* ([Capítulo 2](../02-cpp-e-stl/index.md)), ponto flutuante ([Capítulo 15](../15-geometria/index.md)) e ambiente de prova ([Apêndice A](../a-ambiente-de-prova/index.md)). Releia a tabela antes de enviar uma solução que falhou sem motivo aparente.

<a id="tab-armadilhas" class="ancora"></a>**Tabela B.10.** Armadilhas comuns e como evitá-las.
{ .legenda }

| **Armadilha** | **Como evitar** |
|---|---|
| `a * b` com `int` | `1LL * a * b`; somas e contagens em `ll` |
| `1 << k` com $k \ge 31$ | `1LL << k`; `__builtin_popcountll` |
| `a * b % m` com $m > 3 \cdot 10^9$ | `(__int128)a * b % m` |
| `(a - b) % m` negativo | `((a - b) % m + m) % m` |
| `INF + peso` | `INF = 1e18`; teste `d[u] < INF` antes de somar |
| `v.size() - 1` com `v` vazio | `sz(v) - 1` (`int`, não `size_t`) |
| Casos extremos | $n = 1$, iguais, negativos, máximos; grafo desconexo, laços, multiarestas |
| Vários casos de teste | zere globais e adjacências; leia a entrada toda |
| `endl`; `getline` após `cin >>` | `' n'`; `cin.ignore()` antes |
| `x == y` em `double` | `fabs(x - y) < EPS`; prefira inteiros |
| Arredondar e imprimir | `llround(x)`; `fixed << setprecision(9)`; `-0.000` |
| `sort` com comparador `<=` | ordem estrita (`<`); `<=` dá **RE** |
| `lower_bound(all(s), x)` em `set` | `s.lower_bound(x)`: $\bigO{\log n}$, não $\bigO{n}$ |
| `m[k]` só para consultar; apagar ao percorrer | `m.count(k)` (`m[k]` insere); `it = s.erase(it)` |
| Recursão de $10^5$ níveis; vetor local grande | iterativa ou `ulimit -s unlimited`; vetor global |

<!-- apostila:fim -->

# Contêineres associativos

<!-- apostila:inicio -->

Os contêineres `set`, `multiset` e `map` mantêm os elementos **ordenados** e fazem inserção, remoção e busca em $\bigO{\log n}$. Internamente são árvores binárias de busca balanceadas (árvores rubro-negras).

-   `set<T>`: conjunto sem repetidos;

-   `multiset<T>`: permite repetidos;

-   `map<K, V>`: associa a cada chave um valor (um “dicionário”).

Além de inserir, remover e procurar, eles respondem consultas de *ordem*: `begin()` é o menor elemento, `rbegin()` o maior, `s.lower_bound(x)` devolve o primeiro elemento $\ge x$ e `s.upper_bound(x)` o primeiro $> x$, todos em $\bigO{\log n}$. Essas consultas resolvem muitos problemas do tipo “qual o menor valor maior que $x$ ainda disponível?”.

<a id="cod-associativos" class="ancora"></a>

```cpp title="Código 2.6 · Conjuntos e mapas"
--8<-- "02-cpp-e-stl/associativos.cpp"
```

!!! cuidado "Cuidado"

    -   `ms.erase(x)` remove *todas* as cópias de $x$ de um `multiset`. Para remover uma só: `ms.erase(ms.find(x))` (verificando antes que `find` não devolveu `end()`).

    -   `m[k]` *cria* a chave $k$ com valor zero se ela não existir. Para só consultar, use `m.count(k)` ou `m.find(k)`.

    -   Use o `lower_bound` *do contêiner* (`s.lower_bound(x)`), que é $\bigO{\log n}$. A função genérica `lower_bound(all(s), x)` funciona, mas é $\bigO{n}$ em `set`, pois os iteradores não permitem saltos.

**Contêineres de hash.** `unordered_set` e `unordered_map` usam **tabelas de hash**: as operações custam $\bigO{1}$ em média, mas os elementos não ficam ordenados, e no pior caso cada operação é $\bigO{n}$. Em sites como o Codeforces, participantes criam testes com muitas colisões para a função de hash padrão (testes *anti-hash*), levando soluções a **TLE**. A defesa é usar uma função de hash com uma semente aleatória escolhida durante a execução:

<a id="cod-hash-seguro" class="ancora"></a>

```cpp title="Código 2.7 · Hash resistente a testes anti-hash"
--8<-- "02-cpp-e-stl/hash-seguro.cpp"
```

!!! dica "Dica"

    Na dúvida, use `map`: $\bigO{\log n}$ quase nunca é o gargalo, e ele é imune a testes anti-hash. Use `unordered_map` (com `HashSeguro`) quando o fator $\log n$ realmente importar. Uma opção ainda mais rápida é a `gp_hash_table` da biblioteca de estruturas do GCC (próxima seção), que aceita o mesmo `HashSeguro`: `gp_hash_table<ll, int, HashSeguro> m;`, com `#include <ext/pb_ds/assoc_container.hpp>` e `using namespace __gnu_pbds;`.

<!-- apostila:fim -->

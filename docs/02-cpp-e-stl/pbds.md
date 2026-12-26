# Estruturas baseadas em políticas (PBDS)

<!-- apostila:inicio -->

O GCC inclui as **Policy-Based Data Structures** (PBDS), uma extensão não padronizada da biblioteca. A mais útil é uma árvore de busca que, além das operações de `set`, responde em $\bigO{\log n}$:

-   `find_by_order(k)`: qual é o $k$-ésimo menor elemento (contando de zero)?

-   `order_of_key(x)`: quantos elementos são menores que $x$?

Essas consultas aparecem em problemas como “a cada passo, remova o $k$-ésimo elemento restante” ou “conte quantos elementos já vistos são menores que o atual”. Com `set` elas custariam $\bigO{n}$.

<a id="cod-ordered-set" class="ancora"></a>

```cpp title="Código 2.10 · ordered_set com as PBDS"
--8<-- "02-cpp-e-stl/ordered-set.cpp"
```

```cpp title="Uso do ordered_set"
ordered_set<int> s;
s.insert(10), s.insert(30), s.insert(20);
int segundo = *s.find_by_order(1);   // 20
int menores = s.order_of_key(25);    // 2 (10 e 20)
```

!!! nota "Observação"

    O `ordered_set` não aceita repetidos. Para simular um multiconjunto, guarde pares `{valor, id}` com um `id` diferente para cada inserção. As mesmas consultas podem ser feitas com uma árvore de Fenwick ([Seção 5.4](../05-estruturas-de-dados/fenwick.md)) quando os valores são pequenos ou podem ser comprimidos, o que funciona em qualquer compilador.

<!-- apostila:fim -->

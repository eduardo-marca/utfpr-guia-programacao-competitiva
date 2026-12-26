# Pilha, fila e fila de prioridade

<!-- apostila:inicio -->

-   `stack<T>` (**pilha**): o último elemento inserido é o primeiro a sair (LIFO). `push`, `pop` e `top` em $\bigO{1}$.

-   `queue<T>` (**fila**): o primeiro inserido é o primeiro a sair (FIFO). `push`, `pop`, `front` e `back` em $\bigO{1}$. É a base da busca em largura ([Seção 7.2](../07-grafos/bfs.md)).

-   `priority_queue<T>` (**fila de prioridade**): devolve sempre o *maior* elemento. `push` e `pop` em $\bigO{\log n}$, `top` em $\bigO{1}$. Para obter o *menor*, use `greater<T>` como comparador. É usada no algoritmo de Dijkstra ([Seção 7.5](../07-grafos/menor-caminho.md)) e em muitos algoritmos gulosos.

<a id="cod-adaptadores" class="ancora"></a>

```cpp title="Código 2.5 · Pilha, fila e fila de prioridade"
--8<-- "02-cpp-e-stl/adaptadores.cpp"
```

!!! cuidado "Cuidado"

    Chamar `top`, `front` ou `pop` em uma estrutura vazia é comportamento indefinido (geralmente **RE**). Sempre verifique `empty()` antes.

!!! dica "Dica"

    O comparador de uma `priority_queue` tem o sentido “invertido”: `cmp(a, b)` verdadeiro significa que `a` tem *menos* prioridade que `b`. Um truque comum para ter uma fila de mínimos sem escrever comparador é inserir valores negados: `pq.push(-x)`.

<!-- apostila:fim -->

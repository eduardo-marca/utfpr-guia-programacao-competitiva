# Pilha, fila e fila de prioridade

<!-- animacao:heap antes:cod-adaptadores -->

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

## Exemplos e detalhes

### A mesma entrada em cada estrutura

Insira 5, 1, 8, 3 e 9, nessa ordem, e depois retire tudo:

| Estrutura | Ordem de saída |
|---|---|
| `stack<int>` | 9, 3, 8, 1, 5 |
| `queue<int>` | 5, 1, 8, 3, 9 |
| `priority_queue<int>` | 9, 8, 5, 3, 1 |
| `priority_queue<int, vi, greater<int>>` | 1, 3, 5, 8, 9 |

A pilha e a fila só olham para a ordem de chegada. A fila de prioridade só olha para o valor.

### Problema: emendar cordas

Há $n$ cordas, e emendar duas custa a soma dos tamanhos. Qual é o menor custo para sobrar uma corda só? Vale a pena emendar sempre as duas menores, porque o tamanho delas entra de novo na conta de todas as emendas seguintes. As cordas novas voltam para o conjunto, então ordenar uma vez não basta: precisamos de uma fila de prioridade.

Com `[4, 3, 2, 6]`:

| Emenda | Custo | Cordas depois | Total |
|---|---:|---|---:|
| 2 e 3 | 5 | `[4, 5, 6]` | 5 |
| 4 e 5 | 9 | `[6, 9]` | 14 |
| 6 e 9 | 15 | `[15]` | 29 |

```cpp title="Menor custo para emendar todas as cordas"
ll emenda(const vll& cordas) {
    priority_queue<ll, vll, greater<ll>> pq(all(cordas));   // menor no topo
    ll total = 0;
    while (sz(pq) > 1) {
        ll a = pq.top(); pq.pop();
        ll b = pq.top(); pq.pop();
        total += a + b, pq.push(a + b);
    }
    return total;
}
```

São $n - 1$ emendas, cada uma em $\bigO{\log n}$.

### Erros comuns

#### Esperar que `pop` devolva o elemento

`pop()` não devolve nada. Leia com `top()` ou `front()` antes de retirar.

#### Esquecer o `greater`

`priority_queue<int>` devolve o maior. No Dijkstra, isso processa os vértices mais distantes primeiro, e o programa pode ficar lento sem dar erro.

#### Querer mudar um valor que já está dentro

Não há como alterar nem remover um elemento do meio. Insira o valor novo e ignore o velho quando ele sair, ou use um `set`, que permite apagar.

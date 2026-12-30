# Euler tour e consultas em subárvores

<!-- animacao:euler-tour antes:cod-euler-tour -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Soma da subárvore, com números

Na árvore da animação, dê estes valores aos vértices:

| Vértice | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Valor | 2 | 5 | 1 | 3 | 4 | 6 | 7 |
| `tin` | 0 | 1 | 5 | 2 | 3 | 6 | 4 |
| `tout` | 7 | 5 | 7 | 3 | 5 | 7 | 5 |

Colocando cada valor na posição `tin`, o vetor fica `[2, 5, 3, 4, 7, 1, 6]`. A subárvore de 1 ocupa as posições de 1 a 4: $5 + 3 + 4 + 7 = 19$. Mudar o valor de um vértice altera uma posição só.

```cpp title="Atualizar um vértice e somar uma subárvore"
struct SomaSubarvore {
    EulerTour et;
    Fenwick fw;
    vll valor;
    SomaSubarvore(const vector<vi>& adj, const vll& x)
        : et(adj), fw(sz(adj)), valor(x) {
        for (int v = 0; v < sz(x); v++) fw.add(et.tin[v], x[v]);
    }
    void muda(int v, ll x) { fw.add(et.tin[v], x - valor[v]), valor[v] = x; }
    ll soma(int v) { return fw.soma(et.tin[v], et.tout[v] - 1); }
};
```

O código usa o [Código 8.2](#cod-euler-tour) e a [Fenwick](../05-estruturas-de-dados/fenwick.md#cod-fenwick).

### Soma até a raiz, com o truque do ±

Agora some cada valor em `tin` e subtraia o mesmo valor em `tout`:

| Posição | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Entra | +2 | +5 | +3 | +4 | +7 | +1 | +6 | |
| Sai | | | | −3 | | −5 −4 −7 | | −2 −1 −6 |
| Total | 2 | 5 | 3 | 1 | 7 | −15 | 6 | −9 |

- Da raiz até 6, o prefixo até `tin[6] = 4` é $2 + 5 + 3 + 1 + 7 = 18$. Confere com o caminho 0, 1, 4, 6: $2 + 5 + 4 + 7 = 18$. O vértice 3 entrou e já saiu.
- Da raiz até 5, o prefixo até `tin[5] = 6` é $18 - 15 + 6 = 9$. Confere com 0, 2, 5: $2 + 1 + 6 = 9$.

### Erros comuns

#### Usar `tout` como última posição

Aqui o intervalo é semiaberto, $[tin, tout)$. A última posição da subárvore é `tout[v] - 1`.

#### Misturar vértice com posição

A estrutura de intervalos é indexada por `tin[v]`, não por `v`. Para ir da posição ao vértice, use `ordem`.

#### Criar a Fenwick do ± com `n` posições

`tout` pode valer $n$, então são necessárias $n + 1$.

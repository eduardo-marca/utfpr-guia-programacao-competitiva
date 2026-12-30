# Técnicas offline

<!-- animacao:distintos antes:cod-distintos-offline -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Valores distintos, passo a passo

Na animação, $a = [1, 2, 1, 3, 2]$:

| `r` | Marcas | Consultas que terminam em `r` |
|---:|---|---|
| 0 | `[1, 0, 0, 0, 0]` | |
| 1 | `[1, 1, 0, 0, 0]` | |
| 2 | `[0, 1, 1, 0, 0]` | $[0, 2] \to 2$ |
| 3 | `[0, 1, 1, 1, 0]` | $[2, 3] \to 2$ |
| 4 | `[0, 0, 1, 1, 1]` | $[1, 4] \to 3$ e $[2, 4] \to 3$ |

Em $r = 2$, o valor 1 aparece de novo, e a marca sai de 0 e vai para 2. Se as duas ficassem, a consulta $[0, 2]$ contaria o 1 duas vezes.

### Problema: quantos valores até $k$ em cada intervalo

Dado um vetor e consultas $(l, r, k)$, quantos elementos de $a[l..r]$ são menores ou iguais a $k$? Aqui a ordem boa é a de $k$. Percorra as consultas em ordem crescente de $k$ e, antes de cada uma, marque as posições dos elementos que já são $\le k$. A resposta é a soma das marcas em $[l, r]$.

```cpp title="Elementos até k em a[l..r], offline"
vi conta_ate(const vi& a, const vector<array<int, 3>>& q) {   // q[i] = {l, r, k}
    vi pos(sz(a)), ordem(sz(q)), resp(sz(q));
    iota(all(pos), 0), iota(all(ordem), 0);
    sort(all(pos), [&](int x, int y) { return a[x] < a[y]; });
    sort(all(ordem), [&](int x, int y) { return q[x][2] < q[y][2]; });
    Fenwick fw(sz(a));
    int p = 0;
    for (int i : ordem) {
        auto [l, r, k] = q[i];
        while (p < sz(a) && a[pos[p]] <= k) fw.add(pos[p++], 1);
        resp[i] = fw.soma(l, r);
    }
    return resp;
}
```

O custo é $\bigO{(n + q) \log n}$, mais a ordenação das consultas.

### Como escolher a ordem

Pergunte o que faz a consulta ficar fácil se já estiver pronto:

| A consulta depende de | Ordem | Exemplo |
|---|---|---|
| tudo até a posição $r$ | $r$ crescente | valores distintos |
| elementos até o valor $k$ | $k$ crescente | contagem em intervalo |
| arestas de peso até $w$ | $w$ crescente, com DSU | conectividade com limite de peso |
| um grafo que só perde arestas | do fim para o começo | remoções com DSU |

### Erros comuns

#### Imprimir na ordem em que respondeu

Guarde o índice original de cada consulta e imprima só no fim.

#### Aplicar quando a entrada é codificada

Se cada consulta depende da resposta da anterior, não dá para reordenar. É preciso uma estrutura online, como a [segment tree persistente](../05-estruturas-de-dados/segtree-avancada.md).

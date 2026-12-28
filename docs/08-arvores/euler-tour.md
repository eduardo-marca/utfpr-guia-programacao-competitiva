# Euler tour e consultas em subárvores

<!-- animacao:euler-tour antes:cod-euler-tour -->

<!-- apostila:inicio -->

**Problema.** Cada vértice tem um valor. Queremos alterar o valor de um vértice e consultar a soma dos valores da subárvore de $v$ (CSES *Subtree Queries*).

!!! ideia "Ideia principal"

    Numere os vértices na ordem em que uma DFS os visita pela primeira vez ($tin$). Como a DFS visita toda a subárvore de $v$ antes de sair dela, a subárvore ocupa posições *consecutivas*: $[tin[v], tout[v])$, em que $tout[v]$ é o contador ao terminar $v$.

Com isso, a árvore vira um vetor: coloque o valor de $v$ na posição $tin[v]$ e use qualquer estrutura de intervalos do [Capítulo 5](../05-estruturas-de-dados/index.md). A soma da subárvore de $v$ é a soma do intervalo $[tin[v], tout[v] - 1]$. Também ganhamos um teste de ancestralidade em $\bigO{1}$: $u$ é ancestral de $v$ se e somente se $tin[u] \le tin[v] < tout[u]$.

<a id="cod-euler-tour" class="ancora"></a>

```cpp title="Código 8.2 · Euler tour (linearização da árvore)"
--8<-- "08-arvores/euler-tour.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Path Queries, CSES"

    Agora queremos a soma dos valores no caminho de $v$ até a raiz. Numa Fenwick com $n + 1$ posições, some $+x_v$ em $tin[v]$ e $-x_v$ em $tout[v]$. A soma do prefixo $[0, tin[u]]$ é a resposta: um ancestral $w$ de $u$ contribui só com $+x_w$ (pois $tout[w] > tin[u]$), enquanto um vértice que não é ancestral e começa antes de $u$ também termina antes, e suas duas parcelas se cancelam. Mudar o valor de $v$ altera duas posições.

!!! dica "Dica"

    Consultas *na subárvore* viram consultas em intervalo; consultas *no caminho até a raiz* viram consultas de prefixo com o truque do $\pm$. Para caminhos quaisquer $u$–$v$, combine com o LCA (próxima seção): $f(u) + f(v) - f(\text{lca}) - f(\text{pai(lca)})$ para somas.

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

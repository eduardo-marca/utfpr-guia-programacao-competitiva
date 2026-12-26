# Euler tour e consultas em subárvores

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

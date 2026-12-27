# Decomposição heavy-light (HLD)

<!-- apostila:inicio -->

**Problema.** Cada vértice tem um valor. Intercalar atualizações “mude o valor de $v$” com consultas “qual o máximo no caminho de $u$ a $v$?” (Path Queries II, CSES). O Euler tour ([Seção 8.2](euler-tour.md)) transforma *subárvores* em intervalos, mas um caminho não é um intervalo de nenhuma ordem fixa. O binary lifting com máximos ([Código 8.5](lca.md#cod-lca-peso)) responde as consultas, mas não aceita atualizações.

!!! ideia "Ideia principal"

    Em cada vértice, chame de **filho pesado** o filho com a maior subárvore; as arestas até ele são *pesadas* e as demais, *leves*. As arestas pesadas formam *cadeias* disjuntas. Numerando os vértices de modo que cada cadeia ocupe posições consecutivas, um caminho vira uns poucos intervalos, e uma segment tree sobre essa numeração resolve o problema.

!!! teorema "Teorema 8.5"

    Todo caminho da raiz até um vértice usa no máximo $\log_2 n$ arestas leves; logo cruza no máximo $\log_2 n + 1$ cadeias.

??? prova "Demonstração"

    Se $(p, v)$ é leve, a subárvore de $v$ não é a maior entre as dos filhos de $p$, então $\mathit{tam}(v) \le \mathit{tam}(p)/2$ (senão ela seria maior que a do filho pesado). Descendo da raiz, cada aresta leve ao menos divide o tamanho por dois, e o tamanho nunca fica menor que 1.

**Construção.** Uma BFS calcula pais e profundidades; percorrendo a ordem da BFS de trás para frente, calculamos os tamanhos e o filho pesado de cada vértice. Para numerar, começamos uma cadeia na raiz e seguimos os filhos pesados, numerando em sequência; os filhos leves encontrados no caminho começam novas cadeias, numeradas depois. Cada vértice guarda o `topo` da sua cadeia. Como cada subárvore é numerada por inteiro antes de passar adiante, a subárvore de $v$ também é um intervalo, $[\mathit{pos}(v), \mathit{pos}(v) + \mathit{tam}(v) - 1]$: a HLD faz tudo o que o Euler tour faz.

<figure class="figura" markdown="span" id="fig-hld">
![Decomposição heavy-light. Arestas pesadas em traço grosso, leves tracejadas; ao lado de cada vértice, a sua posição. À direita, a numeração como vetor: as cadeias 0, 1, 3, 6 e 2, 8 são contíguas, e o caminho de 6 a 8 vira os intervalos (0, 3) e (6, 7).](../assets/figuras/08-arvores/hld.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 8.4.</strong> Decomposição heavy-light. Arestas pesadas em traço grosso, leves tracejadas; ao lado de cada vértice, a sua posição. À direita, a numeração como vetor: as cadeias $0, 1, 3, 6$ e $2, 8$ são contíguas, e o caminho de 6 a 8 vira os intervalos $[0, 3]$ e $[6, 7]$.</figcaption>
</figure>

**Consultas em caminhos.** Enquanto $u$ e $v$ estão em cadeias diferentes, sobe o que tem o topo de cadeia mais *fundo*: o trecho de $\mathit{pos}(\mathit{topo}(u))$ a $\mathit{pos}(u)$ é um intervalo do caminho, e $u$ passa a ser o pai do topo. Quando ficam na mesma cadeia, o mais raso dos dois é o LCA, e falta o intervalo entre eles. O código chama uma função `f(l, r)` para cada intervalo, que pode consultar ou atualizar a estrutura sobre a numeração.

<a id="cod-hld" class="ancora"></a>

```cpp title="Código 8.13 · Decomposição heavy-light"
--8<-- "08-arvores/hld.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ construção},\ \bigO{\log^2 n} \text{ por operação com segment tree}$

**Memória:** $\bigO{n}$

</div>

```cpp title="Path Queries II com a segment tree iterativa (Código 5.11)"
HLD h(adj);                        // segment tree de máximo sobre pos
SegIt<ll> st(n, LLONG_MIN, [](ll x, ll y) { return max(x, y); });
for (int v = 0; v < n; v++) st.update(h.pos[v], valor[v]);
st.update(h.pos[v], x);            // atualização: valor de v vira x
ll r = LLONG_MIN;                  // consulta: máximo no caminho u-v
h.caminho(u, v, [&](int l, int r2) { r = max(r, st.query(l, r2 + 1)); });
```

!!! dica "Dica"

    -   **Valores nas arestas:** guarde o peso da aresta $(\mathit{pai}(v), v)$ na posição de $v$ e chame `caminho(u, v, f, true)`, que pula a posição do LCA (a aresta acima dele não está no caminho).

    -   Com lazy propagation ([Seção 5.6](../05-estruturas-de-dados/segtree-lazy.md)), a HLD faz também *atualizações* em caminhos (“some $x$ a todos os vértices do caminho”) e em subárvores, na mesma estrutura.

    -   Se a operação não é comutativa (por exemplo, compor funções ao longo do caminho), a ordem importa: os trechos do lado de $u$ são percorridos subindo e os do lado de $v$, descendo; guarde-os separadamente e combine no fim.

<!-- apostila:fim -->

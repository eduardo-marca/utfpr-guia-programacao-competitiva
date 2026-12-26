# DP em árvores

<!-- apostila:inicio -->

Numa árvore enraizada, a subárvore de cada vértice é um subproblema natural: a resposta de $v$ se calcula a partir das respostas dos filhos, e as subárvores dos filhos são disjuntas. Em geral o estado é $(v, \text{algo sobre } v)$, como “$v$ está ou não na solução”.

## Conjunto independente máximo

**Problema.** Escolher vértices de peso total máximo sem escolher dois vizinhos. Em grafos gerais o problema é NP-difícil; em árvores, é uma DP simples. Sejam $dp_0[v]$ e $dp_1[v]$ o melhor valor na subárvore de $v$ com $v$ fora e dentro da escolha:

$$
dp_1[v] = w_v + \sum_{u \text{ filho}} dp_0[u], \qquad
dp_0[v] = \sum_{u \text{ filho}} \max(dp_0[u], dp_1[u]).
$$

## Emparelhamento máximo

**Problema.** O maior número de arestas sem vértice em comum (CSES *Tree Matching*). Sejam $livre[v]$ o melhor na subárvore com $v$ não emparelhado e $usado[v]$ com $v$ emparelhado a um filho. Para $livre[v]$, cada filho contribui $\max(livre[u], usado[u])$; para $usado[v]$, escolhemos *um* filho $u$ para emparelhar com $v$, que contribui $livre[u] + 1$ no lugar de $\max(livre[u], usado[u])$. O código mantém as duas quantidades enquanto percorre os filhos.

<a id="cod-dp-arvore" class="ancora"></a>

```cpp title="Código 6.17 · DP em árvores: conjunto independente e emparelhamento"
--8<-- "06-programacao-dinamica/dp-arvore.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Uma árvore com $2 \cdot 10^5$ vértices pode ser um caminho, e uma DFS recursiva com essa profundidade pode estourar a pilha. O código evita a recursão: uma BFS a partir da raiz dá uma ordem em que todo pai vem antes dos filhos; percorrê-la *de trás para frente* processa os filhos antes do pai.

Quando a resposta é pedida para *todas* as raízes possíveis (por exemplo, a soma das distâncias de cada vértice a todos os outros), a técnica de *rerooting* reaproveita a DP de uma raiz para as demais em $\bigO{n}$ ([Seção 8.6](../08-arvores/rerooting.md)).

<!-- apostila:fim -->

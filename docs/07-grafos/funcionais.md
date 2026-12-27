# Grafos funcionais

<!-- apostila:inicio -->

Um **grafo funcional** (ou de sucessores) tem exatamente uma aresta saindo de cada vértice: $v \to f(v)$. Ele aparece sempre que há uma função de um conjunto finito nele mesmo: teleportes, permutações, geradores pseudoaleatórios $x \mapsto (ax + b) \bmod m$.

Partindo de qualquer vértice e seguindo $f$, em algum momento repetimos um vértice e entramos num ciclo. Cada componente do grafo é, portanto, *um ciclo com árvores penduradas*, apontando para ele.

## Detecção de ciclo (Floyd)

Para achar o ciclo a partir de $x_0$, podemos guardar os vértices visitados, mas há um método com memória $\bigO{1}$, útil quando $f$ é uma função calculada e o conjunto é enorme. A *tartaruga* anda um passo por vez e a *lebre*, dois. Quando as duas estão no ciclo, a distância entre elas diminui 1 a cada passo, então elas se encontram. Depois:

-   recolocando a tartaruga em $x_0$ e andando as duas um passo por vez, elas se encontram exatamente na entrada do ciclo, após $\mu$ passos;

-   andando só uma delas até voltar ao encontro, medimos o tamanho $\lambda$ do ciclo.

## Sucessor $k$-ésimo (binary lifting)

**Problema.** Onde estaremos após $k = 10^9$ passos a partir de $v$ (CSES *Planets Queries I*)?

!!! ideia "Ideia principal"

    Pré-calcule $up[j][v] = f^{2^j}(v)$, o sucessor $2^j$ de $v$, para $j = 0, 1, \ldots, \log k$. Como $f^{2^{j}} = f^{2^{j-1}} \circ f^{2^{j-1}}$, temos $up[j][v] = up[j-1][\,up[j-1][v]\,]$. Para andar $k$ passos, decomponha $k$ em potências de 2 (os bits de $k$).

<a id="cod-funcional" class="ancora"></a>

```cpp title="Código 7.21 · Grafos funcionais: ciclo de Floyd e binary lifting"
--8<-- "07-grafos/funcional.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log K} \text{ de pré-processamento}, \bigO{\log K} \text{ por consulta}$

**Memória:** $\bigO{n \log K}$

</div>

O mesmo *binary lifting*, aplicado ao pai de cada vértice numa árvore, dá o ancestral $k$-ésimo e o LCA ([Seção 8.3](../08-arvores/lca.md)).

!!! exemplo "Exemplo: Planets Queries II, CSES"

    Para a distância de $a$ até $b$ num grafo funcional: se $b$ está no caminho de $a$ até o ciclo, a distância é a diferença de profundidade (confira com o binary lifting). Se $b$ está no ciclo e $a$ chega a esse ciclo, some a distância até a entrada à distância dentro do ciclo, calculada pela posição de cada vértice no ciclo.

<!-- apostila:fim -->

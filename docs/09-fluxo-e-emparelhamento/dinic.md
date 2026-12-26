# Algoritmo de Dinic

<!-- apostila:inicio -->

O algoritmo de **Dinic** é o mais usado em maratonas: é rápido na prática, curto e tem boas garantias em grafos unitários. Ele trabalha em *fases*:

1.  Uma BFS no residual calcula o **nível** de cada vértice (a distância a $s$). O *grafo de níveis* contém só as arestas que vão de um nível para o seguinte.

2.  Uma DFS encontra caminhos de $s$ a $t$ no grafo de níveis e envia fluxo por eles, até não haver mais nenhum: um **fluxo bloqueante**. O ponteiro `ptr[u]` lembra qual aresta de $u$ testar em seguida; uma aresta que não leva a $t$ é descartada para o resto da fase.

3.  Se $t$ ainda é alcançável, comece outra fase.

!!! teorema "Proposição 9.3"

    A cada fase, a distância de $s$ a $t$ no residual aumenta estritamente; logo há no máximo $V - 1$ fases. Com os ponteiros, cada fase custa $\bigO{VE}$, então o total é $\bigO{V^2 E}$.

O fluxo bloqueante satura, de cada caminho mínimo, pelo menos uma aresta; as arestas reversas criadas vão de um nível para o anterior e não criam caminhos mais curtos. Por isso, depois da fase, todo caminho aumentante é mais longo.

<a id="cod-dinic" class="ancora"></a>

```cpp title="Código 9.2 · Fluxo máximo com Dinic, fluxo em cada aresta e corte mínimo"
--8<-- "09-fluxo-e-emparelhamento/dinic.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{V^2 E}; \bigO{E \sqrt V} \text{ com capacidades unitárias}$

**Memória:** $\bigO{V + E}$

</div>

!!! dica "Dica"

    -   Na prática, Dinic é muito mais rápido que o limite: redes com $10^4$ vértices e $10^5$ arestas costumam passar sem problemas.

    -   `add` devolve o identificador da aresta, e `fluxo_em(id)` diz quanto fluxo passou por ela no fim, útil para reconstruir a solução.

    -   Para uma aresta *não dirigida* de capacidade $c$, crie duas arestas dirigidas, uma em cada sentido, ambas com capacidade $c$.

<!-- apostila:fim -->

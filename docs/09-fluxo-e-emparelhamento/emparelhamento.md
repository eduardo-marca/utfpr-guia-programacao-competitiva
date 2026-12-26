# Emparelhamento bipartido

<!-- apostila:inicio -->

**Problema.** Há $n_L$ meninos e $n_R$ meninas, e uma lista de pares que aceitam dançar juntos. Quantos pares podem dançar ao mesmo tempo, sem ninguém em dois pares (CSES *School Dance*)?

!!! definicao "Definição 9.5"

    Num grafo, um **emparelhamento** é um conjunto de arestas sem vértices em comum. Num grafo **bipartido** (vértices divididos em esquerda e direita, arestas só entre os lados), o emparelhamento máximo é um fluxo máximo: $s$ liga-se a cada vértice da esquerda e cada vértice da direita a $t$, tudo com capacidade 1.

Dinic resolve isso em $\bigO{E \sqrt V}$, mas há algoritmos específicos, mais curtos e com constante menor. Ambos usam **caminhos aumentantes** *alternantes*: começam num vértice livre da esquerda, alternam arestas fora e dentro do emparelhamento e terminam num vértice livre da direita. Trocar o papel das arestas do caminho aumenta o emparelhamento em 1.

!!! teorema "Teorema 9.6 (Berge)"

    Um emparelhamento é máximo se e somente se não há caminho aumentante.

## Algoritmo de Kuhn

Para cada vértice $u$ da esquerda, uma DFS tenta emparelhá-lo: para cada vizinho $v$ ainda não visitado nesta busca, se $v$ está livre, ou se o par atual de $v$ consegue ser realocado (recursivamente), $u$ fica com $v$. São $n_L$ buscas de $\bigO{E}$.

<a id="cod-kuhn" class="ancora"></a>

```cpp title="Código 9.4 · Emparelhamento bipartido (Kuhn)"
--8<-- "09-fluxo-e-emparelhamento/kuhn.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{V E}$

**Memória:** $\bigO{V + E}$

</div>

## Hopcroft-Karp

É o Dinic especializado: em cada fase, uma BFS a partir de todos os livres da esquerda calcula as camadas, e DFSs encontram um conjunto maximal de caminhos aumentantes mínimos e disjuntos. São $\bigO{\sqrt V}$ fases, cada uma em $\bigO{E}$.

<a id="cod-hopcroft-karp" class="ancora"></a>

```cpp title="Código 9.5 · Emparelhamento bipartido (Hopcroft-Karp)"
--8<-- "09-fluxo-e-emparelhamento/hopcroft-karp.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{E \sqrt V}$

**Memória:** $\bigO{V + E}$

</div>

!!! dica "Dica"

    Kuhn costuma bastar para $V \le$ alguns milhares e é o mais rápido de digitar. Embaralhar a ordem dos vértices ou começar com um emparelhamento guloso deixa Kuhn bem mais rápido na prática. Para $V \approx 10^5$, use Hopcroft-Karp ou Dinic.

## Teorema de König, coberturas e conjuntos independentes

Uma **cobertura por vértices** é um conjunto de vértices que toca toda aresta. Cada aresta de um emparelhamento precisa de um vértice próprio na cobertura, então $|\text{cobertura}| \ge |\text{emparelhamento}|$ em qualquer grafo.

!!! teorema "Teorema 9.7 (König)"

    Num grafo bipartido, a cobertura mínima por vértices tem o mesmo tamanho que o emparelhamento máximo.

**Construção.** Depois do emparelhamento máximo, marque os vértices alcançáveis a partir dos livres da esquerda por caminhos alternantes (da esquerda para a direita por arestas livres, da direita para a esquerda pela aresta do emparelhamento). A cobertura é: esquerda *não* marcada $\cup$ direita marcada. Todo vértice da direita marcado está emparelhado (senão haveria caminho aumentante), e cada aresta do emparelhamento contribui com exatamente um vértice; toda aresta é coberta, pois uma aresta de um $u$ marcado leva a um $v$ marcado.

O complemento de uma cobertura é um **conjunto independente** (nenhuma aresta entre seus vértices). Logo, num bipartido, o conjunto independente máximo tem $V - |\text{emparelhamento máximo}|$ vértices.

## Cobertura de DAG por caminhos

Num DAG, quantos caminhos *disjuntos em vértices* são necessários para cobrir todos os vértices? Crie um bipartido com uma cópia de saída $u_{out}$ e uma de entrada $v_{in}$ de cada vértice, e uma aresta $u_{out} \to v_{in}$ para cada aresta $u \to v$. Cada aresta emparelhada “cola” dois vértices num mesmo caminho e diminui em 1 o número de caminhos, então a resposta é $n - |\text{emparelhamento máximo}|$. Se os caminhos podem compartilhar vértices, faça antes o fecho transitivo ($u \to v$ sempre que $v$ é alcançável de $u$); pelo teorema de **Dilworth**, isso dá também a maior *anticadeia* (conjunto de vértices dois a dois incomparáveis) de uma ordem parcial.

<a id="cod-konig" class="ancora"></a>

```cpp title="Código 9.6 · Cobertura mínima por vértices (König) e cobertura de DAG por caminhos"
--8<-- "09-fluxo-e-emparelhamento/konig.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{E \sqrt V}$

**Memória:** $\bigO{V + E}$

</div>

<!-- apostila:fim -->

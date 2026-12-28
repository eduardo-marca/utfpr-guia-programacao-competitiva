# Busca em largura (BFS)

<!-- animacao:bfs antes:cod-bfs -->

<!-- apostila:inicio -->

**Problema.** Num grafo não ponderado, qual o menor número de arestas de um caminho de $s$ até cada vértice?

!!! ideia "Ideia principal"

    Explore o grafo em “ondas”: primeiro $s$, depois todos os vizinhos de $s$ (distância 1), depois os vizinhos destes ainda não visitados (distância 2), e assim por diante. Uma fila garante que os vértices saem em ordem crescente de distância.

A **busca em largura** (BFS, *Breadth-First Search*) coloca $s$ numa fila com distância 0. Enquanto a fila não estiver vazia, retira o primeiro vértice $u$ e, para cada vizinho $v$ ainda não visitado, define $\mathit{dist}[v] = \mathit{dist}[u] + 1$, guarda $\mathit{pai}[v] = u$ e coloca $v$ no fim da fila.

<figure class="figura" markdown="span" id="fig-bfs">
![BFS a partir do vértice 0. Os vértices saem da fila camada por camada; as arestas grossas formam a árvore da BFS (cada vértice ligado a quem o descobriu). As outras só ligam vértices da mesma camada ou de camadas vizinhas.](../assets/figuras/07-grafos/bfs.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 7.2.</strong> BFS a partir do vértice 0. Os vértices saem da fila camada por camada; as arestas grossas formam a árvore da BFS (cada vértice ligado a quem o descobriu). As outras só ligam vértices da mesma camada ou de camadas vizinhas.</figcaption>
</figure>

**Correção.** Por indução, a fila sempre contém vértices com distâncias $d$ e $d + 1$, nessa ordem. Assim, todos os vértices à distância $d$ são retirados antes dos que estão a $d + 1$, e a primeira vez que um vértice é alcançado é por um caminho mínimo.

<a id="cod-bfs" class="ancora"></a>

```cpp title="Código 7.1 · BFS com várias origens e reconstrução do caminho"
--8<-- "07-grafos/bfs.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n}$

</div>

O vetor $\mathit{pai}$ forma a **árvore da BFS**: seguindo-o a partir de $t$ até a origem e invertendo, obtemos um caminho mínimo.

**Várias origens.** Para a distância de cada vértice até a origem *mais próxima* de um conjunto (por exemplo, a saída mais próxima, ou o monstro mais próximo), coloque todas as origens na fila com distância 0 antes de começar. É como se houvesse um vértice extra ligado a todas elas.

**BFS em grade.**

<a id="cod-bfs-grid" class="ancora"></a>

```cpp title="Código 7.2 · BFS em grade com vetores de direção"
--8<-- "07-grafos/bfs-grid.cpp"
```

## Flood fill: regiões de uma grade { #flood-fill }

**Problema.** Numa planta feita de paredes e pisos, quantas salas existem? E qual é a maior? Cada sala é uma componente conexa da grade, e o **flood fill** (“preenchimento por inundação”) marca uma componente por vez.

!!! ideia "Ideia principal"

    Percorra as células. Ao achar uma ainda sem região, comece uma região nova e faça uma busca a partir dela, numerando tudo o que alcançar. O número de buscas é o número de regiões.

O que muda de um problema para outro é só a pergunta “posso passar desta célula para a vizinha?”. No [Código 7.3](#cod-flood-fill), ela é uma função dada por quem chama:

-   **regiões da mesma cor:** as duas células têm o mesmo valor;

-   **paredes que ocupam células:** as duas são piso. As paredes viram regiões de uma célula, que ignoramos;

-   **paredes entre as células** (linhas desenhadas numa folha quadriculada): marque em duas matrizes os segmentos horizontais e verticais desenhados, e só passe se o segmento entre as duas células estiver livre.

<a id="cod-flood-fill" class="ancora"></a>

```cpp title="Código 7.3 · Flood fill com teste de passagem; regiões cercadas por linhas"
--8<-- "07-grafos/flood-fill.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n m}$

**Memória:** $\bigO{n m}$

</div>

!!! exemplo "Exemplo: Regiões de letras iguais"

    Na grade com as linhas `aab`, `abb` e `cca`, há quatro regiões, de tamanhos 3 (`a`), 3 (`b`), 2 (`c`) e 1 (o `a` do canto, separado dos outros três).

!!! dica "Dica"

    Para saber o que está *cercado*, deixe uma margem de uma célula em volta do desenho e inunde a partir dela: o que a inundação de fora não alcança está dentro. É assim que `maior_regiao_fechada` resolve o problema C da primeira fase de 2022.

!!! cuidado "Cuidado"

    -   Uma DFS recursiva numa grade $1000 \times 1000$ pode chegar a $10^6$ chamadas aninhadas e estourar a pilha. Use a fila.

    -   Marque a célula ao colocá-la na fila, e não ao retirá-la; senão ela entra várias vezes.

    -   Com 8 vizinhos, duas regiões que se tocam só na diagonal viram uma. Leia com atenção qual vizinhança o enunciado usa.

## BFS 0-1

Se as arestas têm peso 0 ou 1, a BFS comum não funciona, mas um `deque` resolve: ao relaxar uma aresta de peso 0, o vizinho tem a mesma distância de $u$ e entra na *frente*; com peso 1, entra no fim. O deque continua ordenado por distância, como a fila da BFS. Um vértice pode entrar mais de uma vez, mas só é melhorado quando a distância diminui, e o total continua $\bigO{n + m}$. É uma versão simplificada do algoritmo de Dijkstra ([Seção 7.5](menor-caminho.md)), sem o $\log$.

<a id="cod-bfs01" class="ancora"></a>

```cpp title="Código 7.4 · BFS 0-1"
--8<-- "07-grafos/bfs01.cpp"
```

!!! exemplo "Exemplo: Quantas paredes derrubar?"

    Num labirinto, qual o menor número de paredes a derrubar para ir de $A$ a $B$? Andar para uma célula livre custa 0 e para uma parede custa 1: é uma BFS 0-1 na grade.

<!-- apostila:fim -->

## Exemplos e detalhes

### A BFS em figuras

Considere o seguinte grafo:

![Grafo de exemplo com 10 vértices](../assets/imagens/dfs-bfs-reference.svg){ .diagrama }

Um algoritmo de BFS começaria a partir do vértice 0, visitando todos os vizinhos de 0 (como 1, 2 e 3) antes de avançar para os próximos níveis. O percurso resultante poderia ser algo como: 0 → 1 → 2 → 3 → 4 → 5 → 6 → 7 → 8 → 9. Ou seja, o algoritmo visita todos os vértices de um nível (a uma mesma distância) antes de passar para o próximo nível.

![Ordem de visita da BFS, camada por camada](../assets/imagens/bfs-example.svg){ .diagrama }

Perceba que a ordem que visitamos os vizinhos de um vértice pode variar dependendo da implementação, mas a característica principal da BFS é que ela explora todos os caminhos de um nível antes de avançar para o próximo nível. Portanto, outra ordem de visitação poderia ser: 0 → 3 → 2 → 1 → 5 → 4 → 6 → 9 → 8 → 7.

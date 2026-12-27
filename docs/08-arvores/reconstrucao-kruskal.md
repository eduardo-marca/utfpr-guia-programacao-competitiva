# Árvore de reconstrução de Kruskal

<!-- apostila:inicio -->

**Problema.** Um grafo tem pesos nas arestas. Responda muitas consultas dos tipos: “usando só arestas de peso até $W$, qual é a componente de $v$?” e “qual o menor $W$ que liga $u$ a $v$?”. A segunda se resolve com a maior aresta do caminho na AGM ([Código 8.5](lca.md#cod-lca-peso)), mas a primeira pede um *conjunto* de vértices.

!!! ideia "Ideia principal"

    As componentes que aparecem durante o Kruskal formam uma hierarquia: cada uma nasce da união de duas anteriores. Desenhe essa história como uma árvore. Cada componente de cada momento é uma subárvore dela, e, na ordem das folhas, um intervalo.

**Construção.** Comece com uma folha por vértice. Quando o Kruskal usa uma aresta de peso $w$ para unir duas componentes, crie um nó de peso $w$ cujos filhos são as raízes das duas. No fim há até $2n - 1$ nós, e o peso nunca diminui de um filho para o pai.

<figure class="figura" markdown="span" id="fig-reconstrucao-kruskal">
![Reconstrução do grafo da Figura 7.1. Os quadrados são uniões, com o peso da aresta; os círculos, os vértices. Com arestas de peso até 4, a componente do vértice 1 é a subárvore destacada: 0, 1, 2.](../assets/figuras/08-arvores/reconstrucao-kruskal.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 8.2.</strong> Reconstrução do grafo da [Figura 7.1](../07-grafos/conceitos.md#fig-exemplo). Os quadrados são uniões, com o peso da aresta; os círculos, os vértices. Com arestas de peso até $4$, a componente do vértice $1$ é a subárvore destacada: $\{0, 1, 2\}$.</figcaption>
</figure>

**Consultas.**

-   **Menor $W$ que liga $u$ e $v$:** o peso do LCA das duas folhas, porque é o nó criado no instante em que as componentes se juntaram.

-   **Componente de $v$ com limite $W$:** suba de $v$ enquanto o peso do pai for no máximo $W$. Como os pesos não diminuem na subida, binary lifting acha o último nó. As folhas abaixo dele são a componente.

Com as folhas numeradas da esquerda para a direita, a componente é um intervalo $[l, r)$. Qualquer estrutura sobre vetores ([Capítulo 5](../05-estruturas-de-dados/index.md)) responde então “o maior valor na componente”, “a soma” ou “quantos valores diferentes”.

<a id="cod-reconstrucao-kruskal" class="ancora"></a>

```cpp title="Código 8.7 · Árvore de reconstrução de Kruskal"
--8<-- "08-arvores/reconstrucao-kruskal.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{m \log m + n \log n} \text{ construção, } \bigO{\log n} \text{ por consulta}$

**Memória:** $\bigO{n \log n}$

</div>

!!! dica "Dica"

    -   O “peso” pode ser o *instante* em que a aresta aparece. Se as arestas só são apagadas, leia as operações de trás para a frente: a última apagada é a primeira a entrar (Codeforces 1416D).

    -   Para “arestas de peso *pelo menos* $W$”, troque os sinais.

    -   Para vértices com peso, use o maior peso dos extremos como peso da aresta.

!!! cuidado "Cuidado"

    A árvore tem $2n - 1$ nós: dimensione os vetores com $2n$. E ela pode ter altura $n - 1$ (um grafo em linha com pesos crescentes); por isso o código não usa recursão.

<!-- apostila:fim -->

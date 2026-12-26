# Árvore virtual

<!-- apostila:inicio -->

**Problema.** Numa árvore com $n$ vértices chegam $q$ consultas, cada uma com um conjunto de $k_i$ vértices importantes, e a soma dos $k_i$ é da ordem de $n$. Para cada consulta, qual o menor número de vértices *não* importantes a remover para que nenhum par de importantes continue conectado (CF *Kingdom and its Cities*)? Uma DP na árvore inteira resolve uma consulta em $\bigO{n}$, mas $\bigO{nq}$ é demais.

!!! ideia "Ideia principal"

    A DP só precisa dos vértices importantes e dos pontos onde os caminhos entre eles se ramificam, que são LCAs de pares. A **árvore virtual** (ou árvore auxiliar) tem só esses vértices, no máximo $2k - 1$, e liga cada um ao ancestral mais próximo que também está nela; os trechos sem ramificação viram arestas “comprimidas”. Rodamos a DP nela, em $\bigO{k}$.

<figure class="figura" markdown="span" id="fig-virtual">
![Uma árvore com os vértices importantes 6, 7, 8 e 9 em destaque (à esquerda) e a sua árvore virtual (à direita), com os LCAs 3, 1 e 0. As arestas sem rótulo têm comprimento 1; os vértices 2, 4 e 5 foram comprimidos.](../assets/figuras/08-arvores/virtual.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 8.2.</strong> Uma árvore com os vértices importantes 6, 7, 8 e 9 em destaque (à esquerda) e a sua árvore virtual (à direita), com os LCAs 3, 1 e 0. As arestas sem rótulo têm comprimento 1; os vértices 2, 4 e 5 foram comprimidos.</figcaption>
</figure>

A construção usa a ordem $tin$ do Euler tour ([Seção 8.2](euler-tour.md)) e o LCA:

1.  ordene os importantes por $tin$ e acrescente o LCA de cada par *vizinho* nessa ordem;

2.  ordene tudo por $tin$ de novo e remova repetições, obtendo $v_0, v_1, \ldots, v_{m-1}$;

3.  o pai de $v_i$ ($i \ge 1$) na árvore virtual é $\text{lca}(v_{i-1}, v_i)$, e $v_0$ é a raiz.

!!! teorema "Lema 8.3"

    O conjunto do passo 2 é fechado sob LCA, e o pai dado pelo passo 3 é o ancestral de $v_i$ mais próximo dentro do conjunto.

??? prova "Ideia da prova"

    Se $a_1, \ldots, a_k$ estão em ordem de $tin$, o LCA de $a_i$ e $a_j$ ($i < j$) é o mais raso dos $\text{lca}(a_t, a_{t+1})$ com $i \le t < j$: é o mesmo argumento do LCA por Euler tour e RMQ. Logo os LCAs de pares vizinhos já incluem os de todos os pares. Para o pai, seja $w = \text{lca}(v_{i-1}, v_i)$, que está no conjunto. Se houvesse um ancestral $u$ de $v_i$ no conjunto, abaixo de $w$, então $u$ não seria ancestral de $v_{i-1}$, e a subárvore de $u$ começaria depois de $v_{i-1}$ e antes de $v_i$ na ordem $tin$: $u$ ficaria entre os dois na lista, absurdo.

<a id="cod-arvore-virtual" class="ancora"></a>

```cpp title="Código 8.7 · Árvore virtual"
--8<-- "08-arvores/arvore-virtual.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{k \log n} \text{ por construção}$

**Memória:** $\bigO{n \log n} \text{ de pré-processamento}$

</div>

!!! exemplo "Exemplo: Kingdom and its Cities"

    Na árvore virtual, uma DP de baixo para cima conta quantos filhos de cada nó “levam” um importante até ele (por um caminho ainda não cortado). Num nó importante, cada filho que leva exige um corte (um vértice do caminho comprimido, que não é importante), e o nó passa a levar. Num nó não importante, com dois ou mais filhos que levam, removemos o próprio nó; com exatamente um, ele passa a levar. Se dois importantes são vizinhos na árvore original, a resposta é $-1$. Na [Figura 8.2](#fig-virtual), o vértice 3 recebe 6 e 7 e é removido; o 1 recebe só o 8 e o 0 recebe o 1 e o 9, e é removido: a resposta é 2.

<a id="cod-isolar-importantes" class="ancora"></a>

```cpp title="Código 8.8 · Árvore virtual: Kingdom and its Cities"
--8<-- "08-arvores/isolar-importantes.cpp"
```

!!! cuidado "Cuidado"

    -   Construa a estrutura de LCA e o Euler tour *uma vez*; por consulta, toque só nos $\bigO{k}$ nós da árvore virtual. Vetores de tamanho $n$ zerados a cada consulta tornam tudo $\bigO{nq}$ de novo.

    -   Lembre-se das arestas comprimidas: o comprimento de $(p, v)$ é $prof(v) - prof(p)$, e os vértices escondidos nela podem importar (como no corte do exemplo).

<!-- apostila:fim -->

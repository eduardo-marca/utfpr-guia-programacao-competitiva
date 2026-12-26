# Otimizações com bitset

<!-- apostila:inicio -->

Um `bitset<N>` guarda $N$ bits em palavras de 64 bits, e as operações `&`, `|`, `^`, `<<`, `>>` e `count()` processam 64 bits por instrução. Quando um algoritmo faz a mesma operação lógica sobre muitos índices de uma vez, reescrevê-lo com `bitset` divide o tempo por até 64: um $\bigO{n^2}$ com $n = 10^5$ ($10^{10}$ operações, lento demais) vira cerca de $1{,}6 \cdot 10^8$ operações de palavra.

**Somas de subconjuntos.** Na mochila booleana ([Seção 6.3](../06-programacao-dinamica/mochila.md)), “a soma $s$ é atingível” para todos os $s$ de uma vez é um `bitset`, e acrescentar o item $x$ é `b |= b << x` (cada soma $s$ gera $s + x$). São $\bigO{nS/64}$ operações. Se a soma total é $S$, há no máximo $\bigO{\sqrt S}$ valores distintos; agrupando repetições (troque três cópias de $v$ por uma de $v$ e uma de $2v$, repetidamente, até restarem no máximo duas de cada valor), o número de itens cai para $\bigO{\sqrt S}$ e o total para $\bigO{S\sqrt S / 64}$.

**Alcançabilidade em DAG.** Quantos vértices cada vértice alcança (CSES *Reachable Nodes*)? O conjunto alcançável de $v$ é $\{v\}$ unido aos conjuntos dos sucessores; processando em ordem topológica invertida, cada aresta custa uma operação de `|`. Um `bitset<N>` por vértice gasta $n^2/8$ bytes ($312$ MB para $n = 5 \cdot 10^4$). O código processa os destinos em blocos de 64, com um `ull` por vértice: o mesmo tempo, e memória linear.

<a id="cod-bitset" class="ancora"></a>

```cpp title="Código 16.10 · Somas de subconjuntos e alcançabilidade com bitset"
--8<-- "16-topicos-adicionais/bitset.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{nS/64} \text{ e } \bigO{n(n + m)/64}$

**Memória:** $\bigO{S/64} \text{ e } \bigO{n + m}$

</div>

!!! cuidado "Cuidado"

    -   O tamanho de um `bitset` é uma constante de compilação: declare o máximo do enunciado (e cuidado com `bitset` grande como variável local, que pode estourar a pilha; prefira global).

    -   `b << x` descarta os bits que passam de $N$: confira se o tamanho cobre a maior soma que interessa.

!!! exemplo "Exemplo: Contagem de triângulos"

    Com a matriz de adjacência em `bitset`, o número de triângulos que contêm a aresta $uv$ é `(adj[u] & adj[v]).count()`. Somando sobre as arestas e dividindo por 3, contamos todos os triângulos em $\bigO{n \cdot m / 64}$.

<!-- apostila:fim -->

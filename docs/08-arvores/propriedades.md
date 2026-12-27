# Propriedades e travessias

<!-- apostila:inicio -->

!!! definicao "Definição 8.1"

    Uma **árvore** é um grafo conexo e sem ciclos. Com $n$ vértices, isso equivale a ser conexo com $n - 1$ arestas, ou a ter exatamente um caminho simples entre cada par de vértices. Uma **floresta** é um grafo sem ciclos (cada componente é uma árvore).

Escolhendo uma **raiz** $r$, cada vértice $v \ne r$ passa a ter um *pai* (o vizinho no caminho até $r$) e os demais vizinhos viram *filhos*. A *profundidade* de $v$ é a distância até $r$, e a *subárvore* de $v$ é formada por $v$ e todos os seus descendentes.

Uma BFS a partir de $r$ calcula pais e profundidades e produz uma ordem em que todo pai aparece antes dos filhos. Percorrendo essa ordem de trás para frente, os filhos são processados antes do pai, o que basta para calcular tamanhos de subárvore e as DPs da [Seção 6.7](../06-programacao-dinamica/arvores.md) sem recursão.

## Diâmetro

O **diâmetro** é o maior caminho entre dois vértices (CSES *Tree Diameter*). Ele sai com duas BFS:

1.  a partir de um vértice qualquer $x$, encontre o vértice $a$ mais distante;

2.  a partir de $a$, encontre o mais distante $b$. O caminho $a$–$b$ é um diâmetro.

!!! teorema "Teorema 8.2"

    O vértice mais distante de qualquer vértice $x$ é uma ponta de algum diâmetro.

??? prova "Demonstração"

    Seja $u$–$v$ um diâmetro, $a$ o vértice mais distante de $x$ e $c$ o vértice do caminho $u$–$v$ mais próximo de $x$; os caminhos de $x$ até $u$ e até $v$ passam por $c$. Como $a$ é o mais distante,

    $$
    d(x, c) + d(c, a) \ge d(x, a) \ge d(x, u) = d(x, c) + d(c, u),
    $$

    logo $d(c, a) \ge d(c, u)$ e, do mesmo modo, $d(c, a) \ge d(c, v)$. O caminho de $c$ até $a$ sai de $c$ por no máximo um dos lados do caminho $u$–$v$; digamos que não pelo lado de $u$ (senão troque os nomes). Então $u$–$c$–$a$ é um caminho simples de comprimento $d(u, c) + d(c, a) \ge d(u, c) + d(c, v) = d(u, v)$: também é um diâmetro, com ponta $a$.

Em árvores com pesos *não negativos* nas arestas, a mesma ideia funciona trocando a BFS por uma DFS que soma os pesos. Com pesos negativos, use a DP em árvore: o maior caminho que tem $v$ como vértice mais alto junta as duas maiores “alturas” entre os filhos de $v$.

## Centro

A **excentricidade** de $v$ é a maior distância de $v$ a outro vértice, e o **centro** é o vértice (ou o par de vértices vizinhos) de excentricidade mínima. Como todo vértice tem um vértice mais distante numa ponta de um diâmetro, o centro é o meio do diâmetro: um vértice se o diâmetro tem comprimento par, dois se ímpar. Enraizar no centro minimiza a altura da árvore, o que é útil, por exemplo, para testar se duas árvores são isomorfas ([Seção 8.11](isomorfismo.md)).

<a id="cod-arvore" class="ancora"></a>

```cpp title="Código 8.1 · Enraizamento, distâncias, diâmetro e centro"
--8<-- "08-arvores/arvore.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

<!-- apostila:fim -->

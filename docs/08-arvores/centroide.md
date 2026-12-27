# Decomposição em centroides

<!-- apostila:inicio -->

**Problema.** Contar os pares de vértices à distância exatamente $k$ (Fixed-Length Paths I, CSES). Para uma raiz fixa, é fácil contar os caminhos que *passam por ela*: basta combinar as profundidades das suas subárvores. O problema são os outros caminhos.

!!! definicao "Definição 8.6"

    Um **centroide** de uma árvore com $n$ vértices é um vértice cuja remoção deixa componentes com no máximo $n/2$ vértices cada.

Toda árvore tem um centroide (e no máximo dois). Para achá-lo, comece em qualquer vértice e, enquanto algum vizinho tiver do seu lado mais de $n/2$ vértices, ande para esse vizinho; o lado pesado diminui a cada passo, então o processo para. Não confunda com o *centro* ([Seção 8.1](propriedades.md)), que minimiza distâncias, não tamanhos.

!!! ideia "Ideia principal"

    Escolha o centroide $c$, resolva os caminhos que passam por $c$ e remova $c$. Os caminhos restantes estão inteiros dentro de algum dos componentes, que são resolvidos recursivamente. Como cada componente tem no máximo metade dos vértices, a recursão tem profundidade $\le \log_2 n$.

Cada vértice aparece em um componente por nível da recursão, e cada nível processa seus componentes em tempo linear, então o total é $\bigO{n \log n}$ (vezes o custo de combinar os caminhos de cada centroide). Nos caminhos com $k$ arestas, para cada subárvore de $c$, uma BFS calcula as distâncias até $c$; cada vértice à distância $d$ forma par com os $\mathit{cnt}[k - d]$ vértices das subárvores anteriores (o próprio $c$ conta como distância 0), e só depois a subárvore é acrescentada a $\mathit{cnt}$, para não contar pares da mesma subárvore, cujo caminho não passa por $c$.

<a id="cod-caminhos-k" class="ancora"></a>

```cpp title="Código 8.14 · Caminhos de comprimento k por decomposição em centroides"
--8<-- "08-arvores/caminhos-k.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

**Árvore de centroides.** Ligando cada centroide ao centroide do nível anterior que o separou, obtemos a **árvore de centroides**, de altura $\bigO{\log n}$. Sua propriedade central: para quaisquer $u$ e $v$, o caminho entre eles na árvore original passa pelo LCA de $u$ e $v$ na árvore de centroides (é o centroide que os separou). Assim, toda pergunta sobre caminhos que saem de $v$ pode ser dividida entre os $\bigO{\log n}$ ancestrais de $v$ na árvore de centroides, desde que cada um guarde a distância até $v$.

!!! exemplo "Exemplo: Xenia and Tree, Codeforces 342E"

    Operações: pintar um vértice de vermelho e perguntar a distância de $v$ ao vértice vermelho mais próximo. Cada centroide $a$ guarda $\mathit{melhor}[a]$, a menor distância de $a$ a um vértice vermelho do seu componente. Pintar $v$ atualiza $\mathit{melhor}[a] \gets \min(\mathit{melhor}[a], d(a, v))$ para os ancestrais $a$ de $v$; a resposta para $v$ é o mínimo de $\mathit{melhor}[a] + d(a, v)$ entre eles. As distâncias $d(a, v)$ são calculadas uma vez, na construção, com uma BFS por centroide.

<a id="cod-centroide" class="ancora"></a>

```cpp title="Código 8.15 · Árvore de centroides (com o exemplo Xenia and Tree)"
--8<-- "08-arvores/centroide.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n} \text{ construção},\ \bigO{\log n} \text{ por operação}$

**Memória:** $\bigO{n \log n}$

</div>

!!! cuidado "Cuidado"

    -   Dentro de cada componente, nunca atravesse vértices já removidos: todas as buscas testam `rem[w]`.

    -   Os tamanhos das subárvores devem ser recalculados em cada componente: os da árvore original não servem depois das remoções.

    -   O código evita recursão profunda: as buscas são BFS, e a recursão da construção tem profundidade $\bigO{\log n}$.

<!-- apostila:fim -->

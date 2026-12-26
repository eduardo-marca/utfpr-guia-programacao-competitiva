# Rotating calipers

<!-- apostila:inicio -->

**Problema.** Dados $n$ pontos, qual o maior par de distâncias entre eles? Testar todos os pares custa $\bigO{n^2}$.

!!! ideia "Ideia principal"

    O par mais distante está no fecho convexo e é *antípoda*: existem duas retas paralelas, uma por cada ponto, com todo o polígono entre elas. Girando um “paquímetro” (*calipers*) em volta do fecho, cada aresta tem um vértice mais distante, e esse vértice só avança conforme a aresta avança.

Para a aresta $h_i h_{i+1}$, o vértice mais distante da reta da aresta é o que maximiza a área (o produto vetorial) do triângulo $h_i h_{i+1} h_j$. Ao passar para a aresta seguinte, o ponto mais distante nunca volta: um ponteiro $j$ avança no total $\bigO{n}$ vezes, como em dois ponteiros ([Seção 3.4](../03-tecnicas-fundamentais/dois-ponteiros.md)). Para cada aresta, comparamos $h_j$ com as duas pontas da aresta.

A mesma varredura dá a **largura mínima** (a menor distância entre duas retas paralelas que contêm os pontos entre elas): uma das retas sempre contém uma aresta do fecho, e a largura naquela direção é a altura do vértice mais distante.

<a id="cod-calipers" class="ancora"></a>

```cpp title="Código 15.7 · Rotating calipers: diâmetro e largura mínima"
--8<-- "15-geometria/calipers.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n} \text{ (o fecho)}, \bigO{n} \text{ a varredura}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Para o maior par de distâncias *Manhattan* não é preciso geometria: $|x_1 - x_2| + |y_1 - y_2| = \max$ das quatro combinações $\pm(x_1 - x_2) \pm (y_1 - y_2)$, então basta o máximo e o mínimo de $x + y$ e de $x - y$.

<!-- apostila:fim -->

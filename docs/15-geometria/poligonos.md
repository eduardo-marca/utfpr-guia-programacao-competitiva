# Polígonos

<!-- apostila:inicio -->

Um polígono é dado pela lista dos seus vértices $P_0, P_1, \ldots, P_{n-1}$ em ordem (horária ou anti-horária), com a aresta $P_{n-1} P_0$ fechando o contorno. Supomos que é **simples**: as arestas só se tocam nas pontas consecutivas.

**Área: fórmula do laço.** Somando os produtos vetoriais dos vértices consecutivos,

$$
2A = \sum_{i=0}^{n-1} P_i \times P_{i+1} \qquad (P_n = P_0),
$$

obtemos o dobro da área *com sinal*: positiva se os vértices estão em sentido anti-horário e negativa se horário. A ideia é somar as áreas com sinal dos triângulos $O P_i P_{i+1}$, com $O$ a origem: as partes fora do polígono aparecem uma vez com cada sinal e se cancelam. Com coordenadas inteiras, $2A$ é inteiro: trabalhe com ele e divida por 2 só na hora de imprimir.

**Teorema de Pick.** Num polígono simples com vértices inteiros, com $I$ pontos inteiros no interior e $B$ na borda,

$$
A = I + \frac{B}{2} - 1.
$$

Uma aresta de $(x_1, y_1)$ a $(x_2, y_2)$ contém $\mdc(|x_2 - x_1|, |y_2 - y_1|)$ pontos inteiros, sem contar uma das pontas; somando todas as arestas, obtemos $B$, e então $I = (2A - B + 2) / 2$ (CSES *Polygon Lattice Points*).

**Ponto em polígono.** Trace uma semirreta horizontal a partir de $Q$ para a direita: $Q$ está dentro se e somente se ela cruza a borda um número ímpar de vezes. Para contar os cruzamentos sem ambiguidade quando a semirreta passa por um vértice, cada aresta é tratada como semiaberta em $y$ (inclui a ponta de baixo e exclui a de cima). A aresta de $a$ (embaixo) a $b$ (em cima) é cruzada se $a_y \le Q_y < b_y$ e $Q$ está à esquerda dela ($\mathrm{ccw}(a, b, Q) > 0$). Antes, testamos se $Q$ está na própria aresta. O custo é $\bigO{n}$ por consulta.

**Ponto em polígono convexo em $\bigO{\log n}$.** Se o polígono é convexo e anti-horário, os triângulos $P_0 P_i P_{i+1}$ formam um “leque” que o cobre. Com busca binária no ângulo (o maior $i$ com $\mathrm{ccw}(P_0, P_i, Q) \ge 0$), encontramos o único triângulo que pode conter $Q$ e fazemos um último teste de orientação. É o que se usa com muitas consultas (CF *Polygons*, 166B).

**Centroide.** O centro de massa de uma placa com a forma do polígono é a média dos centroides dos triângulos $O P_i P_{i+1}$, ponderada pelas áreas com sinal: $C = \frac{1}{6A} \sum (P_i + P_{i+1}) (P_i \times P_{i+1})$.

<a id="cod-poligono" class="ancora"></a>

```cpp title="Código 15.6 · Área, Pick, ponto em polígono e centroide"
--8<-- "15-geometria/poligono.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ (convexo: } \bigO{\log n} \text{ por consulta)}$

**Memória:** $\bigO{1}$

</div>

!!! exemplo "Exemplo: Triângulo $(0,0)$, $(4,0)$, $(0,3)$"

    Os produtos vetoriais dos vértices consecutivos são $(0,0) \times (4,0) = 0$, $(4,0) \times (0,3) = 12$ e $(0,3) \times (0,0) = 0$, então $2A = 12$ e $A = 6$. Na borda: $\mdc(4, 0) + \mdc(4, 3) + \mdc(0, 3) = 4 + 1 + 3 = 8$. Pelo teorema de Pick, $I = (12 - 8 + 2)/2 = 3$: os pontos $(1,1)$, $(2,1)$ e $(1,2)$.

<!-- apostila:fim -->

## Exemplos e detalhes

### Número de enrolamento

Outra formulação soma `+1` quando uma aresta cruza o raio para cima à esquerda do ponto e `-1` quando cruza para baixo. O número de enrolamento é zero fora e não zero dentro. Ele é especialmente útil quando a orientação das bordas importa ou quando se trabalha com curvas orientadas.

Para um polígono simples, paridade e número de enrolamento concordam sobre estar dentro; ray casting costuma ser mais simples de implementar.

### Muitas consultas num polígono convexo

Para muitas consultas no mesmo polígono convexo, `O(n)` por ponto pode ser caro. Com vértices em ordem anti-horária e um vértice fixo `P₀`:

1. rejeite pontos fora do leque entre as arestas `P₀P₁` e `P₀P_{n-1}`;
2. faça busca binária para achar o setor triangular `P₀P_iP_{i+1}` que contém a direção da consulta;
3. teste se o ponto está nesse triângulo.

O pré-processamento é só garantir a orientação e escolher um vértice; cada consulta custa $O(\log n)$. A fronteira continua exigindo testes de segmento.

!!! cuidado "Ray casting supõe polígono simples"
    Em polígonos auto-intersectantes, "dentro" pode depender da regra de preenchimento escolhida (paridade ou winding number). Leia a definição do problema antes de aplicar este código.

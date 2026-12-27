# Soma de Minkowski

<!-- apostila:inicio -->

**Problema.** Um robô com a forma de um polígono convexo anda, sem girar, entre obstáculos convexos. Em que posições ele bate? E qual é a distância entre dois polígonos convexos? As duas perguntas comparam *todos* os pontos de um polígono com *todos* os do outro.

!!! definicao "Definição 15.1"

    A **soma de Minkowski** de dois conjuntos $P$ e $Q$ do plano é $P + Q = \{a + b : a \in P,\ b \in Q\}$.

Some a cada ponto de $P$ uma cópia inteira de $Q$: a soma é a região varrida quando $Q$ desliza com a sua origem percorrendo $P$. Se os dois são polígonos convexos, a soma também é.

!!! ideia "Ideia principal"

    As arestas de $P + Q$ são as arestas de $P$ e as de $Q$, juntas e em ordem de ângulo. Como as de cada polígono já estão nessa ordem, basta *intercalar* as duas listas, como no merge sort.

**Por que funciona.** O ponto de $P + Q$ mais distante numa direção $d$ é a soma do mais distante de $P$ com o mais distante de $Q$ em $d$, porque $(a + b) \cdot d = a \cdot d + b \cdot d$ e as duas parcelas se maximizam separadamente. Gire $d$ uma volta completa: o extremo de $P$ muda só quando $d$ passa pela normal de uma aresta de $P$, e nesse momento a soma anda exatamente essa aresta. O mesmo vale para $Q$. Se duas arestas são paralelas e de mesmo sentido, a soma anda as duas de uma vez, e elas formam uma única aresta mais comprida.

<figure class="figura" markdown="span" id="fig-minkowski">
![Triângulo (0,0), (2,0), (0,2) mais quadrado de lado 1. São 3 + 4 arestas, e dois pares são paralelos e de mesmo sentido (o de baixo e o da esquerda): a soma tem 5 lados. Tracejado: P e as cópias de Q em dois dos seus vértices.](../assets/figuras/15-geometria/minkowski.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 15.5.</strong> Triângulo $(0,0)$, $(2,0)$, $(0,2)$ mais quadrado de lado 1. São $3 + 4$ arestas, e dois pares são paralelos e de mesmo sentido (o de baixo e o da esquerda): a soma tem 5 lados. Tracejado: $P$ e as cópias de $Q$ em dois dos seus vértices.</figcaption>
</figure>

**Algoritmo.** Comece os dois polígonos no vértice mais baixo (o mais à esquerda, se houver empate): a soma desses dois é o mais baixo de $P + Q$. Depois compare as arestas atuais com o produto vetorial. Se for positivo, a de $P$ vem antes; se for negativo, a de $Q$; se for zero, avance nas duas.

<a id="cod-minkowski" class="ancora"></a>

```cpp title="Código 15.9 · Soma de Minkowski e distância entre polígonos convexos"
--8<-- "15-geometria/minkowski.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

**Diferença: colisão e distância.** Seja $-Q$ o polígono $Q$ refletido na origem. Os pontos de $P + (-Q)$ são as diferenças $a - b$, então:

-   $P$ e $Q$ têm um ponto em comum se e somente se a origem está em $P + (-Q)$;

-   a distância entre $P$ e $Q$ é a distância da origem a $P + (-Q)$;

-   se $Q$ é transladado por um vetor $t$, ele toca $P$ se e somente se $t \in P + (-Q)$. Com o ponto em polígono convexo ([Seção 15.6](poligonos.md)), cada translação é testada em $\bigO{\log (n + m)}$.

!!! exemplo "Exemplo: Ponto médio de dois polígonos"

    Dado um ponto $C$, existem $a \in P$ e $b \in Q$ com $C$ no meio do segmento $ab$? A condição é $2C = a + b$, isto é, $2C \in P + Q$: uma soma feita uma vez e uma consulta logarítmica por ponto. Multiplicar por 2, em vez de dividir a soma, mantém tudo em inteiros. Essa é a base do problema G da Final Brasileira de 2022.

!!! cuidado "Cuidado"

    -   Os dois polígonos precisam ser convexos e estar em ordem anti-horária. Na dúvida, passe-os antes pelo fecho convexo ([Código 15.7](fecho-convexo.md#cod-fecho)). Para polígonos não convexos, a soma é bem mais complicada; divida-os em partes convexas.

    -   As coordenadas da soma chegam ao dobro das originais, e os produtos vetoriais, a quatro vezes: confira o estouro.

<!-- apostila:fim -->

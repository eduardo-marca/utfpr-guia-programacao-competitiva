# Pontos e vetores

<!-- apostila:inicio -->

Um ponto $P = (x, y)$ e o vetor que vai da origem até ele são representados pelo mesmo *struct*. O vetor de $A$ até $B$ é $B - A$. O [Código 15.1](#cod-ponto) é um *template*: `Pt<ll>` para contas exatas com coordenadas inteiras e `Pt<ld>` para ponto flutuante.

## Produto escalar e produto vetorial

Para $u = (u_x, u_y)$ e $v = (v_x, v_y)$, com $\theta$ o ângulo de $u$ até $v$ (no sentido anti-horário):

$$
\begin{aligned}
u \cdot v    &= u_x v_x + u_y v_y = |u|\,|v| \cos\theta, \\
u \times v   &= u_x v_y - u_y v_x = |u|\,|v| \sin\theta.
\end{aligned}
$$

-   O **produto escalar** `dot` é positivo se o ângulo é agudo, zero se os vetores são perpendiculares e negativo se é obtuso. $u \cdot u = |u|^2$, e a projeção de $v$ na direção de $u$ tem comprimento $u \cdot v / |u|$.

-   O **produto vetorial** `cross` (na verdade, a componente $z$ do produto vetorial em 3D) é positivo se $v$ está à *esquerda* de $u$ (giro anti-horário), negativo se está à direita e zero se são paralelos. Em módulo, é a área do paralelogramo formado por $u$ e $v$, o dobro da área do triângulo.

## Orientação

<figure class="figura" markdown="span" id="fig-ccw">
![Orientação de C em relação à reta orientada A → B.](../assets/figuras/15-geometria/ccw.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 15.1.</strong> Orientação de $C$ em relação à reta orientada $A \to B$.</figcaption>
</figure>

A primitiva mais importante é $\mathrm{ccw}(A, B, C) = \operatorname{sgn}\big((B - A) \times (C - A)\big)$: $+1$ se $C$ está à esquerda da reta orientada $A \to B$ (os três pontos estão em sentido anti-horário, *counterclockwise*), $-1$ se está à direita e $0$ se os três são colineares ([Figura 15.1](#fig-ccw)). Quase todos os algoritmos deste capítulo são sequências de testes `ccw`.

<a id="cod-ponto" class="ancora"></a>

```cpp title="Código 15.1 · Ponto/vetor, produtos escalar e vetorial, orientação"
--8<-- "15-geometria/ponto.cpp"
```

**Ângulos, rotação e distâncias.**

-   A distância entre $A$ e $B$ é $|B - A|$ (`(b - a).len()`); para comparar distâncias, use `norm2`, que é exato.

-   Rotacionar $p$ por $\theta$ no sentido anti-horário: $(x \cos\theta - y \sin\theta,\ x \sin\theta + y \cos\theta)$. A rotação de $90^\circ$ é exata: $(x, y) \mapsto (-y, x)$ (`perp`).

-   O ângulo orientado de $u$ até $v$ é $\operatorname{atan2}(u \times v,\ u \cdot v)$, que é mais preciso que $\arccos$ do produto escalar normalizado.

-   O ângulo polar de um ponto é `atan2l(y, x)`, em $(-\pi, \pi]$.

!!! cuidado "Cuidado"

    Para *ordenar* pontos por ângulo com coordenadas inteiras, não use `atan2`: pontos com ângulos muito próximos podem ficar na ordem errada. Separe os pontos em dois semiplanos (acima ou abaixo do eixo $x$) e, dentro de cada um, compare com o produto vetorial.

## Distância de Manhattan e a rotação de 45 graus { #manhattan }

Na **distância de Manhattan**, $\abs{\Delta x} + \abs{\Delta y}$, os pontos a distância até $D$ de um centro formam um *losango*, que é ruim para prefixos, varreduras e segment trees. Na **distância de Chebyshev**, $\max(\abs{\Delta x}, \abs{\Delta y})$, eles formam um *quadrado* alinhado aos eixos.

!!! ideia "Ideia principal"

    Troque $(x, y)$ por $(u, v) = (x + y,\ x - y)$: Manhattan em $(x, y)$ é Chebyshev em $(u, v)$, e o losango vira um quadrado de lado $2D$.

A identidade por trás disso é $\abs{a} + \abs{b} = \max(\abs{a + b}, \abs{a - b})$: o lado direito escolhe os sinais que fazem as duas parcelas somarem. Com $a = \Delta x$ e $b = \Delta y$, os termos são $\abs{\Delta u}$ e $\abs{\Delta v}$. A transformação é uma rotação de $45^\circ$ com um espelhamento e um aumento de $\sqrt 2$, e a volta é $x = (u + v)/2$, $y = (u - v)/2$.

<figure class="figura" markdown="span" id="fig-manhattan">
![O losango de Manhattan vira um quadrado alinhado aos eixos. O ponto (1, 1), na borda, vai para (2, 0), também na borda.](../assets/figuras/15-geometria/manhattan.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 15.2.</strong> O losango de Manhattan vira um quadrado alinhado aos eixos. O ponto $(1, 1)$, na borda, vai para $(2, 0)$, também na borda.</figcaption>
</figure>

<a id="cod-manhattan" class="ancora"></a>

```cpp title="Código 15.2 · Rotação de 45 graus: par mais distante e centro em Manhattan"
--8<-- "15-geometria/manhattan.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{1}$

</div>

**O que fica fácil.**

-   **Par mais distante:** o maior entre $\max u - \min u$ e $\max v - \min v$. É $\bigO{n}$, sem fecho convexo (CSES *Maximum Manhattan Distances*).

-   **Contar pontos a distância até $D$:** é a contagem num retângulo em $(u, v)$, com soma de prefixo em duas dimensões ou varredura com Fenwick tree.

-   **Interseção de losangos:** vira interseção de retângulos, uma conta em cada coordenada. É o que dá o ponto que minimiza a *maior* distância (`centro_manhattan`). Para a *soma* das distâncias, não é preciso girar: use a mediana ([Seção 4.4.4](../04-paradigmas/gulosos.md#mediana)).

!!! cuidado "Cuidado"

    -   $u$ e $v$ têm sempre a mesma paridade. Um ponto inteiro $(u, v)$ de paridades diferentes não corresponde a nenhum $(x, y)$ inteiro; ao escolher um ponto no plano girado, confira isso.

    -   $u$ e $v$ podem ser negativos e têm o dobro da amplitude: ajuste o deslocamento e o tamanho das matrizes.

<!-- apostila:fim -->

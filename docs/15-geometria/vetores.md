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

<!-- apostila:fim -->

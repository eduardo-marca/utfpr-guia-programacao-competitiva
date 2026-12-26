# Representações e conversões

<!-- apostila:inicio -->

O mesmo objeto geométrico pode ser escrito de várias formas, e cada operação fica simples numa delas: testar de que lado um ponto está é fácil com dois pontos ou com a equação geral; resolver um sistema de duas retas é fácil com a equação geral; desenhar ou percorrer uma reta é fácil com a forma paramétrica. Saber *chegar* a cada forma e *converter* entre elas evita decorar uma fórmula para cada combinação: todas as conversões abaixo são só álgebra a partir de uma definição.

## Pontos e ângulos

**Cartesianas e polares.** Um ponto (ou vetor) pode ser dado por $(x, y)$ ou por sua distância à origem $r$ e seu ângulo $\theta$ com o eixo $x$, as **coordenadas polares**. Da definição de seno e cosseno,

$$
(r, \theta) \mapsto (r\cos\theta,\ r\sin\theta), \qquad
(x, y) \mapsto \left(\sqrt{x^2 + y^2},\ \operatorname{atan2}(y, x)\right).
$$

A volta usa `atan2(y, x)` e nunca `atan(y / x)`: este divide por zero quando $x = 0$ e não distingue $(1, 1)$ de $(-1, -1)$, que têm a mesma razão $y/x$ ([Seção 15.5](trigonometria.md)).

**Graus, radianos e inclinação.** Em C++ os ângulos são sempre em radianos: $\theta_{\text{rad}} = \theta_{\text{graus}} \cdot \pi / 180$. Uma direção pode ser dada por um vetor $v$, por um ângulo $\theta = \operatorname{atan2}(v_y, v_x)$ ou por uma inclinação $m = \tan\theta = v_y / v_x$. O vetor é a forma mais segura: a inclinação não existe para retas verticais e o ângulo traz erro de arredondamento. De um ângulo, volte ao vetor com $(\cos\theta, \sin\theta)$.

## Formas da reta

A [Figura 15.2](#fig-formas-reta) mostra uma mesma reta em todas as formas usuais. Cada uma é uma maneira de dizer “os pontos $X$ que satisfazem…”:

<figure class="figura" markdown="span" id="fig-formas-reta">
![A reta x + 2y = 4: passa por A = (-1, \frac52) e B = (3, \frac12), tem direção v = B - A = (4, -2), normal n = (1, 2), corta os eixos em p = 4 e q = 2 e está a distância d = 4/√5 da origem, com P_0 o ponto mais próximo dela.](../assets/figuras/15-geometria/formas-reta.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 15.2.</strong> A reta $x + 2y = 4$: passa por $A = (-1, \frac{5}{2})$ e $B = (3, \frac{1}{2})$, tem direção $v = B - A = (4, -2)$, normal $n = (1, 2)$, corta os eixos em $p = 4$ e $q = 2$ e está a distância $d = 4/\sqrt{5}$ da origem, com $P_0$ o ponto mais próximo dela.</figcaption>
</figure>

-   **Dois pontos $A \ne B$.** $X$ está na reta se e somente se $(B - A) \times (X - A) = 0$. É a forma do [Código 15.2](retas-segmentos.md#cod-segmentos): exata com inteiros e boa para testes de orientação.

-   **Paramétrica (ponto e direção).** $X = A + t\,v$, com $t$ real e $v \ne 0$. Com $v = B - A$, $t = 0$ dá $A$ e $t = 1$ dá $B$; restringir $t$ a $[0, 1]$ dá o segmento e $t \ge 0$, a semirreta. É a forma de percorrer a reta e de parametrizar interseções.

-   **Geral.** $ax + by = c$, com $(a, b) \ne (0, 0)$. O vetor $n = (a, b)$ é *normal* (perpendicular) à reta, e $(b, -a)$ é uma direção. Multiplicar $a$, $b$ e $c$ pela mesma constante não muda a reta. Muitos textos escrevem $ax + by + c = 0$: é a mesma coisa com o sinal de $c$ trocado.

-   **Reduzida.** $y = mx + k$: $m$ é a inclinação e $k$, o ponto em que a reta corta o eixo $y$. Não representa retas verticais e, com inclinações grandes, perde precisão. Evite-a em código.

-   **Segmentária.** $\frac{x}{p} + \frac{y}{q} = 1$: corta os eixos em $(p, 0)$ e $(0, q)$. Útil quando o enunciado dá os interceptos; não representa retas pela origem nem paralelas a um eixo.

-   **Normal (de Hesse).** $x\cos\varphi + y\sin\varphi = d$, com $d \ge 0$: a reta é perpendicular ao vetor unitário de ângulo $\varphi$ e está a distância $d$ da origem. É a forma geral com $a^2 + b^2 = 1$, e nela $ax_0 + by_0 - c$ é a *distância com sinal* do ponto $(x_0, y_0)$ à reta.

**Como chegar à forma geral.** Partindo de dois pontos, a condição $(B - A) \times (X - A) = 0$ com $v = B - A$ se expande em

$$
v_x (y - A_y) - v_y (x - A_x) = 0
\iff \underbrace{(-v_y)}_{a}\,x + \underbrace{v_x}_{b}\,y
= \underbrace{v_x A_y - v_y A_x}_{c = v \times A}.
$$

Para o exemplo da figura, $v = (4, -2)$ dá $2x + 4y = 8$, ou seja, $x + 2y = 4$. As outras conversões saem do mesmo jeito:

| **De** | **Para** | **Como** |
|---|---|---|
| dois pontos $A$, $B$ | paramétrica | $X = A + t(B - A)$ |
| paramétrica $A + tv$ | geral | $a = -v_y$, $b = v_x$, $c = v \times A$ |
| geral | paramétrica | $P_0 = \frac{c}{a^2 + b^2}(a, b)$,  $v = (b, -a)$ |
| geral | reduzida | $m = -a/b$,  $k = c/b$  (só se $b \ne 0$) |
| reduzida | geral | $a = m$,  $b = -1$,  $c = -k$ |
| segmentária | geral | $a = q$,  $b = p$,  $c = pq$ |
| geral | normal | divida $a$, $b$ e $c$ por $\sqrt{a^2 + b^2}$ (e troque todos os sinais se $c < 0$) |
| ângulo $\theta$ e ponto $A$ | paramétrica | $v = (\cos\theta, \sin\theta)$ |

No exemplo, a reduzida é $y = -\frac{x}{2} + 2$, a segmentária $\frac{x}{4} + \frac{y}{2} = 1$ e a normal $\frac{x + 2y}{\sqrt 5} = \frac{4}{\sqrt 5}$, com $d = 4/\sqrt5$, e $P_0 = \frac{4}{5}(1, 2) = (0{,}8;\ 1{,}6)$.

**Operações na forma geral.**

-   **Lado de um ponto:** o sinal de $ax_0 + by_0 - c$. Com a reta construída de $A$ para $B$ como acima, é positivo à esquerda de $A \to B$, igual ao `ccw` ([Seção 15.2](vetores.md)).

-   **Distância:** $\frac{|ax_0 + by_0 - c|}{\sqrt{a^2 + b^2}}$.

-   **Interseção:** o sistema $a_1 x + b_1 y = c_1$, $a_2 x + b_2 y = c_2$ pela regra de Cramer:

    $$
    x = \frac{c_1 b_2 - c_2 b_1}{\Delta}, \quad
    y = \frac{a_1 c_2 - a_2 c_1}{\Delta}, \quad
    \Delta = a_1 b_2 - a_2 b_1.
    $$

    $\Delta = 0$ se e somente se as retas são paralelas (ou iguais).

-   **Paralela por $P$:** mesmos $a$ e $b$, com $c = aP_x + bP_y$. **Perpendicular por $P$:** a reta por $P$ com direção $(a, b)$.

-   **Mediatriz de $PQ$:** os pontos equidistantes de $P$ e $Q$. De $|X - P|^2 = |X - Q|^2$, os termos $|X|^2$ se cancelam e sobra a reta $2(Q - P) \cdot X = |Q|^2 - |P|^2$, exata com inteiros. Duas mediatrizes de um triângulo se cruzam no circuncentro.

**Forma canônica.** Para *contar retas distintas* (por exemplo, quantas retas passam por pelo menos dois de $n$ pontos inteiros, ou qual reta contém mais pontos), cada reta precisa de uma chave única. Com coordenadas inteiras, $a$, $b$ e $c$ são inteiros: divida-os pelo $\mdc(|a|, |b|, |c|)$ e fixe o sinal (o primeiro de $a$, $b$ não nulo positivo). Duas retas são iguais se e somente se suas formas canônicas são iguais, e elas podem ir num `set` ou num `map`. Nunca use a inclinação em `double` como chave.

<a id="cod-formas" class="ancora"></a>

```cpp title="Código 15.3 · Formas da reta, conversões e círculo pela equação geral"
--8<-- "15-geometria/formas.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{1} \text{ por operação}$

**Memória:** $\bigO{1}$

</div>

## Formas do círculo

-   **Centro e raio.** $|X - C| = r$, ou $(x - x_c)^2 + (y - y_c)^2 = r^2$: a forma do [Código 15.12](circulos.md#cod-circulos).

-   **Equação geral.** $x^2 + y^2 + Dx + Ey + F = 0$. Completando quadrados, $\left(x + \frac{D}{2}\right)^2 + \left(y + \frac{E}{2}\right)^2 = \frac{D^2 + E^2}{4} - F$: o centro é $\left(-\frac{D}{2}, -\frac{E}{2}\right)$ e $r^2 = \frac{D^2 + E^2}{4} - F$, que precisa ser positivo. Na volta, $D = -2x_c$, $E = -2y_c$ e $F = x_c^2 + y_c^2 - r^2$. Subtrair as equações gerais de dois círculos elimina $x^2 + y^2$ e dá a reta que contém os pontos de interseção (o *eixo radical*).

-   **Três pontos.** Não colineares, determinam um único círculo, o circuncírculo: o centro é o encontro de duas mediatrizes ([Código 15.12](circulos.md#cod-circulos)).

-   **Diâmetro $PQ$.** Centro $\frac{P + Q}{2}$ e raio $\frac{|P - Q|}{2}$.

-   **Paramétrica.** $X = C + r(\cos t, \sin t)$, com $t \in [0, 2\pi)$: o ponto do círculo no ângulo $t$, usado para percorrer o círculo ou para achar o ângulo de um ponto do círculo com $t = \operatorname{atan2}(X_y - C_y,\ X_x - C_x)$.

<!-- apostila:fim -->

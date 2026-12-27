# Círculos

<!-- apostila:inicio -->

Um círculo é dado pelo centro $c$ e raio $r$. Aqui, as contas envolvem raízes quadradas, então usamos `Pt<ld>` e a tolerância `EPS` ([Seção 15.1](precisao.md)).

**Círculo e reta.** Projete o centro na reta, obtendo $p$ a distância $h$ do centro. Se $h > r$, não há interseção; se $h = r$, a reta é tangente em $p$; senão, os pontos são $p \pm w$, em que $w$ tem a direção da reta e comprimento $\sqrt{r^2 - h^2}$.

**Dois círculos.** Com centros a distância $d$, há interseção se e somente se $|r_1 - r_2| \le d \le r_1 + r_2$. Os pontos estão na corda perpendicular à reta dos centros, a distância $a = \frac{r_1^2 - r_2^2 + d^2}{2d}$ do primeiro centro (subtraindo as equações dos dois círculos), e a meia corda mede $\sqrt{r_1^2 - a^2}$.

**Tangentes por um ponto.** De um ponto $p$ fora do círculo saem duas tangentes. O ponto de tangência $t$ satisfaz $(t - c) \perp (p - t)$; pelo teorema de Pitágoras, $|p - t|^2 = |p - c|^2 - r^2$. Logo os pontos de tangência são a interseção do círculo com o círculo de centro $p$ e raio $\sqrt{|p - c|^2 - r^2}$.

**Circuncírculo.** O círculo que passa por três pontos não colineares tem centro no encontro das mediatrizes; resolvendo o sistema $2\,u \cdot o = |u|^2$, $2\,v \cdot o = |v|^2$ (com $u = b - a$, $v = c - a$ e $o$ o centro relativo a $a$), obtemos a fórmula do código.

<a id="cod-circulos" class="ancora"></a>

```cpp title="Código 15.14 · Círculos: interseções, tangentes e circuncírculo"
--8<-- "15-geometria/circulos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{1} \text{ por operação}$

**Memória:** $\bigO{1}$

</div>

!!! exemplo "Exemplo: Área da interseção de dois círculos"

    Se os círculos se cruzam, a região comum é a união de dois segmentos circulares, um de cada lado da corda. Um segmento circular com ângulo central $\theta$ tem área $\frac{r^2}{2}(\theta - \sin\theta)$, e $\theta$ sai da lei dos cossenos: $\cos\frac{\theta_1}{2} = a / r_1$ (CF *Area of Two Circles’ Intersection*; use `long double` e `acosl`).

!!! cuidado "Cuidado"

    Antes de `sqrtl` ou `acosl`, limite o argumento ao domínio (`max(0, x)`, `min(1, max(-1, x))`): um $-10^{-18}$ vindo de arredondamento dá `nan` e estraga toda a resposta.

## Círculo mínimo envolvente

**Problema.** Encontrar o menor círculo que contém $n$ pontos dados (por exemplo, onde pôr uma antena que alcance todas as casas com o menor raio).

!!! teorema "Lema 15.4"

    O círculo mínimo é único e é determinado por no máximo três pontos na sua borda: ou dois pontos diametralmente opostos, ou três pontos (o circuncírculo deles).

!!! ideia "Ideia principal"

    Insira os pontos em ordem aleatória, mantendo o círculo mínimo dos já inseridos. Se o novo ponto $p_i$ já está dentro, nada muda. Se não, ele está *na borda* do novo círculo mínimo, e recalculamos o círculo dos pontos anteriores com essa restrição, pela mesma ideia com um ponto fixo a menos (até três pontos fixos, que determinam o círculo).

O código tem três laços encaixados: o de $i$ com $p_i$ na borda, o de $j$ com $p_i$ e $p_j$ na borda e o de $k$, em que os três estão na borda. Parece $\bigO{n^3}$, mas, com a ordem aleatória, a chance de $p_i$ estar fora do círculo dos $i - 1$ primeiros é no máximo $3/i$ (o círculo de $\{p_1, \ldots, p_i\}$ é determinado por até 3 dos $i$ pontos, e $p_i$ precisa ser um deles). Assim, o laço de dentro é executado com probabilidade $\bigO{1/i}$ e custa $\bigO{i}$: o tempo esperado é $\bigO{n}$. É uma versão iterativa do algoritmo de Welzl.

<a id="cod-circulo-minimo" class="ancora"></a>

```cpp title="Código 15.15 · Círculo mínimo envolvente (Welzl)"
--8<-- "15-geometria/circulo-minimo.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ esperado}$

**Memória:** $\bigO{n}$

</div>

!!! cuidado "Cuidado"

    A ordem aleatória é essencial: com entradas feitas para atacar a ordem dada, o algoritmo pode virar $\bigO{n^3}$. O código embaralha os pontos com um gerador fixo; numa competição com *hacks*, use uma semente baseada no relógio ([Seção 16.3](../16-topicos-adicionais/aleatorizacao.md)).

<!-- apostila:fim -->

# Fórmulas matemáticas

<!-- apostila:inicio -->

As fórmulas que mais aparecem em problemas, para consulta. As de contagem e de binomiais são explicadas no [Capítulo 11](../11-combinatoria-e-probabilidade/index.md), e as de geometria, com os cuidados de precisão, no [Capítulo 15](../15-geometria/index.md).

## Somas e contagens

As fórmulas fechadas da [Tabela B.6](#tab-formulas-somas) evitam laços, mas cuidado com o *overflow* antes da divisão: em $\frac{n(n+1)(2n+1)}{6}$, o produto passa de $2^{63}$ para $n > 1{,}6 \cdot 10^6$. Divida um dos fatores antes de multiplicar ou use `__int128`; módulo um primo, multiplique pelo inverso do denominador.

<a id="tab-formulas-somas" class="ancora"></a>**Tabela B.6.** Somas, séries e contagens.
{ .legenda }

| **Soma** | **Valor** |
|---|---|
| PA: $a_k = a_1 + (k-1)r$ | $\sum_{k=1}^{n} a_k = \frac{n(a_1 + a_n)}{2}$ |
| PG: $a_k = a_1 q^{k-1}$, $q \ne 1$ | $\sum_{k=1}^{n} a_k = a_1 \frac{q^n - 1}{q - 1}$;  $\vert q\vert  < 1$: $\sum_{k \ge 1} a_k = \frac{a_1}{1 - q}$ |
| $\sum_{k=1}^{n} k$ | $\frac{n(n+1)}{2}$ |
| $\sum_{k=1}^{n} k^2$ | $\frac{n(n+1)(2n+1)}{6}$ |
| $\sum_{k=1}^{n} k^3$ | $\left(\frac{n(n+1)}{2}\right)^2$ |
| $\sum_{k=1}^{n} k^4$ | $\frac{n(n+1)(2n+1)(3n^2 + 3n - 1)}{30}$ |
| $\sum_{k=1}^{n} (2k - 1)$ | $n^2$ |
| $\sum_{k=1}^{n} k(k+1)$ | $\frac{n(n+1)(n+2)}{3}$ |
| $\sum_{k=0}^{n} 2^k$ | $2^{n+1} - 1$ |
| $\sum_{k=1}^{n} k \, 2^k$ | $(n-1)\,2^{n+1} + 2$ |
| $\sum_{k=0}^{n} \binom{n}{k}$,  $\sum_{k=0}^{n} k\binom{n}{k}$ | $2^n$,  $n\,2^{n-1}$ |
| $\sum_{k=0}^{n} \binom{n}{k}^2$,  $\sum_{i=k}^{n} \binom{i}{k}$ | $\binom{2n}{n}$,  $\binom{n+1}{k+1}$ |
| $H_n = \sum_{k=1}^{n} \frac{1}{k}$ | $\approx \ln n + 0{,}5772$ |
| $\sum_{k=1}^{n} \lfloor n/k \rfloor$ | $\approx n \ln n$  (laço sobre os múltiplos) |
| $\sum_{p \le n,\ p \text{ primo}} \frac{1}{p}$ | $\approx \ln \ln n$  (crivo) |
| $\sum_{k \ge 1} \frac{1}{k^2}$ | $\frac{\pi^2}{6} \approx 1{,}645$ |
| **Contagens** |  |
| pares $i < j$; subvetores; subsequências | $\binom{n}{2}$;  $\frac{n(n+1)}{2}$;  $2^n$ |
| caminhos na grade de $(0,0)$ a $(a,b)$ | $\binom{a+b}{a}$  (passos $\rightarrow$ e $\uparrow$) |
| retângulos numa grade $n \times m$ | $\binom{n+1}{2}\binom{m+1}{2}$ |
| valores distintos de $\lfloor n/k \rfloor$ | $\le 2\sqrt{n}$ |

## Álgebra, arredondamento e distâncias

A [Tabela B.7](#tab-formulas-algebra) inclui as conversões entre as distâncias de Manhattan e de Chebyshev (girar o plano em $45^\circ$), que transformam um problema numa forma mais fácil: o máximo de $|\Delta x| + |\Delta y|$ vira o máximo de duas diferenças independentes.

<a id="tab-formulas-algebra" class="ancora"></a>**Tabela B.7.** Álgebra, arredondamento, logaritmos e distâncias.
{ .legenda }

| **Fórmula** | **Observação** |
|---|---|
| $ax^2 + bx + c = 0$: $x = \frac{-b \pm \sqrt{\Delta}}{2a}$, $\Delta = b^2 - 4ac$ | $x_1 + x_2 = -\frac{b}{a}$,  $x_1 x_2 = \frac{c}{a}$ |
| sem cancelamento: $q = -\frac{b + \operatorname{sgn}(b)\sqrt{\Delta}}{2}$ | $x_1 = q/a$,  $x_2 = c/q$  (ponto flutuante) |
| $(a + b)^n = \sum_{k} \binom{n}{k} a^k b^{n-k}$ | $a^2 - b^2 = (a - b)(a + b)$ |
| $\log_b x = \ln x / \ln b$ | dígitos de $n \ge 1$ na base $b$: $\lfloor \log_b n \rfloor + 1$ |
| $\lceil a/b \rceil = \lfloor (a + b - 1)/b \rfloor$ | para $a \ge 0$, $b > 0$ |
| $\lfloor \lfloor n/a \rfloor / b \rfloor = \lfloor n/(ab) \rfloor$ | vale também para $\lceil\cdot\rceil$ |
| $a \bmod m \in [0, m)$: `(a % m + m) % m` | em C++, `/` e `%` truncam em direção ao zero |
| $\operatorname{mmc}(a, b) = a / \mdc(a, b) \cdot b$ | divida antes de multiplicar (*overflow*) |
| $a^{-1} \equiv a^{p-2} \Mod{p}$ | $p$ primo, $p \nmid a$ (Fermat) |
| PG módulo $p$ | se $q \equiv 1 \Mod{p}$, a soma é $n a_1$ (não divida por $0$) |
| Manhattan: $\vert x_1 - x_2\vert  + \vert y_1 - y_2\vert$ | com $u = x + y$, $v = x - y$, vira $\max(\vert \Delta u\vert , \vert \Delta v\vert )$ |
| Chebyshev: $\max(\vert \Delta x\vert , \vert \Delta y\vert )$ | com $u = \frac{x + y}{2}$, $v = \frac{x - y}{2}$, vira Manhattan |
| grafo planar conexo: $V - E + F = 2$ | com $C$ componentes: $V - E + F = 1 + C$ |

## Geometria

Na [Tabela B.8](#tab-formulas-geometria), o produto vetorial é a forma mais precisa de calcular áreas ([Seção 15.6](../15-geometria/poligonos.md)); Heron perde precisão em triângulos muito finos.

<a id="tab-formulas-geometria" class="ancora"></a>**Tabela B.8.** Triângulos, polígonos, círculos e sólidos.
{ .legenda }

| **Elemento** | **Fórmulas** |
|---|---|
| triângulo ($a, b, c$ opostos a $A, B, C$) | $S = \frac{bh}{2} = \frac{ab \sin C}{2} = \frac{\vert (B - A) \times (C - A)\vert }{2}$ |
| Heron ($s = \frac{a + b + c}{2}$) | $S = \sqrt{s(s - a)(s - b)(s - c)}$  (menos preciso) |
| lei dos senos | $\frac{a}{\sin A} = \frac{b}{\sin B} = \frac{c}{\sin C} = 2R$ |
| lei dos cossenos | $c^2 = a^2 + b^2 - 2ab\cos C$ |
| raios circunscrito e inscrito | $R = \frac{abc}{4S}$, $r = \frac{S}{s}$ |
| mediana e bissetriz (de $A$) | $m_a = \frac{1}{2}\sqrt{2b^2 + 2c^2 - a^2}$;  a bissetriz divide $a$ na razão $c : b$ |
| baricentro e incentro | $\frac{A + B + C}{3}$, $\frac{aA + bB + cC}{a + b + c}$ |
| polígono $P_0 \ldots P_{n-1}$ (*shoelace*) | $S = \frac{1}{2}\left\vert \sum_i P_i \times P_{i+1}\right\vert$ (índices módulo $n$) |
| Pick (vértices inteiros) | $S = I + \frac{B}{2} - 1$,  $B = \sum_i \mdc(\vert \Delta x_i\vert , \vert \Delta y_i\vert )$ |
| soma dos ângulos internos | $(n - 2)\pi$ |
| regular: lado $\ell$, circunraio $R$ | $S = \frac{n \ell^2}{4 \tan(\pi/n)} = \frac{n R^2 \sin(2\pi/n)}{2}$ |
| círculo de raio $r$, ângulo central $\theta$ | $2\pi r$,  $\pi r^2$;  arco $r\theta$,  setor $\frac{r^2 \theta}{2}$ |
| corda e segmento circular | corda $2r\sin\frac{\theta}{2}$,  segmento $\frac{r^2(\theta - \sin\theta)}{2}$ |
| $x^2 + y^2 + Dx + Ey + F = 0$ | centro $\left(-\frac{D}{2}, -\frac{E}{2}\right)$,  $r^2 = \frac{D^2 + E^2}{4} - F$ |
| esfera; calota de altura $h$ | $4\pi r^2$,  $\frac{4}{3}\pi r^3$;  calota: $2\pi r h$,  $\frac{\pi h^2 (3r - h)}{3}$ |
| cilindro; cone; pirâmide | $\pi r^2 h$;  $\frac{\pi r^2 h}{3}$ (lateral $\pi r \sqrt{r^2 + h^2}$);  $\frac{S_{\text{base}}\, h}{3}$ |
| tetraedro $ABCD$ | $V = \frac{\vert (B - A) \cdot ((C - A) \times (D - A))\vert }{6}$ |
| distância na esfera (latitude $\varphi$, longitude $\lambda$) | $2R \arcsin\sqrt{\sin^2\frac{\Delta\varphi}{2} + \cos\varphi_1 \cos\varphi_2 \sin^2\frac{\Delta\lambda}{2}}$ |

## Trigonometria

A [Tabela B.9](#tab-formulas-trigonometria) traz as identidades e os valores notáveis. Em código, prefira `atan2` a `atan` e limite o argumento de `acos` e `asin` a $[-1, 1]$ antes de chamá-los.

<a id="tab-formulas-trigonometria" class="ancora"></a>**Tabela B.9.** Identidades trigonométricas e valores notáveis.
{ .legenda }

| **Identidade** | **Fórmula** |
|---|---|
| fundamental | $\sin^2 x + \cos^2 x = 1$, $1 + \tan^2 x = \sec^2 x$ |
| soma e diferença | $\sin(a \pm b) = \sin a \cos b \pm \cos a \sin b$ |
|  | $\cos(a \pm b) = \cos a \cos b \mp \sin a \sin b$ |
|  | $\tan(a \pm b) = \frac{\tan a \pm \tan b}{1 \mp \tan a \tan b}$ |
| arco duplo | $\sin 2a = 2 \sin a \cos a$,  $\cos 2a = \cos^2 a - \sin^2 a = 1 - 2\sin^2 a$ |
| arco metade | $\sin^2 \frac{a}{2} = \frac{1 - \cos a}{2}$, $\cos^2 \frac{a}{2} = \frac{1 + \cos a}{2}$ |
| produto em soma | $2\sin a \sin b = \cos(a - b) - \cos(a + b)$ |
|  | $2\cos a \cos b = \cos(a - b) + \cos(a + b)$,  $2\sin a \cos b = \sin(a - b) + \sin(a + b)$ |
| simetrias | $\sin(-x) = -\sin x$,  $\cos(-x) = \cos x$,  $\sin(\pi - x) = \sin x$,  $\cos(\pi - x) = -\cos x$ |
|  | $\sin(\frac{\pi}{2} - x) = \cos x$,  $\sin(x + \pi) = -\sin x$,  $\cos(x + \pi) = -\cos x$ |
| combinação | $a\sin x + b\cos x = \sqrt{a^2 + b^2}\,\sin(x + \varphi)$,  $\varphi = \operatorname{atan2}(b, a)$ |
| graus e radianos | $\theta_{\text{rad}} = \theta_{\text{graus}} \cdot \frac{\pi}{180}$;  `const ld PI = acosl(-1);` |
| imagens (C++) | `asin` $\in [-\frac{\pi}{2}, \frac{\pi}{2}]$, `acos` $\in [0, \pi]$, `atan` $\in (-\frac{\pi}{2}, \frac{\pi}{2})$, `atan2` $\in (-\pi, \pi]$ |

| $x$ | $0$ | $\frac{\pi}{6}$ ($30^\circ$) | $\frac{\pi}{4}$ ($45^\circ$) | $\frac{\pi}{3}$ ($60^\circ$) | $\frac{\pi}{2}$ ($90^\circ$) |
|---|---|---|---|---|---|
| $\sin x$ | $0$ | $\frac{1}{2}$ | $\frac{\sqrt{2}}{2}$ | $\frac{\sqrt{3}}{2}$ | $1$ |
| $\cos x$ | $1$ | $\frac{\sqrt{3}}{2}$ | $\frac{\sqrt{2}}{2}$ | $\frac{1}{2}$ | $0$ |
| $\tan x$ | $0$ | $\frac{\sqrt{3}}{3}$ | $1$ | $\sqrt{3}$ | — |

<!-- apostila:fim -->

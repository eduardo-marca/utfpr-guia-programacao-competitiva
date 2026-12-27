# Retas e segmentos

<!-- apostila:inicio -->

Representamos uma reta por dois pontos distintos $A$ e $B$, ou seja, pelos pontos $A + t(B - A)$, com $t$ real. O segmento $[A, B]$ é a parte com $0 \le t \le 1$.

**Ponto em segmento.** $P$ está em $[A, B]$ se é colinear com $A$ e $B$ ($\mathrm{ccw}(A, B, P) = 0$) e está entre eles: os vetores $A - P$ e $B - P$ apontam em sentidos opostos (ou um é nulo), isto é, $(A - P) \cdot (B - P) \le 0$.

**Interseção de segmentos.** Os segmentos $[A, B]$ e $[C, D]$ se cruzam “propriamente” (num ponto interior aos dois) se $C$ e $D$ estão em lados opostos da reta $AB$ *e* $A$ e $B$ estão em lados opostos da reta $CD$: $\mathrm{ccw}(A, B, C) \cdot \mathrm{ccw}(A, B, D) < 0$ e $\mathrm{ccw}(C, D, A) \cdot \mathrm{ccw}(C, D, B) < 0$. Fora isso, eles só se intersectam se uma das quatro pontas estiver no outro segmento. Esse segundo teste cobre os casos degenerados: toque em pontas, segmentos colineares sobrepostos e segmentos de tamanho zero. Com coordenadas inteiras, tudo é exato.

**Interseção de retas.** Para as retas $AB$ e $CD$, procuramos $t$ com $A + t(B - A)$ na reta $CD$, isto é, $\big(A + t(B - A) - C\big) \times (D - C) = 0$. Isolando,

$$
t = \frac{(C - A) \times (D - C)}{(B - A) \times (D - C)}.
$$

O denominador é zero se e somente se as retas são paralelas (verifique antes). O ponto de interseção em geral não tem coordenadas inteiras.

**Projeção e distâncias.** A projeção de $P$ na reta $AB$ é $A + v \frac{(P - A) \cdot v}{v \cdot v}$ com $v = B - A$. A distância de $P$ à reta é a altura do triângulo $ABP$: $|(B - A) \times (P - A)| / |B - A|$. Para a distância a um *segmento*, limite o parâmetro da projeção a $[0, 1]$: se a projeção cai fora do segmento, o ponto mais próximo é uma das pontas.

<a id="cod-segmentos" class="ancora"></a>

```cpp title="Código 15.3 · Retas e segmentos"
--8<-- "15-geometria/segmentos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{1} \text{ por operação}$

**Memória:** $\bigO{1}$

</div>

A primeira linha, `#include "ponto.cpp"`, indica a dependência: na prova, digite antes o [Código 15.1](vetores.md#cod-ponto) e omita o `#include`. O mesmo vale para os códigos seguintes.

!!! exemplo "Exemplo: Line Segment Intersection, CSES"

    Responda se dois segmentos com coordenadas inteiras até $10^9$ se intersectam. Com `Pt<ll>` e `intersectam`, a resposta é exata: os produtos vetoriais chegam a $8 \cdot 10^{18}$, ainda dentro de `long long`.

<!-- apostila:fim -->

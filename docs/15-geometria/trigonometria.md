# Ângulos e trigonometria sem erros de sinal

<!-- apostila:inicio -->

As funções trigonométricas inversas devolvem um único ângulo, num intervalo fixo, e a fórmula “certa” no papel pode dar o ângulo errado, o sinal errado ou `nan` no computador. As regras abaixo evitam esses problemas; a [Tabela B.9](../b-tabelas-de-referencia/formulas.md#tab-formulas-trigonometria), no [Apêndice B](../b-tabelas-de-referencia/index.md), tem as identidades.

| **Função** | **Devolve** | **Perde** |
|---|---|---|
| `asin(x)`, $x \in [-1, 1]$ | $[-\pi/2, \pi/2]$ | $\theta$ e $\pi - \theta$ têm o mesmo seno |
| `acos(x)`, $x \in [-1, 1]$ | $[0, \pi]$ | o sinal: $\theta$ e $-\theta$ têm o mesmo cosseno |
| `atan(x)` | $(-\pi/2, \pi/2)$ | o quadrante: $\theta$ e $\theta + \pi$ |
| `atan2(y, x)` | $(-\pi, \pi]$ | nada: usa os sinais de $x$ e de $y$ |

1.  **Direção de um vetor: `atan2(y, x)`.** Ela olha os sinais de $x$ e $y$ separadamente e acerta o quadrante; `atan(y / x)` devolve $\frac{\pi}{4}$ para $(-1, -1)$, cujo ângulo é $-\frac{3\pi}{4}$, e divide por zero em $x = 0$.

2.  **Ângulo entre dois vetores: `atan2(cross, dot)`.** Como $u \times v = |u||v|\sin\theta$ e $u \cdot v = |u||v|\cos\theta$, o `atan2` dos dois dá o ângulo *orientado* de $u$ até $v$, em $(-\pi, \pi]$ (`angulo` do [Código 15.1](vetores.md#cod-ponto)). Sem sinal, use $|u \times v|$. Com `acos` do produto escalar normalizado, além de perder o sentido do giro, o resultado é impreciso perto de $0$ e de $\pi$: para $\theta = 10^{-10}$, o cosseno é $1 - 5 \cdot 10^{-21}$, que arredonda para 1, e o `acos` devolve exatamente 0.

3.  **Limite o argumento ao domínio.** Arredondamentos geram $1{,}0000000000000002$ no lugar de 1, e `acos`, `asin` e `sqrt` devolvem `nan`, que contamina todas as contas seguintes. Use `acos(min(1, max(-1, x)))` e `sqrt(max(0, x))`.

4.  **Ângulos pelos lados: lei dos cossenos.** O ângulo oposto ao lado $c$ de um triângulo é

    $$
    \arccos\frac{a^2 + b^2 - c^2}{2ab},
    $$

    sem ambiguidade em $[0, \pi]$. Pela lei dos senos, $\arcsin\frac{c \sin A}{a}$ não distingue um ângulo agudo do seu suplementar obtuso: só use `asin` se souber que o ângulo é agudo. Se as coordenadas dos vértices são conhecidas, prefira a regra 2.

5.  **Normalize ângulos explicitamente.** `fmod(t, 2*PI)` tem o sinal de `t` e pode ser negativo; some $2\pi$ nesse caso. A diferença entre dois ângulos deve ser levada a $(-\pi, \pi]$ antes de ser comparada (“girar $350^\circ$” é “girar $-10^\circ$”).

6.  **Áreas e orientação vêm do produto vetorial**, não de $\frac{1}{2}ab\sin C$ com um ângulo calculado nem da fórmula de Heron: o sinal do produto vetorial já diz o sentido, e não há `sqrt` nem funções trigonométricas no caminho.

7.  **Não ordene nem compare por ângulos calculados** quando as coordenadas são inteiras: use o produto vetorial ([Código 15.10](varredura.md#cod-angular)).

<a id="cod-trig" class="ancora"></a>

```cpp title="Código 15.4 · Trigonometria segura: domínio, normalização, ângulos e polares"
--8<-- "15-geometria/trig.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{1} \text{ por operação}$

**Memória:** $\bigO{1}$

</div>

!!! exemplo "Exemplo: Ângulo interno de um polígono"

    Num polígono simples em sentido anti-horário, o ângulo interno no vértice $P_i$ é o ângulo de $P_{i+1} - P_i$ até $P_{i-1} - P_i$, girando no sentido anti-horário: `angulo_ccw(nxt - p, ant - p)`, em $[0, 2\pi)$. Com `acos`, um ângulo reflexo ($> \pi$), que aparece em polígonos não convexos, viraria o seu replemento $2\pi - \theta$ sem nenhum aviso.

<!-- apostila:fim -->

# Soma de pisos

<!-- apostila:inicio -->

**Problema.** Calcule

$$
S(n, m, a, b) = \sum_{i=0}^{n-1} \Floor{\frac{a i + b}{m}}
$$

com $n$, $m$, $a$ e $b$ até $10^9$, para muitos casos de teste. Somar termo a termo é lento, e a parte inteira impede uma fórmula fechada.

!!! ideia "Ideia principal"

    A soma conta os pontos inteiros sob uma reta. Tire a parte inteira da inclinação e, quando a reta ficar “deitada”, *troque os eixos*. É o algoritmo de Euclides aplicado a $(a, m)$.

**Passo 1: tirar a parte inteira.** Se $a = q m + a'$ e $b = r m + b'$, com $0 \le a', b' < m$, cada termo perde $q i + r$:

$$
S(n, m, a, b) = q \cdot \frac{n(n-1)}{2} + r n + S(n, m, a', b').
$$

**Passo 2: trocar os eixos.** Agora $a, b < m$. O termo $i$ conta os inteiros $y \ge 1$ com $m y \le a i + b$. Seja $h = \floor{(a (n - 1) + b)/m}$ a maior altura. Se $h = 0$, a soma é $0$. Senão, conte por *linhas*: na linha $y$, ficam de fora os $i$ com $a i < m y - b$, que são $\ceil{(m y - b)/a}$. Escrevendo $y = j + 1$ e usando $\ceil{x / a} = \floor{(x - 1)/a} + 1$,

$$
S(n, m, a, b) = n h - \sum_{j=0}^{h-1} \left(
\Floor{\frac{m j + m - b - 1}{a}} + 1 \right)
= (n - 1) h - S(h, a, m, m - b - 1).
$$

O par $(m, a)$ virou $(a, m)$, e o próximo passo 1 troca $m$ por $m \bmod a$: são os passos de Euclides, $\bigO{\log m}$ no total ([Seção 10.1](divisibilidade.md)).

<a id="cod-soma-pisos" class="ancora"></a>

```cpp title="Código 10.15 · Soma de pisos, pontos num triângulo e restos num intervalo"
--8<-- "10-teoria-dos-numeros/soma-pisos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log m}$

**Memória:** $\bigO{1}$

</div>

!!! exemplo "Exemplo: $S(5, 7, 3, 2)$"

    Os termos são $\floor{2/7}, \floor{5/7}, \floor{8/7}, \floor{11/7}, \floor{14/7} = 0, 0, 1, 1, 2$, com soma $4$. Pelo algoritmo, $h = 2$ e $S = 4 \cdot 2 - S(2, 3, 7, 4)$. Esta última soma $\floor{4/3} + \floor{11/3} = 1 + 3 = 4$, e $8 - 4 = 4$.

**Onde aparece.**

-   **Pontos inteiros num triângulo:** quantos $x, y \ge 0$ têm $a x + b y \le c$? Para cada $x$ há $\floor{(c - a x)/b} + 1$ valores de $y$; lendo os $x$ de trás para a frente, a inclinação fica positiva. Com $2x + 3y \le 12$, são $19$ pontos.

-   **Restos num intervalo:** $a i + b$ tem resto no máximo $r$ módulo $m$ se e somente se somar $m - r - 1$ não muda o quociente. A contagem é a diferença de duas somas de pisos. É assim que se conta, por exemplo, quantos termos de uma progressão têm certo bit ligado.

-   **Inclinação irracional,** como em $\sum \floor{i \sqrt A}$ (ABC 488 G): os mesmos dois passos valem, com a inclinação guardada como $(\sqrt A + P)/Q$, em inteiros.

!!! cuidado "Cuidado"

    -   Com $n = a = m = 10^9$, a soma passa de $10^{17}$ e ainda cabe em `ll`. Com $a$ muito maior que $m$, ela pode estourar: reduza as parcelas módulo o primo do problema, mas nunca $n$, $a$, $b$ ou $h$.

    -   Para $a$ ou $b$ negativos, o piso não é a divisão do C++, que arredonda para o zero ([Seção 2.2](../02-cpp-e-stl/tipos.md)).

<!-- apostila:fim -->

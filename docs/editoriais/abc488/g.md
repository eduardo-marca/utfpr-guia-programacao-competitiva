---
title: "Simple Math ?"
description: "Editorial em português de Simple Math ?, do AtCoder Beginner Contest 488."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Simple Math ?

<!-- editorial:abc488/g -->

## Enunciado resumido

Dados $N$ e $A$, calcule

$$
\sum_{i=1}^{N} \floor{i \sqrt{A}} \bmod 998244353.
$$

São $T$ casos de teste por entrada.

**Limites:** $1 \le T \le 2 \cdot 10^5$; $1 \le N, A \le 10^9$; tempo limite de 4 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Interprete a soma como a contagem dos pontos de coordenadas inteiras sob a reta $y = x\sqrt{A}$.

??? dica "Dica 2"

    Se a inclinação da reta é pelo menos $1$, a parte inteira dela sai da soma com uma fórmula fechada. E se a inclinação é menor que $1$, o que acontece ao trocar os eixos?

??? dica "Dica 3"

    Repetir os dois passos lembra o algoritmo de Euclides. Para não perder precisão, guarde a inclinação como $(\sqrt{A} + P)/Q$, com $P$ e $Q$ inteiros.

## Solução

Se $A$ é quadrado perfeito, a soma é $\sqrt{A} \cdot N(N+1)/2$. Daqui em diante, $\sqrt{A}$ é irracional.

Definimos, para uma inclinação irracional $x > 0$,

$$
F(n, x) = \sum_{i=1}^{n} \floor{i x}.
$$

Esse é o número de pontos inteiros $(i, j)$ com $1 \le i \le n$ e $1 \le j < ix$: na coluna $i$ há $\floor{ix}$ pontos. Como $x$ é irracional, nenhum desses pontos cai sobre a reta.

**Passo 1: tirar a parte inteira.** Seja $k = \floor{x}$. Como $\floor{ix} = ik + \floor{i(x - k)}$,

$$
F(n, x) = k \cdot \frac{n(n+1)}{2} + F(n, x - k).
$$

**Passo 2: trocar os eixos.** Agora $0 < x < 1$. Seja $m = \floor{nx}$ a altura máxima. O retângulo $n \times m$ tem $nm$ pontos, que se dividem entre os que estão abaixo da reta, contados por $F(n, x)$, e os que estão acima. Na linha $j$, os pontos acima da reta são os que têm $i < j/x$, ou seja, $\floor{j/x}$ pontos. Portanto,

$$
F(n, x) = nm - F!\left(m, \tfrac1x\right).
$$

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc488/g-1.svg){ .diagrama }
</figure>

Passo 2 com $x \approx 0{,}618$ e $n = 7$, logo $m = 4$. Os pontos cheios são $F(n, x)$ e os vazios são $F(m, 1/x)$; juntos, somam $7 \cdot 4 = 28$.

A inclinação $1/x$ é maior que $1$, e voltamos ao passo 1. O processo acaba quando $n$ chega a $0$. Ele é rápido: em duas rodadas, $n$ é multiplicado por no máximo $x \cdot (1/x - \floor{1/x}) = 1 - x\floor{1/x} < \frac12$. É a mesma conta que limita os passos do algoritmo de Euclides, e dá $\bigO{\log N}$ rodadas.

**Aritmética exata.** Escrevemos toda inclinação como $x = (\sqrt{A} + P)/Q$, com $P$ e $Q$ inteiros, $Q > 0$ e $Q$ divisor de $A - P^2$. No início, $P = 0$ e $Q = 1$. Os dois passos preservam essa forma:

-   *tirar $k$*: $P$ vira $P' = P - kQ$. Como $P' \equiv P \pmod{Q}$, $Q$ ainda divide $A - P'^2$;

-   *inverter*: racionalizando o denominador,

    $$
    \frac{Q}{\sqrt{A} + P'} = \frac{Q(\sqrt{A} - P')}{A - P'^2}
    = \frac{\sqrt{A} - P'}{(A - P'^2)/Q}.
    $$

    O novo par é $\left(-P',\ (A - P'^2)/Q\right)$, e a divisão é exata.

Os números não crescem: em todas as rodadas $\abs{P} < \sqrt{A}$ e $0 < Q \le A$. De fato, depois do passo 1 temos $\sqrt{A} + P' = Qx > 0$ e $P' \le P < \sqrt{A}$, o que também garante $A - P'^2 > 0$.

Os pisos também são exatos. Para inteiros $c$ e $Q > 0$ e um real $r$, $\floor{(r + c)/Q} = \floor{(\floor{r} + c)/Q}$. Assim,

$$
k = \Floor{\frac{\floor{\sqrt{A}} + P}{Q}}, \qquad
m = \Floor{\frac{\floor{\sqrt{n^2 A}} + nP'}{Q}},
$$

e só precisamos de raízes inteiras.

**Por que as ideias ingênuas falham.** Somar termo a termo custa $T \cdot N = 2 \cdot 10^{14}$. Além disso, calcular $\floor{i\sqrt{A}}$ com ponto flutuante dá errado: para $A = 33$ e $i = 17884436$, o valor é $102738262$, mas a conta em `double` dá $102738263$. O `long double` também falha: com $A = 15$ e $i = 929944511$, dá $3601659604$ em vez de $3601659603$.

!!! exemplo "Exemplo: primeiro caso do enunciado"

    $N = 3$ e $A = 2$, com $\floor{\sqrt2} = 1$:

    1.  $P = 0$, $Q = 1$, $n = 3$. A parte inteira é $k = 1$ e contribui com $1 \cdot 6 = 6$. Agora $P' = -1$ e a inclinação é $\sqrt2 - 1 \approx 0{,}41$. Então $m = \floor{\sqrt{18}} - 3 = 1$, e somamos $nm = 3$. O parcial é $9$ e o sinal se inverte.

    2.  $P = 1$, $Q = (2 - 1)/1 = 1$, $n = 1$. A parte inteira de $\sqrt2 + 1$ é $k = 2$, e subtraímos $2 \cdot 1 = 2$. Agora $P' = -1$ e $m = \floor{\sqrt2} - 1 = 0$: nada a subtrair, e acabou.

    O total é $9 - 2 = 7 = 1 + 2 + 4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{T \log N}$

**Memória:** $\bigO{1}$

</div>

A raiz inteira é tratada como $\bigO{1}$.

## Código

```cpp title="Simple Math ?"
--8<-- "editoriais/abc488/g.cpp"
```

A função `raiz` usa `sqrtl` só como chute inicial. Os dois laços seguintes acertam o valor com contas inteiras, então o arredondamento não importa.

!!! cuidado "Erros comuns"

    -   Estourar o `long long`: $n^2 A$ chega a $10^{27}$ e precisa de `__int128`. Já $nm$ e $n(n+1)$ não passam de cerca de $10^{18}$ e cabem.

    -   Reduzir $n$ ou $m$ módulo $998244353$ no meio do caminho. Eles também são limites da soma; só as parcelas podem ser reduzidas.

    -   Esquecer o quadrado perfeito. Nesse caso há pontos sobre a reta, o passo 2 deixa de valer e o denominador $A - P'^2$ vira $0$.

    -   Deixar a resposta final negativa, já que as parcelas têm sinais alternados.

**No guia:** [Seção 10.11](../../10-teoria-dos-numeros/soma-pisos.md) (soma de pisos). A base está em [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md) (algoritmo de Euclides e o seu número de passos).

**Testes:** o exemplo oficial (4 casos); contra a soma direta com raiz inteira exata, todo $A \le 300$ com $N \le 200$, valores grandes de $A$ com $N \le 2000$ e dois casos com $N$ até $3 \cdot 10^5$. Sem envio ao juiz.

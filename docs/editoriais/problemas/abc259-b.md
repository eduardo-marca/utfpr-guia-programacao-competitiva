---
title: "Counterclockwise Rotation"
description: "Editorial em português de Counterclockwise Rotation, do AtCoder Beginner Contest 259, problema B."
problema: https://atcoder.jp/contests/abc259/tasks/abc259_b
---

# Counterclockwise Rotation

<!-- editorial:problema -->

## Enunciado resumido

Gire o ponto $(a, b)$ em torno da origem, $d$ graus no sentido anti-horário, e imprima as novas coordenadas.

**Limites:** $-1000 \le a, b \le 1000$ e $1 \le d \le 360$. Erro de até $10^{-6}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Para onde vão os pontos $(1, 0)$ e $(0, 1)$ depois do giro?

??? dica "Dica 2"

    O ponto $(a, b)$ é $a$ vezes o primeiro mais $b$ vezes o segundo. O que acontece com ele?

??? dica "Dica 3"

    As funções `cos` e `sin` do C++ recebem o ângulo em que unidade?

## Solução

**Girar dois pontos basta.** Com um giro de $\theta$:

- $(1, 0)$ vai para $(\cos\theta, \sin\theta)$, pela definição de seno e cosseno;
- $(0, 1)$ está 90 graus à frente e vai para $(-\sin\theta, \cos\theta)$.

O ponto $(a, b)$ é $a \cdot (1, 0) + b \cdot (0, 1)$. O giro mantém essa combinação, então ele vai para $a$ vezes o primeiro resultado mais $b$ vezes o segundo:

$$a' = a \cos\theta - b \sin\theta \qquad b' = a \sin\theta + b \cos\theta$$

**Graus e radianos.** `cos` e `sin` recebem radianos. Como 180 graus são $\pi$ radianos, $\theta = d \cdot \pi / 180$. Para obter $\pi$ com toda a precisão do `double`, use `acos(-1.0)`.

<figure class="figura" markdown="span">
![O ponto (5, 0) girado 120 graus no sentido anti-horário vai para cerca de (−2,5; 4,33).](../../assets/figuras/editoriais/problemas/abc259-b.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: $(5, 0)$ com $d = 120$"

    $\cos 120° = -0{,}5$ e $\sin 120° \approx 0{,}8660$.

    - $a' = 5 \cdot (-0{,}5) - 0 = -2{,}5$
    - $b' = 5 \cdot 0{,}8660 + 0 \approx 4{,}3301$

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

**Com números complexos.** O C++ tem `complex<double>`. Multiplicar $a + bi$ por `polar(1.0, angulo)` faz o mesmo giro.

## Código

```cpp title="Counterclockwise Rotation"
--8<-- "editoriais/problemas/abc259-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Passar os graus direto para `cos` e `sin`.

    -   Calcular $b'$ com o valor de $a$ já trocado pelo novo.

    -   Trocar o sinal dos termos com seno, o que gira no sentido horário.

    -   Dividir inteiros em `d / 180`, que dá 0 para todo $d < 180$.

**No guia:** [Seção 15.2](../../15-geometria/vetores.md) (vetores e rotação).

**Testes:** os 5 casos oficiais e 300 casos aleatórios contra a multiplicação de números complexos. Sem envio ao juiz.

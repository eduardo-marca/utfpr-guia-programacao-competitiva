---
title: ": (Colon)"
description: "Editorial em português de : (Colon), do AtCoder Beginner Contest 168, problema C."
problema: https://atcoder.jp/contests/abc168/tasks/abc168_c
---

# : (Colon)

<!-- editorial:problema -->

## Enunciado resumido

Um relógio tem o ponteiro das horas com $A$ cm e o dos minutos com $B$ cm. Os dois giram com velocidade constante. Às $H$ horas e $M$ minutos, qual é a distância entre as pontas?

**Limites:** $1 \le A, B \le 1000$, $0 \le H \le 11$ e $0 \le M \le 59$. Erro de até $10^{-9}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos graus cada ponteiro anda por minuto?

??? dica "Dica 2"

    Às 10h40, o ponteiro das horas está exatamente no 10?

??? dica "Dica 3"

    Você tem dois lados de um triângulo e o ângulo entre eles. Como achar o terceiro lado?

## Solução

**Os ângulos.** Meça a partir do 12, no sentido do relógio:

- o ponteiro dos minutos dá uma volta em 60 minutos: 6 graus por minuto, ou $6M$;
- o das horas dá uma volta em 12 horas: 30 graus por hora e mais 0,5 por minuto, ou $30H + 0{,}5M$.

**O triângulo.** O centro e as duas pontas formam um triângulo com lados $A$ e $B$ e, entre eles, o ângulo $\theta$, que é a diferença dos dois ângulos. A **lei dos cossenos** dá o terceiro lado:

$$d = \sqrt{A^2 + B^2 - 2AB \cos\theta}$$

Não é preciso ajustar o ângulo para ficar entre 0 e 180. O cosseno de $-\theta$ e o de $360° - \theta$ são iguais ao de $\theta$.

As funções do C++ usam radianos, então multiplique os graus por $\pi / 180$.

<figure class="figura" markdown="span">
![Relógio às 10h40. O ponteiro das horas está em 320 graus, o dos minutos em 240, e o ângulo entre eles é de 80 graus.](../../assets/figuras/editoriais/problemas/abc168-c.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: $A = 3$, $B = 4$, 10h40"

    1. Minutos: $6 \cdot 40 = 240°$.
    2. Horas: $30 \cdot 10 + 0{,}5 \cdot 40 = 320°$.
    3. Diferença: $80°$, com $\cos 80° \approx 0{,}17365$.
    4. $d^2 \approx 9 + 16 - 24 \cdot 0{,}17365 = 20{,}8324$.
    5. $d \approx 4{,}5643$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

Também dá para calcular as coordenadas das duas pontas e a distância entre elas.

## Código

```cpp title=": (Colon)"
--8<-- "editoriais/problemas/abc168-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Deixar o ponteiro das horas parado em $30H$.

    -   Passar graus para `cos`.

    -   Imprimir com poucas casas. O erro permitido é de $10^{-9}$.

**No guia:** [Seção 15.5](../../15-geometria/trigonometria.md) (ângulos e trigonometria).

**Testes:** os casos oficiais e todos os 720 horários, com tamanhos aleatórios, contra outra fórmula. Sem envio ao juiz.

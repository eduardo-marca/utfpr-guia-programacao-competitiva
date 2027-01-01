---
title: "Classificação de triângulos"
description: "Editorial em português de Classificação de triângulos, do AtCoder Beginner Contest 33, problema D."
problema: https://atcoder.jp/contests/abc033/tasks/abc033_d
---

# Classificação de triângulos

<!-- editorial:problema -->

## Enunciado resumido

São dados $N$ pontos, sem três alinhados. Entre todos os triângulos formados por eles, conte os acutângulos, os retângulos e os obtusângulos.

**Limites:** $3 \le N \le 2000$ e coordenadas inteiras de $-10000$ a 10000. Tempo de 7 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Há cerca de $1{,}3 \cdot 10^9$ triângulos. O que se pode contar no lugar deles?

??? dica "Dica 2"

    Quantos ângulos retos pode ter um triângulo? E obtusos?

??? dica "Dica 3"

    Fixe o vértice do ângulo e ordene os outros pontos em volta dele. Como contar os pares que formam mais de 90 graus?

## Solução

**Contar ângulos em vez de triângulos.** Um triângulo tem no máximo um ângulo de 90 graus ou mais. Então:

- o número de triângulos retângulos é o número de ângulos retos;
- o de obtusângulos é o número de ângulos obtusos;
- o resto é acutângulo.

**Fixar o vértice.** Para cada ponto $i$, ordene os outros pelo ângulo em volta dele. Para cada ponto $j$ nessa ordem, olhe os seguintes, girando no sentido anti-horário até 180 graus. Primeiro vêm os que formam ângulo agudo com $j$, depois os de 90 graus e depois os obtusos.

<figure class="figura" markdown="span">
![A partir da direção de j, em volta de i, os pontos aparecem na ordem: agudos, reto, obtusos, até 180 graus.](../../assets/figuras/editoriais/problemas/abc033-d.svg){ .diagrama }
</figure>

**Ponteiros.** Guarde onde terminam os três grupos. Quando $j$ avança para o próximo, esses fins também só avançam. Cada ponteiro dá no máximo duas voltas, e a contagem de um vértice custa tempo $N$ depois da ordenação.

Cada par de pontos aparece uma vez só: contamos $k$ a partir de $j$ quando ele está a menos de 180 graus no sentido anti-horário, e isso não vale nos dois sentidos ao mesmo tempo.

**Sem `atan2`.** Dois ângulos muito próximos de 90 graus diferem por cerca de $10^{-9}$, e um teste com folga mal escolhida erra. Os produtos entre vetores são inteiros e exatos. Para os vetores $a$ e $b$, a partir de $i$:

- produto vetorial positivo: $b$ está de 0 a 180 graus depois de $a$;
- produto escalar positivo, zero ou negativo: ângulo agudo, reto ou obtuso.

A ordenação também usa o produto vetorial, depois de separar a metade de cima e a de baixo do plano.

!!! exemplo "Exemplo: o vértice (4, 3) no primeiro caso oficial"

    Os outros pontos são (1, 3), (2, 2), (3, 2) e (4, 1). Subtraindo (4, 3):

    | Ponto | Vetor | Ângulo |
    |---|---|---:|
    | (1, 3) | (−3, 0) | 180° |
    | (2, 2) | (−2, −1) | cerca de 207° |
    | (3, 2) | (−1, −1) | 225° |
    | (4, 1) | (0, −2) | 270° |

    O primeiro e o último formam 90 graus: o produto escalar é $(-3) \cdot 0 + 0 \cdot (-2) = 0$. Os outros pares são agudos. Este vértice soma 1 ângulo reto.

    Somando os cinco vértices, são 2 retos e 7 obtusos. Como há 10 triângulos, sobra 1 acutângulo: `1 2 7`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2 \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Classificação de triângulos"
--8<-- "editoriais/problemas/abc033-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar os acutângulos somando ângulos agudos. Todo triângulo tem pelo menos dois.

    -   Usar `atan2` com uma folga como $10^{-6}$. Ângulos diferentes de 90 graus seriam contados como retos.

    -   Esquecer que a ordem é circular. O par pode juntar o fim e o começo.

    -   Guardar as contagens em `int`. O total cabe, mas $N(N-1)(N-2)$ antes de dividir por 6 não.

**No guia:** [Seção 15.11](../../15-geometria/varredura.md) (ordenação angular e varredura) e [Seção 15.2](../../15-geometria/vetores.md) (produto escalar e vetorial).

**Testes:** os 2 casos oficiais, 300 casos aleatórios e um com 40 pontos contra a classificação de todos os triângulos, e um caso com $N = 2000$ (0,3 s). Sem envio ao juiz.

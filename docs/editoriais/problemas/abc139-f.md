---
title: "Engines"
description: "Editorial em português de Engines, do AtCoder Beginner Contest 139, problema F."
problema: https://atcoder.jp/contests/abc139/tasks/abc139_f
---

# Engines

<!-- editorial:problema -->

## Enunciado resumido

Você está na origem e tem $N$ motores. O motor $i$ soma $(x_i, y_i)$ à sua posição e pode ser usado no máximo uma vez. Qual é a maior distância da origem em que você pode terminar?

**Limites:** $1 \le N \le 100$ e $|x_i|, |y_i| \le 10^6$. Erro de até $10^{-10}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Usar sempre o motor que mais afasta no momento funciona?

??? dica "Dica 2"

    Imagine que alguém contou a **direção** em que você termina. Quais motores você usaria?

??? dica "Dica 3"

    Ordene os motores pelo ângulo. Que forma tem o grupo escolhido?

## Solução

**Por que o guloso falha.** Com $(0, 10)$, $(6, -7)$ e $(6, -7)$, o maior passo inicial é $(0, 10)$. Depois dele, os outros só aproximam da origem, e o guloso para na distância 10. Usando os outros dois, chega-se a $(12, -14)$, a mais de 18.

**Fixar a direção.** Suponha que a melhor posição final esteja na direção $u$. A distância é a soma de quanto cada motor usado avança em $u$. Então vale usar **todos** os que avançam nessa direção, isto é, os que fazem menos de 90 graus com ela, e nenhum dos que recuam.

Trace a reta perpendicular a $u$ pela origem. Os motores escolhidos são os que ficam de um lado dela. Em ordem de ângulo, eles formam um **trecho seguido**, que pode dar a volta do fim para o começo.

<figure class="figura" markdown="span">
![Três vetores e uma reta pela origem. Os dois que ficam abaixo dela, (5, −5) e (−5, −5), somam (0, −10).](../../assets/figuras/editoriais/problemas/abc139-f.svg){ .diagrama }
</figure>

**Testar os trechos.** Não sabemos a direção, mas há só $N^2$ trechos circulares. Ordene por ângulo com `atan2`, comece em cada motor e some um por vez, guardando a maior distância.

Testar trechos que não correspondem a nenhuma direção não faz mal. Toda soma testada é uma posição que se pode alcançar.

!!! exemplo "Exemplo: (0, 10), (5, −5) e (−5, −5)"

    Pela ordem de ângulo: $A = (-5, -5)$, $B = (5, -5)$ e $C = (0, 10)$.

    | Trecho | Soma | Distância² |
    |---|---|---:|
    | A | (−5, −5) | 50 |
    | A, B | (0, −10) | **100** |
    | A, B, C | (0, 0) | 0 |
    | B | (5, −5) | 50 |
    | B, C | (5, 5) | 50 |
    | C | (0, 10) | **100** |
    | C, A | (−5, 5) | 50 |

    A maior distância é 10.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N}$

</div>

A comparação é feita com quadrados inteiros, no máximo $2 \cdot 10^{16}$. A raiz fica para o fim.

## Código

```cpp title="Engines"
--8<-- "editoriais/problemas/abc139-f.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar só trechos que não dão a volta. O grupo certo pode juntar o fim e o começo da ordem.

    -   Testar todos os $2^{100}$ grupos.

    -   Ordenar por $y / x$, que confunde direções opostas e divide por zero.

**No guia:** [Seção 15.11](../../15-geometria/varredura.md) (ordenação angular e varredura).

**Testes:** os 7 casos oficiais, 300 casos com até 10 motores contra todos os subconjuntos e um caso com $N = 100$. Sem envio ao juiz.

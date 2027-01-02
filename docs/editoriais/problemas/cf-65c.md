---
title: "Harry Potter and the Golden Snitch"
description: "Editorial em português de Harry Potter and the Golden Snitch, do Codeforces."
problema: https://codeforces.com/problemset/problem/65/C
---

# Harry Potter and the Golden Snitch

<!-- editorial:problema -->

## Enunciado resumido

Um pomo de ouro parte de $(x_0, y_0, z_0)$ e percorre, com velocidade $v_s$, os segmentos que passam por $n + 1$ pontos do espaço. Harry está em $P$ e voa em qualquer direção com velocidade até $v_p$, com $v_p \ge v_s$. Qual é o primeiro instante em que ele pode pegar o pomo, e em que ponto? Se não consegue até o fim do percurso, responda `NO`.

**Limites:** $1 \le n \le 10^4$, números inteiros de até $10^4$ em valor absoluto e velocidades positivas. Pontos consecutivos são diferentes. Erro de até $10^{-6}$. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Fixe um instante $t$. Como saber se Harry consegue estar onde o pomo está?

??? dica "Dica 2"

    Se Harry alcança o pomo no instante $t$, ele consegue ficar junto dele depois? Por que isso depende de $v_p \ge v_s$?

??? dica "Dica 3"

    Se a resposta é "não" até certo instante e "sim" depois, que técnica encontra a mudança?

## Solução

**Fixar o instante.** No instante $t$, a posição $S(t)$ do pomo é conhecida. Harry consegue estar lá se a distância em linha reta couber no tempo:

$$|P - S(t)| \le v_p \cdot t$$

Se ele chega antes, pode esperar parado.

**Depois do primeiro "sim", é sempre "sim".** Se Harry alcança o pomo no instante $t$, basta segui-lo pelo mesmo caminho. Ele consegue, porque não é mais lento. A condição muda de falsa para verdadeira uma vez só, e a **busca binária** encontra essa mudança.

<figure class="figura" markdown="span">
![Gráfico do primeiro caso oficial. A distância de Harry até o pomo fica perto de 25, e a reta vp vezes t a encontra no instante 25,5.](../../assets/figuras/editoriais/problemas/cf-65c.svg){ .diagrama }
</figure>

**Em duas etapas.** Para não procurar o segmento a cada passo da busca:

1. percorra os pontos do percurso, somando o tempo de chegada em cada um. O primeiro em que a condição vale indica o segmento certo;
2. dentro desse segmento, faça busca binária na **fração** percorrida, de 0 a 1. A posição é $A + (B - A) \cdot f$, com uma conta igual para cada coordenada.

Cem passos deixam o erro da fração muito menor que o permitido.

**A folga.** Harry pode alcançar o pomo exatamente no fim do percurso. O arredondamento não pode transformar esse caso em `NO`, e por isso a comparação nos pontos usa uma folga de $10^{-9}$. O código usa `long double`. O caso em que Harry já começa junto do pomo é tratado antes.

!!! exemplo "Exemplo: o primeiro caso oficial"

    O percurso é um quadrado de lado 10, com as duas velocidades iguais a 1. Harry está em (5, 5, 25). Até cada canto, a distância é $\sqrt{25 + 25 + 625} \approx 25{,}98$.

    | Canto | Chegada do pomo | Harry alcança? |
    |---|---:|---|
    | (0, 10, 0) | 10 | não |
    | (10, 10, 0) | 20 | não |
    | (10, 0, 0) | 30 | sim |

    O encontro é entre os instantes 20 e 30. A busca chega a $t = 25{,}5$, com o pomo em (10; 4,5; 0). Conferindo: $5^2 + 0{,}5^2 + 25^2 = 650{,}25 = 25{,}5^2$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

A busca binária soma só 100 passos, uma vez.

**Sem busca.** Em cada segmento, a condição com igualdade é uma equação do segundo grau em $t$. Funciona, mas exige cuidado quando $v_p = v_s$, em que ela pode virar do primeiro grau.

## Código

```cpp title="Harry Potter and the Golden Snitch"
--8<-- "editoriais/problemas/cf-65c.cpp"
```

!!! cuidado "Erros comuns"

    -   Fazer a busca binária sobre a distância ao pomo, que sobe e desce. A condição certa compara a distância com $v_p \cdot t$.

    -   Comparar sem folga e perder o encontro no último ponto.

    -   Trocar a ordem das velocidades. A entrada dá primeiro $v_p$ e depois $v_s$.

    -   Recalcular a posição desde o começo em cada passo da busca. Com $n = 10^4$ e 100 passos ainda cabe, mas é desnecessário.

**No guia:** [Seção 15.14](../../15-geometria/espacial.md) (geometria espacial) e [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md) (busca binária).

**Testes:** os 3 casos oficiais, 600 casos aleatórios contra a solução com a equação do segundo grau (563 com encontro), dois casos com $n = 10^4$ e casos de encontro exato no último ponto. Sem envio ao juiz.

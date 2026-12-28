---
title: "Wipeout"
description: "Editorial em português de Wipeout, do AtCoder Beginner Contest 473."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Wipeout

<!-- editorial:abc473/g -->

## Enunciado resumido

Há $N$ cartas viradas para baixo, com os números de $1$ a $N$ em uma ordem sorteada uniformemente. Comece com $x = 1$. Enquanto $x \le N$, faça uma operação: escolha uma carta e vire-a. Se o número dela é $x$, coma a carta e aumente $x$ em $1$. Senão, desvire a carta, mas lembre-se do número dela.

Você joga de modo a minimizar o valor esperado do total de operações. Calcule a probabilidade de esse total ser exatamente $K$, módulo $998244353$.

**Limites:** $1 \le N \le 5 \cdot 10^5$; $N \le K \le 10^9$; valores inteiros. O limite de tempo é de $3$ s.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada carta é comida em uma operação. As outras operações são erros. Quais erros são inevitáveis?

??? dica "Dica 2"

    Restam $u$ cartas nunca viradas, e a carta $x$ ainda não apareceu. Você vira uma das $u$. Qual é a chance de acertar? Ela depende do que aconteceu antes?

??? dica "Dica 3"

    A quantidade de acertos é uma soma de variáveis independentes. Escreva a função geradora dela como um produto e procure um jeito de dobrar o número de fatores.

## Solução

Chamamos de *nova* uma carta que nunca foi virada. Virar uma carta nova é um *acerto* se o número dela é $x$, e um *erro* se não é.

**Passo 1: a chance de acertar.** Suponha que restem $u$ cartas novas.

-   Se a carta $x$ já foi vista, virar uma nova é erro na certa.

-   Se não foi, ela é uma das $u$ novas. Todas as ordens dos números que faltam são igualmente prováveis, então qualquer carta nova é a $x$ com probabilidade $1/u$, não importa o que aconteceu antes.

**Passo 2: a estratégia ótima.** Toda carta precisa ser virada pela primeira vez em algum momento, e isso ocorre uma vez com $u = N$, uma com $u = N - 1$, e assim por diante, até $u = 1$. Pelo passo 1, o número esperado de acertos é no máximo $\frac1N + \frac1{N-1} + \cdots + \frac11$. O total de operações é

$$
N + (\text{erros}) + (\text{viradas repetidas de cartas erradas}),
$$

em que $N$ conta as operações que comem uma carta, e os erros são $N$ menos os acertos. O mínimo é atingido exatamente quando:

-   só viramos uma carta nova se a carta $x$ ainda não foi vista;

-   nunca viramos de novo uma carta que sabemos não ser a $x$.

Ou seja: se você sabe onde está a carta $x$, coma-a; se não sabe, vire qualquer carta nova. A escolha da carta nova não faz diferença.

**Passo 3: a distribuição.** Nessa estratégia, o acerto com $u$ cartas novas tem probabilidade $1/u$ *seja qual for o passado*. Os $N$ eventos são, portanto, independentes. Se há $m$ acertos, o total de operações é $N + (N - m)$, e queremos a probabilidade de $m = 2N - K$.

A função geradora de um evento é $\frac{u-1}{u} + \frac{1}{u} z$: o expoente de $z$ conta o acerto. Como os eventos são independentes, multiplicamos:

$$
\prod_{u=1}^{N} \frac{z + u - 1}{u} =
\frac{z (z+1) (z+2) \cdots (z+N-1)}{N!}.
$$

A resposta é o coeficiente de $z^{2N-K}$. Se $2N - K < 1$, ela é $0$: o fator $z$ mostra que sempre há um acerto, o da última carta nova. Os coeficientes do numerador são os números de Stirling de primeira espécie, sem sinal.

**Passo 4: calcular o produto.** Multiplicar um fator por vez custa cerca de $N^2/2 \approx 1{,}25 \cdot 10^{11}$ passos. Em vez disso, dobramos o número de fatores. Seja $f_m(z) = z (z+1) \cdots (z+m-1)$. Então

$$
f_{2m}(z) = f_m(z) \cdot f_m(z + m), \qquad
f_{m+1}(z) = f_m(z) \cdot (z + m).
$$

Lendo os bits de $N$ do mais alto para o mais baixo, dobramos $m$ a cada bit e, se ele é $1$, acrescentamos um fator. O segundo caso é linear. O primeiro precisa dos coeficientes de $f_m(z + c)$, com $c = m$.

**Passo 5: deslocar um polinômio.** Se $f(z) = \sum_i a_i z^i$, o binômio de Newton dá o coeficiente de $z^j$ em $f(z + c)$:

$$
\sum_{i \ge j} a_i \binom{i}{j} c^{i-j} =
\frac{1}{j!} \sum_{i \ge j} (a_i\, i!) \cdot \frac{c^{i-j}}{(i-j)!}.
$$

A diferença dos índices dos dois fatores é sempre $j$. Invertendo a ordem do primeiro, a diferença vira soma, e temos uma convolução comum, que a NTT calcula. Cada dobra faz duas convoluções, e os tamanhos dobram. A soma é dominada pela última: $\bigO{N \log N}$.

!!! exemplo "Exemplo: uma partida e a conta para $N = 4$"

    Com as cartas na ordem $3, 1, 2, 4$, virando as novas da esquerda para a direita:

    | operação | $x$ | novas ($u$) | carta | o que acontece |
    |---|---|---|---|---|
    | 1 | 1 | 4 | 3 | erro |
    | 2 | 1 | 3 | 1 | acerto |
    | 3 | 2 | 2 | 2 | acerto |
    | 4 | 3 | 1 | 3 | já vista: come sem virar uma nova |
    | 5 | 4 | 1 | 4 | acerto |

    São $3$ acertos e $2 \cdot 4 - 3 = 5$ operações.

    Para a distribuição, partimos de $f_2 = z^2 + z$ e deslocamos por $2$: $f_2(z + 2) = z^2 + 5z + 6$. O produto é

    $$
    f_4 = (z^2 + z)(z^2 + 5z + 6) = z^4 + 6z^3 + 11z^2 + 6z.
    $$

    Dividindo por $4! = 24$, as probabilidades de $4$, $5$, $6$ e $7$ operações são $\frac{1}{24}$, $\frac{6}{24}$, $\frac{11}{24}$ e $\frac{6}{24}$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $N = 3$, o produto é $z(z+1)(z+2) = z^3 + 3z^2 + 2z$. Para $K = 4$, queremos o coeficiente de $z^2$: $\frac{3}{3!} = \frac12$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Wipeout"
--8<-- "editoriais/abc473/g.cpp"
```

Também dá para multiplicar os fatores por divisão e conquista, sem o deslocamento. O custo sobe para $\bigO{N \log^2 N}$.

!!! cuidado "Erros comuns"

    -   Tratar $K$ grande como índice. Para $K \ge 2N$, a resposta é $0$, e $2N - K$ é zero ou negativo.

    -   Achar que é preciso simular a dedução das últimas cartas. Quando resta uma só carta nova, a fórmula já dá acerto com probabilidade $1/1$ no momento em que ela é virada.

    -   No deslocamento, esquecer o $1/j!$ do fim ou ler o resultado da convolução sem desfazer a inversão.

    -   Dividir por $N!$ com divisão comum. É preciso usar o inverso módulo $998244353$.

**No guia:** [Seção 11.7](../../11-combinatoria-e-probabilidade/probabilidade.md), [Seção 11.5](../../11-combinatoria-e-probabilidade/sequencias.md) (números de Stirling, com a recorrência quadrática) e [Seção 12.7](../../12-matrizes-e-polinomios/ntt.md). O deslocamento de polinômios e a técnica de dobrar o produto não estão no guia.

**Testes:** os 3 exemplos oficiais; para $N \le 5$, o menor valor esperado entre todas as estratégias, que coincide com o do passo 2; para $N \le 8$, a estratégia jogada em todas as $N!$ ordens, com todos os valores de $K$ até $2N + 2$; e a recorrência de Stirling para todo $N \le 60$ e para $N = 511$, $512$, $1000$ e $1025$. Com $N = 5 \cdot 10^5$, o tempo ficou perto de $0{,}2$ s. Sem envio ao juiz.

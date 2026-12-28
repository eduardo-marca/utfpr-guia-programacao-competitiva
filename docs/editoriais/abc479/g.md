---
title: "Tuning"
description: "Editorial em português de Tuning, do AtCoder Beginner Contest 479."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Tuning

<!-- editorial:abc479/g -->

## Enunciado resumido

São dadas duas sequências de inteiros, $A_1, \ldots, A_N$ e $B_1, \ldots, B_N$. Queremos somar números racionais $c_i$ a cada $A_i$ e $d_i$ a cada $B_i$ para que

$$
(A_i + c_i)(B_j + d_j) = (A_j + c_j)(B_i + d_i)
$$

valha para todos os pares $i, j$. Imprima o menor valor possível de $\sum (\abs{c_i} + \abs{d_i})$, como uma fração irredutível $p/q$, no formato `p q`. Se a resposta for zero, imprima `0 1`.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $\abs{A_i}, \abs{B_i} \le 10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Desenhe os pontos $(A_i, B_i)$ no plano. O que a condição diz sobre os pontos depois do ajuste?

??? dica "Dica 2"

    Fixe uma reta pela origem. Qual é o jeito mais barato de levar um ponto até ela, pagando $\abs{c} + \abs{d}$? A escolha entre andar na horizontal e andar na vertical depende do ponto?

??? dica "Dica 3"

    Se todos andam na vertical até a reta $y = mx$, o custo total é uma soma de módulos em função de $m$. Onde fica o mínimo de uma soma dessas?

## Solução

**Passo 1: a condição é uma reta.** Seja $P_i = (A_i + c_i,\, B_i + d_i)$ o ponto ajustado. A condição diz que o produto vetorial de $P_i$ e $P_j$ é zero, ou seja, que os dois são paralelos como vetores. Valer para todos os pares equivale a dizer que *todos os pontos ajustados estão em uma mesma reta que passa pela origem*. Um ponto na própria origem está em todas essas retas e não atrapalha.

**Passo 2: o custo de um ponto.** Fixe a reta na direção $(u, v)$. O ponto ajustado está nela quando $(A + c)v = (B + d)u$, isto é, quando $cv - du = Bu - Av$. Daí

$$
\abs{Av - Bu} = \abs{cv - du} \le
\max(\abs{u}, \abs{v}) \cdot (\abs{c} + \abs{d}),
$$

e o custo é pelo menos $\abs{Av - Bu} / \max(\abs{u}, \abs{v})$. Esse valor é atingido andando em um único eixo: na vertical se $\abs{u} \ge \abs{v}$, e na horizontal caso contrário. A escolha só depende da *reta*, então **todos os pontos andam no mesmo eixo**.

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc479/g-1.svg){ .diagrama }
</figure>

Nesta figura, a reta é $y = x/2$ e o ponto é $(2, 3)$. A reta é mais deitada que em pé, e o caminho vertical é o mais barato para qualquer ponto.

**Passo 3: separar em dois problemas.** A resposta é o menor entre:

-   todos andam na vertical, até uma reta $y = mx$: $\displaystyle \min_m \sum_i \abs{A_i m - B_i}$;

-   todos andam na horizontal, até uma reta $x = my$: $\displaystyle \min_m \sum_i \abs{B_i m - A_i}$.

Não é preciso restringir $m$. Quando a reta é inclinada demais para o eixo escolhido, a conta dá o custo de um ajuste válido, só que não o mais barato. Ela nunca fica abaixo da resposta.

**Passo 4: a mediana ponderada.** Os dois problemas são iguais, com $A$ e $B$ trocados. No primeiro, para $A_i \ne 0$,

$$
\abs{A_i m - B_i} = \abs{A_i} \cdot \abs{m - \tfrac{B_i}{A_i}}.
$$

É a distância de $m$ até o ponto $B_i / A_i$, com peso $\abs{A_i}$. Ao andar com $m$ para a direita, a soma cai enquanto o peso à direita é maior que o peso à esquerda, e depois passa a subir. O mínimo está na *mediana ponderada*: ordenamos os pontos $B_i / A_i$ e paramos no primeiro em que o peso acumulado chega à metade do total. Os termos com $A_i = 0$ valem sempre $\abs{B_i}$ e não influem na escolha de $m$.

**Passo 5: contas exatas.** O melhor $m$ é uma fração $B_k / A_k$, e o custo é

$$
\frac{\sum_i \abs{A_i B_k - B_i A_k}}{\abs{A_k}}.
$$

O numerador é no máximo $2 \cdot 10^5 \cdot 2 \cdot 10^{12} = 4 \cdot 10^{17}$ e cabe em `long long`. Isso também mostra que o mínimo é racional, como o enunciado pede. No final, dividimos pelo mdc.

**Por que as ideias ingênuas falham.** Testar a reta de cada ponto custa $\bigO{N^2} = 4 \cdot 10^{10}$. Uma busca ternária em $m$ com `double` acha um valor aproximado, mas a saída exige a fração exata.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Os pontos são $(4, 3)$, $(1, 1)$ e $(-8, -6)$.

    |  | vertical |  |  | horizontal |  |
    |---|---|---|---|---|---|
    | ponto | $B_i / A_i$ | peso $\abs{A_i}$ |  | $A_i / B_i$ | peso $\abs{B_i}$ |
    | $(4, 3)$ | $3/4$ | 4 |  | $4/3$ | 3 |
    | $(1, 1)$ | $1$ | 1 |  | $1$ | 1 |
    | $(-8, -6)$ | $3/4$ | 8 |  | $4/3$ | 6 |
    | mediana | $m = 3/4$ |  |  | $m = 4/3$ |  |
    | custo | $\abs{3/4 - 1} = 1/4$ |  |  | $\abs{4/3 - 1} = 1/3$ |  |

    Nos dois casos, a melhor reta é a que já contém $(4, 3)$ e $(-8, -6)$, e só o ponto $(1, 1)$ se move. Ele paga menos na vertical: a resposta é $1/4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Tuning"
--8<-- "editoriais/abc479/g.cpp"
```

A função `menor_soma` troca o sinal dos dois valores quando $A_i < 0$. Isso não muda o módulo $\abs{A_i m - B_i}$ e deixa todos os denominadores positivos, o que permite comparar as frações por multiplicação cruzada.

!!! cuidado "Erros comuns"

    -   Deixar cada ponto escolher um eixo diferente, ou só resolver um dos dois problemas. No exemplo, só a versão horizontal daria $1/3$.

    -   Comparar frações com denominador negativo. A desigualdade se inverte, e a ordenação sai errada.

    -   Dividir por zero quando $A_i = 0$. E não basta ignorar esses termos: eles ficam fora da mediana, mas entram no custo.

    -   Comparar as duas respostas em `long long`. O produto cruzado chega a $4 \cdot 10^{23}$; o código usa `__int128`.

    -   Imprimir `0 5` no lugar de `0 1`. Dividir pelo mdc resolve, porque $\mdc(0, q) = q$.

**No guia:** [Seção 4.4.4](../../04-paradigmas/gulosos.md#mediana), que inclui a mediana ponderada, [Seção 15.2](../../15-geometria/vetores.md), para o produto vetorial, e [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md), para o mdc.

**Testes:** os 3 exemplos oficiais, 20000 casos com $N \le 6$ e valores até $6$ contra todas as direções inteiras pequenas, com cada ponto escolhendo o seu eixo, e um caso com $N = 2 \cdot 10^5$ e valores de $\pm 10^6$ de resposta conhecida. Sem envio ao juiz.

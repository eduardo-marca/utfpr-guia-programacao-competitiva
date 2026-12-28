---
title: "Similar Adjacent Subarrays"
description: "Editorial em português de Similar Adjacent Subarrays, do AtCoder Beginner Contest 485."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Similar Adjacent Subarrays

<!-- editorial:abc485/g -->

## Enunciado resumido

É dada uma sequência $A_1, \ldots, A_N$. Conte as triplas $0 \le a < b < c \le N$ com $b - a = c - b$ em que os blocos vizinhos $A_{a+1} \ldots A_b$ e $A_{b+1} \ldots A_c$, de mesmo tamanho, diferem em exatamente uma posição.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le A_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Fixe o tamanho $L$ dos blocos e marque as posições em que $A_i \ne A_{i+L}$. O que a tripla vira nessa marcação?

??? dica "Dica 2"

    Para cada $L$, coloque um ponto de controle a cada $L$ posições. Quantos pontos uma janela de tamanho $L$ contém? Quantos pontos existem, somando todos os $L$?

??? dica "Dica 3"

    A partir de um ponto de controle, ache as duas primeiras marcas à direita e as duas primeiras à esquerda. Elas bastam para contar as janelas que contêm esse ponto.

## Solução

Usamos índices a partir de $0$, como no código.

**Passo 1: trocar blocos por janelas.** Fixe o tamanho $L$. Dizemos que $i$ é uma *diferença* se $A_i \ne A_{i+L}$, para $0 \le i < N - L$. Os blocos que começam em $x$ e em $x + L$ diferem em exatamente uma posição se e só se a janela $[x, x + L - 1]$ contém exatamente uma diferença. Queremos contar essas janelas, para todo $L$.

**Passo 2: pontos de controle.** Para cada $L$, marcamos os pontos $p = 0, L, 2L, \ldots$ Toda janela de tamanho $L$ contém *exatamente um* deles, então podemos contar as janelas separadamente por ponto, sem repetir nenhuma. E são poucos pontos no total:

$$
\frac{N}{1} + \frac{N}{2} + \frac{N}{3} + \cdots = \bigO{N \log N}.
$$

**Passo 3: quatro diferenças bastam.** As janelas que contêm $p$ começam em $x$, com $p - L < x \le p$. Sejam:

-   $r_1 < r_2$ as duas primeiras diferenças a partir de $p$, para a direita;

-   $l_1 > l_2$ as duas primeiras antes de $p$, para a esquerda.

Quando uma delas não existe dentro do alcance das janelas, usamos a borda do alcance: $\mathit{fim} = \min(p + L, N - L)$ à direita e $\mathit{ini} = \max(p - L, -1)$ à esquerda. Uma janela com exatamente uma diferença é de um destes dois tipos:

-   *só contém $r_1$*: não pode conter $l_1$ nem $r_2$, então $x > l_1$, $x > r_1 - L$ e $x \le r_2 - L$. A quantidade de janelas é

    $$
    \max\bigl(0,\; r_2 - L - \max(l_1, r_1 - L)\bigr);
    $$

-   *só contém $l_1$*: não pode conter $l_2$ nem $r_1$, então $x > l_2$, $x \le l_1$ e $x \le r_1 - L$. A quantidade de janelas é

    $$
    \max\bigl(0,\; \min(l_1, r_1 - L) - l_2\bigr).
    $$

As bordas cuidam dos casos especiais. Se $r_1 = \mathit{fim}$, também $r_2 = \mathit{fim}$, e a primeira conta dá $0$. Se $l_1 = \mathit{ini}$, a segunda dá $0$. A condição $x \le r_2 - L \le \mathit{fim} - L$ também garante que a janela não passa do fim da sequência.

**Passo 4: achar as diferenças.** Procurar a primeira diferença a partir de $p$ é achar o maior trecho igual que começa em $p$ e em $p + L$. Com *hashing*, comparamos dois trechos em tempo constante, e uma busca binária acha o tamanho. Para a segunda diferença, recomeçamos uma posição depois da primeira. Para a esquerda, a busca é simétrica. São quatro buscas por ponto de controle.

**Por que a ideia ingênua falha.** Para um $L$ fixo, uma janela deslizante conta tudo em $\bigO{N}$. Mas há $N/2$ tamanhos, e o total fica na ordem de $N^2/4 = 10^{10}$ passos. Os pontos de controle ajudam porque, quando $L$ é grande, há poucos deles.

!!! exemplo "Exemplo: primeiro exemplo do enunciado, com $L = 2$"

    $A = (1, 2, 1, 3, 1, 2, 1)$. As diferenças são os $i$ de $0$ a $4$ com $A_i \ne A_{i+2}$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc485/g-1.svg){ .diagrama }
    </figure>

    | $p$ | $\mathit{ini}$ | $\mathit{fim}$ | $l_2$ | $l_1$ | $r_1$ | $r_2$ | só $r_1$ + só $l_1$ | janelas |
    |---|---|---|---|---|---|---|---|---|
    | 0 | $-1$ | 2 | $-1$ | $-1$ | 1 | 2 | $1 + 0$ | $x = 0$ |
    | 2 | 0 | 4 | 0 | 1 | 3 | 4 | $1 + 1$ | $x = 2$ e $x = 1$ |
    | 4 | 2 | 5 | 2 | 3 | 5 | 5 | $0 + 1$ | $x = 3$ |

    São $4$ janelas com $L = 2$. Com $L = 1$, os seis pares de vizinhos são diferentes e contam. Com $L = 3$, toda janela tem três diferenças. O total é $6 + 4 + 0 = 10$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log^2 N}$

**Memória:** $\bigO{N}$

</div>

Um fator $\log N$ vem da soma harmônica, e o outro, da busca binária.

## Código

```cpp title="Similar Adjacent Subarrays"
--8<-- "editoriais/abc485/g.cpp"
```

A função `iguais` compara $h_{i+t} - h_i B^t$ com $h_{j+t} - h_j B^t$, em que $t$ é o tamanho e $B$ é a base. Passando os termos para lados diferentes, sobra $h_{i+t} - h_{j+t} = (h_i - h_j) B^t$, com uma única multiplicação.

!!! cuidado "Erros comuns"

    -   Deixar as buscas irem além de $\mathit{ini}$ e $\mathit{fim}$. A contagem passa a incluir janelas que não contêm $p$, e elas são contadas de novo em outro ponto.

    -   Usar um módulo de $32$ bits. São dezenas de milhões de comparações, e colisões se tornam prováveis. O código usa $2^{61} - 1$ com base sorteada.

    -   Somar em `int`. A quantidade de triplas pode passar de $2^{31}$.

    -   Contar também a janela sem nenhuma diferença. Blocos iguais não servem, como mostra o exemplo 2.

**No guia:** [Seção 14.2](../../14-strings/hashing.md) e [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md). A soma harmônica aparece em [Seção 10.5](../../10-teoria-dos-numeros/fatoracao.md), na contagem de divisores. Outra forma de comparar trechos é [Seção 14.7](../../14-strings/suffix-array.md), com [Seção 5.3](../../05-estruturas-de-dados/sparse-table.md).

**Testes:** os 3 exemplos oficiais, todas as sequências de $1$ a $3$ com $N \le 9$ e $10000$ sequências quase periódicas com $N \le 60$, contra a contagem direta. Também 4 casos com $N = 2 \cdot 10^5$ e resposta conhecida; em entradas desse tamanho, o tempo ficou perto de $0{,}5$ s. Sem envio ao juiz.

---
title: "Increasing Popcount"
description: "Editorial em português de Increasing Popcount, do AtCoder Beginner Contest 476."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Increasing Popcount

<!-- editorial:abc476/g -->

## Enunciado resumido

O *popcount* de um número é a quantidade de algarismos $1$ na escrita binária dele. Dados $L$ e $R$, queremos dar um inteiro positivo $A_i$ a cada $i$ de $L$ a $R$ com esta regra: se $i < j$ e $A_i = A_j$, então $\operatorname{popcount}(i) < \operatorname{popcount}(j)$. Calcule o menor valor possível para o maior dos $A_i$. São $T$ casos de teste.

**Limites:** $1 \le T \le 10^4$; $1 \le L \le R \le 10^{18}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Pense nos $A_i$ como cores. Ache um grupo de números em que todos precisam de cores diferentes. Que forma tem a lista dos popcounts deles?

??? dica "Dica 2"

    Imagine primeiro que o intervalo é pequeno. Como calcular a resposta com uma DP que olha os números em ordem e guarda o último popcount escolhido?

??? dica "Dica 3"

    Agora considere todos os $2^k$ números que têm os mesmos bits mais altos. Quantos têm cada popcount? Dentro desse bloco, compensa misturar popcounts diferentes?

## Solução

Escrevemos $\mathit{pc}(i)$ para o popcount de $i$.

**Passo 1: trocar cores por uma subsequência.** Tome números $i_1 < i_2 < \cdots < i_t$ com $\mathit{pc}(i_1) \ge \mathit{pc}(i_2) \ge \cdots \ge \mathit{pc}(i_t)$. Dois deles nunca podem ter a mesma cor, então são necessárias pelo menos $t$ cores.

O melhor limite desse tipo é atingido. Seja $A_i$ o tamanho da maior subsequência com popcounts não crescentes que *termina* em $i$. Se $i < j$ e $\mathit{pc}(i) \ge \mathit{pc}(j)$, podemos pôr $j$ no fim da subsequência de $i$, e portanto $A_j > A_i$. Logo, cores iguais só aparecem quando $\mathit{pc}(i) < \mathit{pc}(j)$, como a regra pede. A resposta é o tamanho da maior subsequência não crescente de $\mathit{pc}(L), \mathit{pc}(L + 1), \ldots, \mathit{pc}(R)$.

**Passo 2: blocos.** O intervalo pode ter $10^{18}$ números, então precisamos tratá-los em grupos. Um *bloco* de tamanho $2^k$ começa em um múltiplo de $2^k$. Seus números têm os mesmos bits altos, com $b$ uns, e os $k$ bits baixos assumem todas as combinações. Assim, exatamente $\binom{k}{p - b}$ números do bloco têm popcount $p$. Todo intervalo se divide em no máximo cerca de $2 \log_2 R$ blocos: partindo de $L$, pegamos sempre o maior bloco que começa ali e cabe no que falta.

**Passo 3: um popcount por bloco.** Esta é a observação central.

!!! teorema "Lema 0.1"

    Dentro de um bloco, entre as subsequências não crescentes com popcounts em $[x, y]$, existe uma de tamanho máximo em que todos os números têm o mesmo popcount.

??? prova "Demonstração"

    Por indução em $k$. Com $k = 0$, só há um número. Para $k \ge 1$, podemos supor $b = 0$. As duas metades do bloco são blocos de tamanho $2^{k-1}$, e a segunda tem um bit $1$ a mais.

    Seja $m$ um popcount que separa as duas partes da subsequência: os da primeira metade ficam em $[m, y]$, e os da segunda, em $[x, m]$. Pela hipótese de indução, podemos trocar cada parte por um único popcount, $p$ na primeira e $q$ na segunda, com $p \ge m \ge q$, sem perder tamanho. Escrevendo $a(t) = \binom{k-1}{t}$, que vale $0$ fora de $0 \le t \le k - 1$, o tamanho é

    $$
    a(p) + a(q - 1).
    $$

    Se $p = q$, acabou. Se $p > q$, lembre que $a(t)$ é simétrica e diminui quando $t$ se afasta do centro $(k-1)/2$.

    -   Se $p + q \ge k - 1$, então $q$ está pelo menos tão perto do centro quanto $p$, e $a(q) \ge a(p)$. Usando $q$ nas duas metades, o tamanho é $a(q) + a(q - 1)$, que não é menor.

    -   Se $p + q < k - 1$, então $p - 1$ está pelo menos tão perto do centro quanto $q - 1$, e $a(p - 1) \ge a(q - 1)$. Usando $p$ nas duas metades, o tamanho é $a(p) + a(p - 1)$, que não é menor.

    Nos dois casos, o popcount usado continua em $[x, y]$.

Em uma subsequência ótima do intervalo todo, a parte de cada bloco ocupa uma faixa de popcounts, e as faixas não sobem de um bloco para o seguinte. Aplicando o lema a cada bloco, com a sua faixa, a subsequência passa a usar um popcount por bloco, continua não crescente e não fica menor.

**Passo 4: a DP.** Processamos os blocos em ordem. Seja $\mathit{dp}[p]$ o maior tamanho em que o popcount escolhido no último bloco foi $p$. Para um bloco com $k$ bits livres e $b$ uns fixos,

$$
\mathit{novo}[p] = \max_{q \ge p} \mathit{dp}[q] + \binom{k}{p - b},
$$

com binomial $0$ quando $p - b$ está fora de $[0, k]$. Percorrendo $p$ do maior para o menor, o máximo é mantido em uma variável, e um único vetor basta. A resposta é o maior valor de $\mathit{dp}$ no fim.

São no máximo cerca de $120$ blocos e $61$ popcounts. Com $T = 10^4$, isso dá menos de $10^8$ passos simples.

**Por que as ideias ingênuas falham.**

-   *Calcular a subsequência número a número* é impossível com $10^{18}$ números.

-   *Escolher um único popcount para o intervalo todo* e contar quantos números o têm. Funciona dentro de um bloco, mas não entre blocos. No intervalo $[3, 4]$, os popcounts são $2$ e $1$: a resposta é $2$, e cada popcount aparece só uma vez.

!!! exemplo "Exemplo: intervalo de 7 a 12"

    Os popcounts são $3, 1, 2, 2, 3, 2$. Os blocos são $\{7\}$, com $k = 0$ e $b = 3$; $\{8, \ldots, 11\}$, com $k = 2$ e $b = 1$; e $\{12\}$, com $k = 0$ e $b = 2$.

    |  | números com popcount |  |  | $\mathit{dp}$ depois do bloco |  |  |
    |---|---|---|---|---|---|---|
    | bloco | 3 | 2 | 1 | $p = 3$ | $p = 2$ | $p = 1$ |
    | $\{7\}$ | 1 | 0 | 0 | 1 | 1 | 1 |
    | $\{8, \ldots, 11\}$ | 1 | 2 | 1 | 2 | 3 | 2 |
    | $\{12\}$ | 0 | 1 | 0 | 2 | 4 | 3 |

    A resposta é $4$, com a subsequência $7, 9, 10, 12$, de popcounts $3, 2, 2, 2$. Um único popcount daria no máximo $3$. As cores do passo 1 são $A_7 = 1$, $A_8 = 2$, $A_9 = 2$, $A_{10} = 3$, $A_{11} = 2$ e $A_{12} = 4$. A cor $2$ aparece em $8$, $9$ e $11$, com popcounts $1 < 2 < 3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{T \log^2 R}$

**Memória:** $\bigO{\log^2 R}$

</div>

A memória é a da tabela de binomiais, calculada uma única vez.

## Código

```cpp title="Increasing Popcount"
--8<-- "editoriais/abc476/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Inverter a desigualdade. A regra proíbe a mesma cor também quando os popcounts são *iguais*, então a subsequência é não crescente, e não estritamente decrescente.

    -   Escrever `1 << k`. Com $k \ge 31$, é preciso `1LL << k`.

    -   Usar `__builtin_ctz` e `__builtin_popcount`, que recebem $32$ bits. As versões de $64$ bits terminam em `ll`.

    -   Escolher o bloco só pelos zeros no fim de $L$. Ele também precisa caber no que falta do intervalo.

**No guia:** [Seção 6.2](../../06-programacao-dinamica/classicos.md) (maior subsequência crescente), [Seção 11.2](../../11-combinatoria-e-probabilidade/binomiais.md) e [Seção 2.7](../../02-cpp-e-stl/bits.md). O passo 1 é um caso do teorema de Dilworth, citado na [Seção 9.5](../../09-fluxo-e-emparelhamento/emparelhamento.md). A divisão em blocos com prefixo fixo lembra a da [Seção 6.6](../../06-programacao-dinamica/digitos.md).

**Testes:** o exemplo oficial, todos os intervalos com $R \le 48$ contra o menor número de cores calculado por emparelhamento, todos com $R \le 600$ contra a subsequência calculada número a número, e os intervalos $[1, 2^k - 1]$ com $k \le 59$, em que a resposta é o binomial central. Com $T = 10^4$ e intervalos de quase $10^{18}$, o tempo ficou perto de $0{,}1$ s. Sem envio ao juiz.

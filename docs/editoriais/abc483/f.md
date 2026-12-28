---
title: "Sum of Mod of Linear"
description: "Editorial em português de Sum of Mod of Linear, do AtCoder Beginner Contest 483."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Sum of Mod of Linear

<!-- editorial:abc483/f -->

## Enunciado resumido

São dados $N$ pares $(A_i, B_i)$ e $Q$ perguntas. Cada pergunta traz um inteiro $x$ e pede o valor de

$$
\sum_{i=1}^{N} \bigl((x + A_i) \bmod B_i\bigr).
$$

**Limites:** $1 \le N \le 5 \cdot 10^5$; $0 \le A_i < B_i \le 5 \cdot 10^5$; $1 \le Q \le 2 \cdot 10^5$; $0 \le x \le 5 \cdot 10^5$. O tempo limite é de 2,5 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Os valores de $x$ são pequenos. Dá para calcular a resposta de *todos* de uma vez, passando de $x - 1$ para $x$?

??? dica "Dica 2"

    Quando $x$ aumenta $1$, um termo quase sempre aumenta $1$. Quando não aumenta, o que acontece? Com que frequência?

??? dica "Dica 3"

    Um termo com $B$ pequeno volta a zero muitas vezes. Mas quantos termos *diferentes* podem ter o mesmo $B$?

## Solução

**Cada termo é um dente de serra.** Seja $h_i(x) = (x + A_i) \bmod B_i$. Quando $x$ aumenta $1$, o valor sobe $1$, exceto quando chegaria a $B_i$: aí ele volta a zero, isto é, sobe $1$ e perde $B_i$. As perdas acontecem quando $x + A_i$ é múltiplo de $B_i$, ou seja, em

$$
x = d_i,\; d_i + B_i,\; d_i + 2B_i,\; \ldots, \quad\text{com } d_i = B_i - A_i.
$$

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc483/f-1.svg){ .diagrama }
</figure>

**Somar todos os termos.** Seja $R(x)$ a resposta para $x$, e seja $\mathit{perda}(x)$ a soma dos $B_i$ de todos os termos que voltam a zero exatamente em $x$. Então

$$
R(0) = \sum A_i, \qquad R(x) = R(x-1) + N - \mathit{perda}(x).
$$

Com o vetor $\mathit{perda}$ pronto, uma passada calcula $R$ para todo $x$ até $X = 5 \cdot 10^5$, e cada pergunta vira uma leitura do vetor.

**Preencher as perdas.** O termo $i$ marca cerca de $X/B_i$ posições. Se $B_i$ é grande, são poucas. Mas, com $N$ termos de $B_i = 1$, seriam $N \cdot X = 2{,}5 \cdot 10^{11}$ marcações. É aqui que a ideia direta falha.

**Juntar termos iguais.** Termos com o mesmo $A$ e o mesmo $B$ perdem nas mesmas posições. Juntamos todos em um só, com a perda multiplicada pela quantidade. Como $0 \le A < B$, sobram no máximo $B$ termos diferentes para cada $B$, e o custo de um valor de $B$ fica limitado a

$$
B \cdot \frac{X}{B} = X.
$$

**O custo total.** O pior caso usa os menores valores de $B$, cada um com todos os seus $B$ termos. Usar todos os valores até $L$ exige $1 + 2 + \cdots + L \approx L^2/2$ termos, e só temos $N$. Logo, $L \approx \sqrt{2N} = 1000$, e o total fica em torno de $X \sqrt{2N} = 5 \cdot 10^8$ somas. É muito, mas são somas simples. Para aproveitar o cache, o código percorre os blocos de tamanho $B$ do início ao fim e, dentro de cada bloco, os termos em ordem crescente de $d$. Assim, a memória é visitada em ordem.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Os pares são $(1, 3)$, $(2, 5)$ e $(0, 1)$. As primeiras perdas são de $3$ em $x = 2, 5, \ldots$; de $5$ em $x = 3, 8, \ldots$; e de $1$ em todo $x \ge 1$.

    | $x$ | $\mathit{perda}(x)$ | Conta | $R(x)$ |
    |---|---|---|---|
    | 0 | – | $1 + 2 + 0$ | 3 |
    | 1 | $1$ | $3 + 3 - 1$ | 5 |
    | 2 | $3 + 1 = 4$ | $5 + 3 - 4$ | 4 |
    | 3 | $5 + 1 = 6$ | $4 + 3 - 6$ | 1 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N + X \sqrt{N} + Q}$

**Memória:** $\bigO{N + X}$

</div>

## Código

```cpp title="Sum of Mod of Linear"
--8<-- "editoriais/abc483/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Não juntar os termos repetidos. O programa passa nos exemplos e estoura o tempo quando todos os $B_i$ são $1$.

    -   Usar `int` nas somas: $R(x)$ passa de $10^{11}$ quando há $5 \cdot 10^5$ termos grandes.

    -   Marcar uma perda em $x = 0$. A primeira é em $d_i = B_i - A_i$, que é pelo menos $1$.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) (vetor de diferenças) e [Seção 5.9](../../05-estruturas-de-dados/sqrt.md), com outras análises que terminam em $\sqrt{N}$.

**Testes:** os 3 exemplos oficiais, 400 casos aleatórios com $N \le 10$ contra a soma direta e três casos com $N = 5 \cdot 10^5$, incluindo o pior caso descrito acima, também conferidos com a soma direta. O pior caso, com $Q = 2 \cdot 10^5$, levou cerca de 0,7 s na máquina de teste. Sem envio ao juiz.

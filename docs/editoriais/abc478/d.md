---
title: "Range Set Insertion Query"
description: "Editorial em português de Range Set Insertion Query, do AtCoder Beginner Contest 478."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Range Set Insertion Query

<!-- editorial:abc478/d -->

## Enunciado resumido

Há $N$ conjuntos $S_1, \ldots, S_N$, todos vazios no início. São feitas $Q$ operações. A operação $i$ insere o valor $X_i$ em todos os conjuntos de $S_{L_i}$ a $S_{R_i}$. Diga quantos elementos cada conjunto tem no fim. Inserir um valor que já está no conjunto não muda nada.

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$; $1 \le L_i \le R_i \le N$; $1 \le X_i \le Q$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se todos os $X_i$ fossem diferentes, como responder com um vetor de diferenças?

??? dica "Dica 2"

    Valores diferentes não interferem entre si. Olhe só as operações com um mesmo valor $x$: que conjuntos têm $x$ no fim?

??? dica "Dica 3"

    Ordene os intervalos desse $x$ pela esquerda e conte de cada um só a parte que ainda não estava coberta.

## Solução

**O caso fácil.** Com valores todos diferentes, cada operação soma $1$ ao tamanho de cada conjunto de $L_i$ a $R_i$. Um vetor de diferenças faz isso em tempo constante por operação: $+1$ na posição $L_i$ e $-1$ na posição $R_i + 1$. No fim, a soma de prefixo dá os tamanhos.

**O problema são as repetições.** Se dois intervalos com o mesmo $x$ se cruzam, a parte comum seria contada duas vezes. Mas repetições só existem entre operações com o mesmo valor. Então separamos as operações por valor e, em cada grupo, trocamos os intervalos por outros que cobrem as mesmas posições *sem se cruzar*.

**Tirar os cruzamentos.** Ordenamos os intervalos do grupo pela esquerda e guardamos em `fim` a última posição já coberta. Para cada intervalo $[l, r]$, a parte nova é

$$
[\max(l, \mathit{fim} + 1),\ r].
$$

Se ela não é vazia, vai para o vetor de diferenças, e `fim` passa a ser $r$.

**Por que está certo.** Precisamos ver que toda posição de $[l, r]$ até `fim` já foi contada. O intervalo que terminou em `fim` começa em $l' \le l$, por causa da ordenação. Ele cobre tudo de $l'$ a `fim`, e isso inclui as posições de $l$ a `fim`. Já as posições depois de `fim` não foram cobertas por ninguém do grupo. Logo, cada posição que tem $x$ recebe $+1$ exatamente uma vez.

**Por que a ideia ingênua falha.** Inserir de verdade em cada conjunto exige até $N \cdot Q = 4 \cdot 10^{10}$ inserções, e os conjuntos podem ter esse mesmo número de elementos no total.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    São $8$ conjuntos e $5$ operações. Agrupando por valor:

    | $x$ | Intervalo | `fim` antes | Parte nova |
    |---|---|---|---|
    | 1 | $[2, 5]$ | 0 | $[2, 5]$ |
    | 1 | $[7, 8]$ | 5 | $[7, 8]$ |
    | 2 | $[1, 4]$ | 0 | $[1, 4]$ |
    | 2 | $[2, 5]$ | 4 | $[5, 5]$ |
    | 3 | $[3, 6]$ | 0 | $[3, 6]$ |

    Somando $1$ em cada parte nova, os tamanhos são $1, 2, 3, 3, 3, 1, 1, 1$. A posição $5$, por exemplo, está em $[2, 5]$, $[5, 5]$ e $[3, 6]$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q \log Q}$

**Memória:** $\bigO{N + Q}$

</div>

## Código

```cpp title="Range Set Insertion Query"
--8<-- "editoriais/abc478/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Não zerar `fim` ao mudar de valor. Cada $x$ tem a sua própria cobertura.

    -   Atualizar `fim = r` mesmo quando a parte nova é vazia. Com $[1, 9]$, $[2, 3]$ e $[4, 5]$, `fim` voltaria para $3$, e as posições $4$ e $5$ seriam contadas de novo.

    -   Criar o vetor de diferenças com $N + 1$ posições: o índice $R_i + 1$ pode valer $N + 1$.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md), sobre somas de prefixo e vetor de diferenças, e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md).

**Testes:** os 2 exemplos oficiais, 5000 casos aleatórios com $N \le 10$ e $Q \le 12$ contra conjuntos de verdade e 2 casos com $N = Q = 2 \cdot 10^5$. Sem envio ao juiz.

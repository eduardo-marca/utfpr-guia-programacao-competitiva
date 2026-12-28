---
title: "Count Cells in a Window"
description: "Editorial em português de Count Cells in a Window, do AtCoder Beginner Contest 477."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Count Cells in a Window

<!-- editorial:abc477/f -->

## Enunciado resumido

Numa grade de $N$ linhas e $M$ colunas, a linha $i$ tem as casas das colunas $L_i$ a $R_i$ pintadas de preto, e as outras são brancas. Responda a $Q$ consultas: quantas casas pretas há no retângulo formado pelas linhas de $A$ a $B$ e pelas colunas de $C$ a $D$?

**Limites:** $1 \le N, M, Q \le 2 \cdot 10^5$; $1 \le L_i \le R_i \le M$; $1 \le A \le B \le N$; $1 \le C \le D \le M$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Suponha que toda consulta tivesse $A = 1$. Que informação sobre as linhas de $1$ a $B$ bastaria guardar?

??? dica "Dica 2"

    As consultas são todas conhecidas desde o começo. Em que ordem é mais cômodo responder a elas?

??? dica "Dica 3"

    Guarde, para cada coluna, quantas casas pretas ela já tem. O que uma linha nova faz com esse vetor? E o que a consulta pede dele?

## Solução

**Passo 1: tirar uma das bordas.** Seja $f(k, C, D)$ o número de casas pretas nas linhas de $1$ a $k$ e nas colunas de $C$ a $D$. A resposta é

$$
f(B, C, D) - f(A - 1, C, D),
$$

a mesma subtração das somas de prefixo. Cada consulta vira dois pedidos, um para a linha $B$ e outro para a linha $A - 1$.

**Passo 2: varrer as linhas.** Descemos pela grade e mantemos $\mathit{col}_j$, o número de casas pretas da coluna $j$ nas linhas já vistas. Ao chegar à linha $k$:

-   somamos $1$ em $\mathit{col}_j$ para todo $j$ de $L_k$ a $R_k$;

-   respondemos aos pedidos da linha $k$, cada um igual a $\mathit{col}_C + \cdots + \mathit{col}_D$.

Os pedidos da linha $0$ valem $0$.

**Passo 3: a estrutura.** Precisamos somar um valor num intervalo e consultar a soma de um intervalo. Uma segment tree com *lazy propagation* faz isso, mas duas árvores de Fenwick bastam. Somar $v$ em todas as posições a partir de $l$ aumenta a soma do prefixo $1..i$, para $i \ge l$, em

$$
v\,(i - l + 1) = v \cdot i - v\,(l - 1).
$$

Guardamos $v$ numa árvore e $v\,(l - 1)$ na outra, ambos na posição $l$. A soma do prefixo $1..i$ é (soma da primeira até $i$) $\cdot\, i\, -$ (soma da segunda até $i$). Para parar em $r$, somamos $-v$ a partir de $r + 1$.

**Por que a ideia ingênua falha.** Percorrer as linhas de $A$ a $B$ em cada consulta e somar o tamanho de cada interseção está certo, mas custa até $N \cdot Q = 4 \cdot 10^{10}$ passos. Uma tabela de somas de prefixo em duas dimensões também não serve, porque teria $N \cdot M$ casas, a mesma quantidade.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As linhas pretas são $[2, 4]$, $[1, 1]$ e $[4, 6]$, em $6$ colunas:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc477/f-1.svg){ .diagrama }
    </figure>

    O contorno grosso é a segunda consulta: linhas $2$ e $3$, colunas de $3$ a $6$. O vetor $\mathit{col}$ depois de cada linha é:

    | linha | 1 | 2 | 3 | 4 | 5 | 6 | pedidos da segunda consulta |
    |---|---|---|---|---|---|---|---|
    | 1 | 0 | 1 | 1 | 1 | 0 | 0 | $f(1, 3, 6) = 1 + 1 + 0 + 0 = 2$ |
    | 2 | 1 | 1 | 1 | 1 | 0 | 0 |  |
    | 3 | 1 | 1 | 1 | 2 | 1 | 1 | $f(3, 3, 6) = 1 + 2 + 1 + 1 = 5$ |

    A resposta é $5 - 2 = 3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log M}$

**Memória:** $\bigO{N + M + Q}$

</div>

## Código

```cpp title="Count Cells in a Window"
--8<-- "editoriais/abc477/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Subtrair o pedido da linha $A$ em vez da linha $A - 1$. As casas da linha $A$ sumiriam da resposta.

    -   Responder aos pedidos da linha $k$ antes de somar o intervalo dela.

    -   Usar `int`. A grade toda preta tem $4 \cdot 10^{10}$ casas, e os valores da segunda árvore também passam de $2^{31}$.

    -   Esquecer que $R_i + 1$ pode ser $M + 1$, fora do vetor.

**No guia:** [Seção 5.4](../../05-estruturas-de-dados/fenwick.md), que traz a versão com atualização e consulta em intervalo, e [Seção 16.2](../../16-topicos-adicionais/offline.md). A varredura também aparece na [Seção 15.11](../../15-geometria/varredura.md).

**Testes:** os 2 exemplos oficiais, $20000$ grades aleatórias com $N, M \le 7$ contra a contagem casa a casa e 2 casos com $N = M = Q = 2 \cdot 10^5$ e resposta conhecida. Sem envio ao juiz.

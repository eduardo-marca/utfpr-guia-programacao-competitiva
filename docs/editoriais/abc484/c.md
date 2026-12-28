---
title: "Move One Card"
description: "Editorial em português de Move One Card, do AtCoder Beginner Contest 484."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Move One Card

<!-- editorial:abc484/c -->

## Enunciado resumido

São dadas duas listas de inteiros, $A$ e $B$, de tamanho $N$. Você deve fazer *exatamente uma* operação em $A$: retirar um elemento e inseri-lo em qualquer posição da lista restante, inclusive nas pontas ou de volta no lugar de origem. Diga se é possível que $A$ fique igual a $B$.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $1 \le A_i, B_i \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quando um elemento vai da posição $i$ para a posição $j$, o que acontece com os que estão fora do trecho entre $i$ e $j$? E com os de dentro?

??? dica "Dica 2"

    Ache a primeira e a última posição em que $A$ e $B$ diferem. Que elemento de $A$ deve ter se movido?

## Solução

**O efeito da operação.** Levar um elemento da posição $i$ para uma posição $j$ à direita desloca uma casa para a esquerda tudo o que estava entre elas. O resto não muda. Em outras palavras, a operação *gira* um trecho da lista em uma casa. Levar um elemento para a esquerda gira o trecho no outro sentido.

**Qual trecho girar.** Se $A = B$, basta devolver um elemento ao seu lugar, e a resposta é `Yes`. Senão, sejam $l$ e $r$ a primeira e a última posição em que as listas diferem. Só há dois candidatos:

-   levar $A_l$ até a posição $r$;

-   levar $A_r$ até a posição $l$.

Testamos os dois e comparamos o resultado com $B$.

**Por que não é preciso testar trechos maiores.** O trecho girado precisa conter $l$ e $r$, mas poderia ir além. Suponha que levar $A_i$ até $j$, com $i \le l$ e $r \le j$, transforme $A$ em $B$. Para $k$ de $i$ a $l - 1$, a posição $k$ recebe $A_{k+1}$ e, mesmo assim, não muda. Logo, $A_i = A_{i+1} = \cdots = A_l$. Do mesmo modo, à direita de $r$, as posições de $r + 1$ a $j$ não mudam e a posição $j$ recebe $A_i$, o que dá $A_{r+1} = \cdots = A_j = A_i$. Assim, a parte extra só contém cópias do elemento movido, e levar $A_l$ até $r$ dá o mesmo resultado. O outro sentido é simétrico.

**Por que as ideias ingênuas falham.** Testar todos os pares $(i, j)$ são $4 \cdot 10^{10}$ operações, cada uma com uma comparação de listas. Conferir apenas se $A$ e $B$ têm os mesmos elementos não basta: de $(1, 2, 3, 4)$ não se chega a $(2, 1, 4, 3)$ com um só movimento.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As listas diferem da posição $4$ à $6$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc484/c-1.svg){ .diagrama }
    </figure>

    O trecho de $A$ é $(4, 2, 1)$. Levar o $4$ para o fim daria $(2, 1, 4)$, que não serve. Levar o $1$ para o começo dá $(1, 4, 2)$, igual ao trecho de $B$. A resposta é `Yes`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Move One Card"
--8<-- "editoriais/abc484/c.cpp"
```

A função `rotate(p, q, f)` gira o trecho de `p` até antes de `f` de modo que o elemento apontado por `q` passe a ser o primeiro.

!!! cuidado "Erros comuns"

    -   Testar só um dos sentidos.

    -   Responder `No` quando $A = B$. A operação é obrigatória, mas pode devolver o elemento ao lugar de origem.

    -   Procurar $l$ e $r$ sem tratar $A = B$ antes: os laços sairiam do vetor.

    -   Errar o fim do `rotate`. O terceiro argumento é a posição seguinte à última do trecho.

**No guia:** [Seção 2.6](../../02-cpp-e-stl/algoritmos.md), sobre os algoritmos da biblioteca padrão.

**Testes:** os 4 exemplos oficiais; todos os pares de listas com $N \le 5$ e valores até $\min(N, 3)$ contra a execução de todas as operações; 3 casos com $N = 2 \cdot 10^5$. Sem envio ao juiz.

---
title: "Bento Packing"
description: "Editorial em português de Bento Packing, do AtCoder Beginner Contest 479."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Bento Packing

<!-- editorial:abc479/c -->

## Enunciado resumido

Há $N$ acompanhamentos. O $i$-ésimo tem sabor $A_i$ e volume $B_i$. Escolha alguns deles, ou nenhum, com volume total no máximo $W$, para colocar em uma marmita. Imprima o maior sabor total possível.

**Limites:** $1 \le N \le 20$; $1 \le W \le 10^9$; $1 \le A_i, B_i \le 10^9$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Este é o problema da mochila. Qual dos limites é grande demais para a DP de sempre? E qual é pequeno?

??? dica "Dica 2"

    Quantos subconjuntos existem com $N = 20$?

## Solução

Com $N \le 20$, há no máximo $2^{20} \approx 10^6$ subconjuntos. Podemos testar todos: somamos o sabor e o volume de cada um, e ficamos com o maior sabor entre os que cabem.

Para gerar os subconjuntos, usamos os inteiros de $0$ a $2^N - 1$. O bit $i$ do número diz se o acompanhamento $i$ foi escolhido. O número $0$ é o conjunto vazio, que sempre cabe.

**Por que outras ideias falham.**

-   *A DP da mochila por volume* usa uma tabela com $W + 1$ posições. Com $W = 10^9$, ela não cabe na memória nem no tempo.

-   *O guloso* por sabor por unidade de volume não é ótimo. No primeiro exemplo, $W = 13$, e a ordem do guloso é $(8, 6)$, $(3, 3)$, $(4, 5)$, $(5, 9)$, em pares (sabor, volume). Ele pega os dois primeiros, com volume $9$, e nenhum outro cabe. O sabor é $11$, mas a resposta é $12$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $W = 13$ e os pares são $(4, 5)$, $(3, 3)$, $(5, 9)$ e $(8, 6)$. Alguns dos $16$ subconjuntos:

    | escolhidos | sabor | volume | cabe? |
    |---|---|---|---|
    | 2 e 4 | 11 | 9 | sim |
    | 1 e 4 | 12 | 11 | sim |
    | 3 e 4 | 13 | 15 | não |
    | 1, 2 e 4 | 15 | 14 | não |

    O melhor que cabe tem sabor $12$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^N \cdot N}$

**Memória:** $\bigO{N}$

</div>

São cerca de $2 \cdot 10^7$ passos simples.

## Código

```cpp title="Bento Packing"
--8<-- "editoriais/abc479/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar em `int`. O sabor e o volume chegam a $2 \cdot 10^{10}$.

    -   Começar a resposta com um valor negativo e pular o conjunto vazio. No segundo exemplo, nada cabe, e a resposta é $0$.

    -   Trocar a ordem na leitura: primeiro vem o sabor $A_i$, depois o volume $B_i$.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md) e [Seção 3.8](../../03-tecnicas-fundamentais/bits.md). A mochila por volume está em [Seção 6.3](../../06-programacao-dinamica/mochila.md). Com $N$ perto de $40$, a saída seria [Seção 4.3](../../04-paradigmas/meet-in-the-middle.md).

**Testes:** os 3 exemplos oficiais, 3000 casos com $N \le 10$ e $W \le 60$ contra a mochila por volume, e um caso com $N = 20$ em que tudo cabe. Sem envio ao juiz.

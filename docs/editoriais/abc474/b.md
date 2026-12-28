---
title: "Exit Order"
description: "Editorial em português de Exit Order, do AtCoder Beginner Contest 474."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Exit Order

<!-- editorial:abc474/b -->

## Enunciado resumido

Os assentos de um cinema vão de $1$ a $N$, todos ocupados. O público deve sair em grupos de $10$: primeiro os assentos de $1$ a $10$, depois os de $11$ a $20$, e assim por diante. O último grupo pode ter menos de $10$ pessoas. Dentro de um grupo, a ordem é livre. A $i$-ésima pessoa a sair estava no assento $P_i$. Responda `Yes` se a regra foi respeitada e `No` caso contrário.

**Limites:** $10 \le N \le 100$; $P$ é uma permutação de $1, \ldots, N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quais assentos podem aparecer nas $10$ primeiras saídas? E nas $10$ seguintes?

??? dica "Dica 2"

    Como calcular o número do grupo de um assento com uma só divisão? Fica mais fácil se a contagem começar em $0$.

## Solução

Se a regra foi respeitada, as saídas de $1$ a $10$ são do primeiro grupo, as de $11$ a $20$ são do segundo, e assim por diante. Então a pessoa que sai na posição $i$ precisa ser do grupo que ocupa a posição $i$.

Contando a partir de $0$, o grupo de um número $x$ é $\floor{x / 10}$: os números de $0$ a $9$ dão $0$, os de $10$ a $19$ dão $1$. A posição $i$ e o assento $P_i$ começam em $1$, então subtraímos $1$ de cada um. A condição é

$$
\floor{(i - 1) / 10} = \floor{(P_i - 1) / 10}
\quad \text{para todo } i.
$$

**Por que isso basta.** Se a condição vale para todo $i$, as posições de cada grupo recebem só pessoas daquele grupo. Cada grupo sai junto e na ordem certa, e a ordem interna não importa. No sentido contrário, uma única posição com alguém de outro grupo já quebra a regra.

!!! exemplo "Exemplo: segundo exemplo do enunciado"

    Com $N = 11$, a primeira pessoa a sair é a do assento $11$. A posição $1$ é do grupo $\floor{0 / 10} = 0$, e o assento $11$ é do grupo $\floor{10 / 10} = 1$. Os grupos são diferentes, e a resposta é `No`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Exit Order"
--8<-- "editoriais/abc474/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Dividir sem subtrair $1$. O assento $10$ iria para o segundo grupo.

    -   Exigir que $P$ esteja em ordem crescente. Dentro do grupo, qualquer ordem vale.

    -   Percorrer os grupos com um laço que sempre lê $10$ pessoas. Quando $N$ não é múltiplo de $10$, o último grupo é menor.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md), na parte sobre simulação.

**Testes:** os 2 exemplos oficiais e 20 000 casos aleatórios com $N$ até $100$ contra a comparação de cada grupo ordenado. Sem envio ao juiz.

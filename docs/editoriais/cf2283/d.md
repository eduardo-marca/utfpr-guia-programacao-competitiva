---
title: "Black, Gray and White"
description: "Editorial em português de Black, Gray and White, do Educational Codeforces Round 196."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Black, Gray and White

<!-- editorial:cf2283/d -->

## Enunciado resumido

É dada uma árvore com $n$ vértices, todos brancos. Escolhemos um inteiro $k$ de $1$ a $2n$. Depois, para cada $i$ de $1$ a $n$, em ordem, se existe o vértice $k - i$ e ele é diferente de $i$:

-   os vértices $i$ e $k - i$ ficam pretos, qualquer que seja a cor deles;

-   os vértices ainda *brancos* do caminho entre os dois ficam cinza.

Queremos o maior número possível de vértices pretos e, entre as escolhas que empatam, o maior número de cinzas. Imprima qualquer $k$ ótimo.

**Limites:** até $10^4$ casos de teste; $3 \le n \le 3 \cdot 10^5$, e a soma dos $n$ também; tempo limite de 2 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Esqueça a árvore por um momento. Para um $k$ fixo, quais vértices ficam pretos?

??? dica "Dica 2"

    Quantos vértices sobram sem par quando $n$ é par? E quando é ímpar? Quais valores de $k$ conseguem isso?

??? dica "Dica 3"

    Restam poucos candidatos, cada um com um único vértice $v$ que não fica preto. Quando $v$ está no caminho entre dois outros vértices?

## Solução

**Os pretos não dependem da árvore.** O vértice $i$ fica preto quando $1 \le k - i \le n$ e $k - i \ne i$. Preto nunca volta a ser cinza, então a ordem das operações não importa. Contando os vértices que têm par:

-   com $k \le n$, só os de $1$ a $k - 1$ podem ter par;

-   com $k = n + 1$, todos têm, exceto o do meio, $\frac{n+1}{2}$, que existe quando $n$ é ímpar;

-   com $k \ge n + 2$, só os de $k - n$ a $n$ podem ter par.

**$n$ par.** Com $k = n + 1$, todos ficam pretos. Não há o que melhorar.

**$n$ ímpar.** Os vértices pretos vêm em pares, então são no máximo $n - 1$. Há exatamente três valores de $k$ que deixam um só vértice de fora:

| $k$ | vértice $v$ sem par |
|---|---|
| $n$ | $n$ |
| $n + 1$ | $(n+1)/2$ |
| $n + 2$ | $1$ |

Os outros valores deixam pelo menos dois de fora. Falta o desempate: há no máximo um cinza, que é o próprio $v$. Basta achar um candidato em que $v$ esteja no caminho de algum par.

**Quando $v$ está no caminho.** Remova $v$: a árvore se divide em componentes, uma por vizinho de $v$. O caminho entre $x$ e $y$ passa por $v$ exatamente quando $x$ e $y$ estão em componentes diferentes. Uma DFS a partir de cada vizinho rotula as componentes, e depois comparamos os rótulos de cada par $(i, k - i)$.

Testamos $k = n$ e $k = n + 2$. Se nenhum dá um cinza, $n + 1$ é ótimo: ou ele dá um cinza, ou nenhum dos três dá.

**Por que as ideias ingênuas falham.** Simular todos os $2n$ valores de $k$, andando pelos caminhos, custa até $\bigO{n^3}$. E responder sempre $n + 1$ acerta os pretos, mas pode perder o cinza, como no exemplo.

!!! exemplo "Exemplo: terceiro caso do enunciado"

    A árvore é um caminho:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/cf2283/d-1.svg){ .diagrama }
    </figure>

    -   $k = 5$: os pares são $(1, 4)$ e $(2, 3)$. O vértice $5$ é uma ponta e não está em caminho nenhum: $4$ pretos e $1$ branco.

    -   $k = 6$: os pares são $(1, 5)$ e $(2, 4)$. O vértice $3$ separa os dois pares, mas não está dentro de nenhum caminho: também fica branco.

    -   $k = 7$: os pares são $(2, 5)$ e $(3, 4)$. O caminho de $2$ a $5$ passa pelo vértice $1$, que fica cinza.

    A resposta é $7$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Black, Gray and White"
--8<-- "editoriais/cf2283/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar só $k = n + 1$.

    -   Usar DFS recursiva. Em um caminho com $3 \cdot 10^5$ vértices, a recursão pode estourar a pilha; o código usa uma pilha explícita.

    -   Esquecer que $k$ pode passar de $n$: o par de $i$ só existe se $k - i \le n$, e por isso o laço começa em $\max(1, k - n)$.

    -   Comparar a saída com a do enunciado. No primeiro caso, este código imprime $7$ e o enunciado, $6$. Os dois dão $4$ pretos e $1$ cinza.

**No guia:** [Seção 7.3](../../07-grafos/dfs.md) e [Seção 8.1](../../08-arvores/propriedades.md).

**Testes:** um verificador que simula as operações para todo $k$, em todas as $1440$ árvores rotuladas com $3 \le n \le 6$, que incluem as do exemplo oficial, e em $2000$ árvores aleatórias com $n \le 15$; e um caminho com $299999$ vértices. Sem envio ao juiz.

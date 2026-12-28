---
title: "Make them monochrome"
description: "Editorial em português de Make them monochrome, do AtCoder Beginner Contest 484."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Make them monochrome

<!-- editorial:abc484/f -->

## Enunciado resumido

É dada uma lista $A$ de $N$ inteiros, em que cada elemento é positivo ou vale $-1$. Processe $Q$ consultas de dois tipos:

-   `1 i x`: troque $A_i$ por $x$;

-   `2 l r`: diga se é possível deixar $A_l, \ldots, A_r$ todos iguais trocando cada $-1$ do trecho por um inteiro positivo à sua escolha. A consulta não altera a lista.

**Limites:** $1 \le N, Q \le 3 \cdot 10^5$; $A_i$ e $x$ estão entre $-1$ e $10^6$ e nunca valem $0$; $1 \le i \le N$; $1 \le l \le r \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O $-1$ é um coringa. Quando exatamente a resposta é `No`?

??? dica "Dica 2"

    Que resumo de um trecho basta para responder à consulta? Quantos casos ele tem?

??? dica "Dica 3"

    Dá para calcular o resumo de um trecho a partir dos resumos das suas duas metades?

## Solução

**O que importa em um trecho.** A resposta é `No` exatamente quando há dois valores positivos diferentes no trecho. Se há um só valor, trocamos os coringas por ele; se só há coringas, qualquer valor serve. Então cada trecho tem um de três resumos:

-   só coringas, representado por $-1$;

-   um único valor positivo $v$, representado por $v$;

-   conflito, representado por $0$, que nunca aparece na entrada.

**Juntar dois resumos.** O $-1$ não altera o outro resumo. Dois valores iguais continuam iguais. Em qualquer outro caso, o resultado é conflito, e um conflito nunca se desfaz. O resumo de um elemento sozinho é o próprio $A_i$. Essa junção é associativa, porque o resultado só depende de quais valores positivos aparecem no trecho.

Uma operação associativa, com trocas de um elemento e consultas em intervalos, é o uso básico de uma *segment tree*. A troca recalcula os nós no caminho da folha até a raiz, e a consulta junta $\bigO{\log N}$ nós.

**Por que as ideias ingênuas falham.** Percorrer o trecho a cada consulta custa até $9 \cdot 10^{10}$ passos no total. Guardar a posição do próximo valor diferente responde às consultas, mas uma única troca pode alterar quase todas essas posições.

!!! exemplo "Exemplo: primeiras consultas do exemplo do enunciado"

    Cada nó mostra o resumo do seu trecho, para $A = (5, -1, 3, -1, 2, 3, 4, 5)$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc484/f-1.svg){ .diagrama }
    </figure>

    1.  A consulta de $3$ a $6$ junta os dois nós destacados, $3$ e $0$. O resultado é $0$, conflito, e a resposta é `No`.

    2.  A troca $A_5 = -1$ muda a folha de $2$ para $-1$. O pai dela passa a juntar $-1$ e $3$, e seu resumo vira $3$.

    3.  A mesma consulta agora junta $3$ e $3$. O resultado é $3$, e a resposta é `Yes`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Make them monochrome"
--8<-- "editoriais/abc484/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Tratar a junção de $0$ com $-1$ como coringa. O conflito tem de permanecer.

    -   Alterar a lista ao responder a uma consulta do tipo 2. A troca dos coringas é só hipotética.

    -   Usar $0$ como valor inicial do resultado da consulta. O elemento neutro aqui é $-1$.

    -   Usar `endl` em até $3 \cdot 10^5$ linhas. Ele descarrega a saída a cada linha e pode custar o tempo todo.

**No guia:** [Seção 5.5](../../05-estruturas-de-dados/segtree.md) e [Seção 5.7](../../05-estruturas-de-dados/segtree-adaptar.md), sobre a escolha do que guardar em cada nó.

**Testes:** o exemplo oficial, 3000 casos aleatórios com $N \le 12$ e 30 consultas contra a varredura do trecho e um caso com $N = Q = 3 \cdot 10^5$. Sem envio ao juiz.

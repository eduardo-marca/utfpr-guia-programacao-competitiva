---
title: "Maximize One MEX"
description: "Editorial em português de Maximize One MEX, do Codeforces Round 1130 (Div. 2)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Maximize One MEX

<!-- editorial:cf2272/a -->

## Enunciado resumido

O MEX de uma coleção é o menor inteiro não negativo que não aparece nela. É dada uma permutação $a_1, \ldots, a_n$ dos inteiros de $0$ a $n - 1$. Podemos trocar de lugar, no máximo uma vez, dois elementos de posições diferentes. Depois disso, $f_i$ é o MEX de $a_1, \ldots, a_i$.

Dado $k$, imprima as duas posições cuja troca torna o $k$-ésimo maior valor entre $f_1, \ldots, f_n$ o maior possível, ou $-1$ se nenhuma troca for necessária. Qualquer resposta ótima é aceita.

**Limites:** até $50$ casos de teste; $2 \le n \le 100$; $1 \le k \le n$; a soma dos $n$ é no máximo $100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Ao aumentar o prefixo, o MEX pode diminuir? Então qual dos $f_i$ é o $k$-ésimo maior?

??? dica "Dica 2"

    O problema passa a ser sobre um único prefixo. Que valor precisa entrar nele para o MEX crescer?

??? dica "Dica 3"

    Alguém tem de sair do prefixo. Quem atrapalha menos?

## Solução

**Observação 1: só um prefixo importa.** Um prefixo maior contém o menor, então $f_1 \le f_2 \le \cdots \le f_n$. O $k$-ésimo maior valor é $f_p$, com $p = n - k + 1$. Queremos maximizar o MEX dos $p$ primeiros elementos.

**Observação 2: há um teto.** Com $p$ valores distintos, o MEX é no máximo $p$, e só chega a $p$ quando o prefixo contém exatamente $0, 1, \ldots, p - 1$. Nesse caso não há o que melhorar, e a resposta é $-1$.

**A troca.** Seja $x < p$ o MEX atual do prefixo. Enquanto $x$ estiver fora, o MEX não passa de $x$. Logo, a troca precisa trazer $x$ para dentro. Em seu lugar mandamos embora o **maior** elemento $M$ do prefixo.

**Por que está correto.** Primeiro, $M > x$: se todos os $p$ valores fossem menores que $x$, seriam no máximo $x$ valores, e $x < p$. Seja $y$ o segundo menor valor que falta no prefixo. Uma troca só traz um valor, então nenhuma passa de MEX $y$. Há dois casos:

-   se $M > y$, a saída de $M$ não atrapalha, e o MEX novo é $y$;

-   se $M < y$, então $x$ é o único valor menor que $M$ que falta. O prefixo novo é exatamente $0, 1, \ldots, M - 1$, e o MEX chega ao teto $p$.

!!! exemplo "Exemplo: terceiro caso do exemplo oficial"

    Com $n = 5$, $k = 2$ e $a = (0, 2, 1, 4, 3)$, o prefixo tem tamanho $p = 5 - 2 + 1 = 4$. Em $(0, 2, 1, 4)$, o MEX é $3$, que está na posição 5, e o maior elemento é $4$, na posição 4. Trocamos as posições 4 e 5. Os valores de $f$ passam de $(1, 1, 3, 3, 5)$ para $(1, 1, 3, 4, 5)$, e o segundo maior sobe de $3$ para $4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

Com $n \le 100$, testar todas as $\binom{n}{2}$ trocas e recalcular os MEX também cabe no tempo.

## Código

```cpp title="Maximize One MEX"
--8<-- "editoriais/cf2272/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $p = k$ ou $p = n - k$. O maior valor ($k = 1$) é $f_n$, então $p = n - k + 1$.

    -   Mandar embora um elemento qualquer, como o último do prefixo. Se ele for menor que $x$, o MEX diminui.

    -   Imprimir os valores trocados em vez das posições, ou posições a partir de $0$.

    -   Imprimir duas posições quando a resposta é $-1$. Para $k = 1$ ela é sempre $-1$, pois $f_n = n$.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md) (problemas construtivos) e [Seção 4.4](../../04-paradigmas/gulosos.md).

**Testes:** o exemplo oficial e todas as permutações com $n \le 6$, para todo $k$, contra a melhor de todas as trocas. Sem envio ao juiz.

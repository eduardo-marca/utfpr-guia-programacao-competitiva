---
title: "Visible Numbers"
description: "Editorial em português de Visible Numbers, do AtCoder Beginner Contest 488."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Visible Numbers

<!-- editorial:abc488/f -->

## Enunciado resumido

Há $N$ cartas; a carta $i$ tem o número $A_i$ na frente e $B_i$ no verso. Cada carta é posta na mesa com um dos lados para cima, com probabilidade $\frac12$ para cada lado e de forma independente. Seja $X$ a quantidade de números *distintos* visíveis. Calcule o valor esperado de $X^2$, módulo $998244353$.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $1 \le A_i, B_i \le 2N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Comece por $E[X]$. Escreva $X$ como soma de variáveis que valem $0$ ou $1$, uma para cada número.

??? dica "Dica 2"

    Eleve essa soma ao quadrado. O valor esperado de $X^2$ vira uma soma sobre pares de números.

??? dica "Dica 3"

    Para quase todos os pares $(v, w)$, os dois números são independentes. Quais são as exceções, e quantas podem existir?

## Solução

**Variáveis indicadoras.** Seja $I_v = 1$ se o número $v$ está visível e $0$ se não está. Então $X = \sum_v I_v$. Como $I_v^2 = I_v$,

$$
E[X^2] = \sum_v E[I_v] + \sum_{v \ne w} E[I_v I_w],
$$

em que a segunda soma percorre os pares ordenados. $E[I_v I_w]$ é a probabilidade de $v$ e $w$ estarem *ambos* visíveis.

**Um número.** É mais fácil calcular a probabilidade $q_v$ de $v$ *não* aparecer, porque isso exige que todas as cartas com $v$ mostrem o outro lado. Se $v$ está em $d_v$ cartas, $q_v = 2^{-d_v}$. Há uma exceção: se alguma carta tem $v$ dos dois lados, $v$ sempre aparece e $q_v = 0$. Escrevemos $p_v = 1 - q_v$.

**Dois números.** Por inclusão-exclusão,

$$
P(v \text{ e } w) = 1 - q_v - q_w + P(\text{nem } v \text{ nem } w).
$$

-   Se *nenhuma* carta contém $v$ e $w$, os dois dependem de cartas diferentes e são independentes: $P(\text{nem } v \text{ nem } w) = q_v q_w$, e a expressão vira $p_v p_w$.

-   Se *alguma* carta é $\{v, w\}$, um dos dois está sempre visível: $P(\text{nem } v \text{ nem } w) = 0$, e a expressão vira $p_v p_w - q_v q_w$.

**Juntando tudo.** Fingimos que todos os pares são independentes e corrigimos os que não são. Seja $D$ o conjunto dos pares $\{v, w\}$, com $v \ne w$, que aparecem em alguma carta:

$$
E[X^2] = \sum_v p_v + \Bigl(\sum_v p_v\Bigr)^2 - \sum_v p_v^2
- 2 \sum_{\{v, w\} \in D} q_v q_w.
$$

O fator $2$ aparece porque a soma original é sobre pares ordenados. Há no máximo $N$ pares em $D$, um por carta.

**Por que a ideia ingênua falha.** Enumerar as $2^N$ posições é impossível. Somar os pares de números um a um também não serve: são $(2N)^2 = 1{,}6 \cdot 10^{11}$. O ganho vem de $(\sum p_v)^2$, que resume todos os pares de uma vez.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As cartas são $(1, 3)$, $(3, 2)$ e $(2, 3)$. O número 1 está em uma carta, o 2 em duas e o 3 em três:

    $$
    q = \left(\tfrac12, \tfrac14, \tfrac18\right), \qquad
    p = \left(\tfrac12, \tfrac34, \tfrac78\right), \qquad
    \sum p_v = \tfrac{17}{8}, \qquad
    \sum p_v^2 = \tfrac{101}{64}.
    $$

    Os pares em $D$ são $\{1, 3\}$ e $\{2, 3\}$. Este último aparece em duas cartas, mas conta uma vez. A correção é $2\left(\frac1{16} + \frac1{32}\right) = \frac{3}{16}$. Logo,

    $$
    E[X^2] = \tfrac{17}{8} + \tfrac{289}{64} - \tfrac{101}{64} -
    \tfrac{3}{16} = \tfrac{312}{64} = \tfrac{39}{8},
    $$

    como no enunciado.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

O $\log N$ vem da ordenação que remove os pares repetidos.

## Código

```cpp title="Visible Numbers"
--8<-- "editoriais/abc488/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular $E[X]^2$. No exemplo, $E[X]^2 = \frac{289}{64}$, diferente de $\frac{312}{64}$.

    -   Aplicar a correção uma vez por carta. Cartas iguais, ou com os lados trocados, formam o mesmo par: é preciso normalizar com `min` e `max` e remover os repetidos.

    -   Tratar uma carta $(v, v)$ como duas ocorrências comuns de $v$. Isso daria $q_v = \frac14$ em vez de $0$.

    -   Esquecer de somar `MOD` depois de uma subtração: em C++, o resto de um número negativo é negativo.

**No guia:** [Seção 11.7](../../11-combinatoria-e-probabilidade/probabilidade.md) (linearidade e variáveis indicadoras), [Seção 11.4](../../11-combinatoria-e-probabilidade/inclusao-exclusao.md) e [Seção 10.3](../../10-teoria-dos-numeros/modular.md) (inverso modular).

**Testes:** os 3 exemplos oficiais e 3000 casos aleatórios com $N \le 8$, com muitas cartas repetidas, contra a enumeração das $2^N$ posições. Sem envio ao juiz.

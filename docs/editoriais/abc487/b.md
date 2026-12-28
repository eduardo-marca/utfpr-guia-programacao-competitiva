---
title: "D/vided by 2"
description: "Editorial em português de D/vided by 2, do AtCoder Beginner Contest 487."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# D/vided by 2

<!-- editorial:abc487/b -->

## Enunciado resumido

Alguém come fatias de pão, uma por vez. A primeira dá satisfação $A$ e cada uma das seguintes dá exatamente metade da satisfação da anterior, sem arredondar. Qual é o menor número de fatias para que a satisfação total seja pelo menos $B$? Se for impossível, imprima $-1$.

**Limites:** $1 \le A, B \le 100$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quando a resposta existe, um laço que soma fatia por fatia resolve. O problema é saber quando parar.

??? dica "Dica 2"

    Some $A + \frac{A}{2} + \frac{A}{4} + \cdots$ à mão, com $A = 4$. De que valor o total se aproxima? Ele chega lá?

## Solução

Depois de $k$ fatias, o total é

$$
A + \frac{A}{2} + \cdots + \frac{A}{2^{k-1}}
= 2A - \frac{A}{2^{k-1}}.
$$

A última fatia comida é sempre igual ao que ainda falta para $2A$. Daí saem os dois casos:

-   se $B \ge 2A$, a resposta é $-1$: o total se aproxima de $2A$, mas nunca chega lá;

-   se $B < 2A$, a resposta existe, porque a parte que falta fica tão pequena quanto quisermos. Basta simular.

**A simulação é curta.** Como $A$ e $B$ são inteiros, $B < 2A$ significa $2A - B \ge 1$. Paramos, no máximo, quando $A / 2^{k-1} \le 1$. Para $A \le 100$, isso dá $k \le 8$; testando todas as entradas, o maior valor que aparece é $7$.

**E a precisão?** Dividir por $2$ um `double` é uma operação exata, e as somas aqui têm poucos dígitos binários. Não há erro de arredondamento, nem na comparação com $B$.

!!! exemplo "Exemplo: os dois exemplos do enunciado"

    Com $A = 15$ e $B = 26$, temos $26 < 30$, então existe resposta. Os totais são $15$, $22{,}5$ e $26{,}25$. O terceiro já é pelo menos $26$: a resposta é $3$.

    Com $A = 4$ e $B = 87$, temos $87 \ge 8$: a resposta é $-1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log A}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="D/vided by 2"
--8<-- "editoriais/abc487/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Dividir com `int`. Com $A = 15$, as fatias virariam $15$, $7$, $3$, $1$ e $0$, com total $26$ em vez de quase $30$.

    -   Testar $B > 2A$ no lugar de $B \ge 2A$. Quando $B = 2A$, o total exato nunca chega a $B$, mas o `double` acaba arredondando para $2A$ depois de umas $54$ fatias, e o programa imprime um número em vez de $-1$.

**No guia:** [Seção B.4](../../b-tabelas-de-referencia/formulas.md) (soma da progressão geométrica) e [Seção 15.1](../../15-geometria/precisao.md).

**Testes:** os 2 exemplos oficiais e todas as $10^4$ entradas, contra uma soma feita só com inteiros. Sem envio ao juiz.

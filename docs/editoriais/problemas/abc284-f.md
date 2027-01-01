---
title: "ABCBAC"
description: "Editorial em português de ABCBAC, do AtCoder Beginner Contest 284, problema F."
problema: https://atcoder.jp/contests/abc284/tasks/abc284_f
---

# ABCBAC

<!-- editorial:problema -->

## Enunciado resumido

Para uma string $S$ de tamanho $N$ e um inteiro $i$, com $0 \le i \le N$, monte: as $i$ primeiras letras de $S$, depois $S$ inteira ao contrário e, por fim, as $N - i$ últimas letras de $S$. Dada uma string $T$ de tamanho $2N$, encontre $S$ e $i$ que a produzam, ou imprima −1.

**Limites:** $1 \le N \le 10^6$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se $i$ é conhecido, $S$ já está determinada. Onde ela aparece em $T$?

??? dica "Dica 2"

    Separe $S$ em duas partes: $A$, com as $i$ primeiras letras, e $B$, com o resto. Como fica $T$?

??? dica "Dica 3"

    Testar cada $i$ custa $N$. Como saber rápido se um começo de uma string é igual ao fim de outra?

## Solução

**Fixar $i$.** Divida $S = AB$, com $A$ de tamanho $i$. Escrevendo $A'$ e $B'$ para as versões ao contrário, $S$ invertida é $B'A'$. Então

$$T = A\, B'\, A'\, B$$

Os tamanhos são $i$, $N - i$, $i$ e $N - i$. Ou seja, a metade exata de $T$ cai entre $B'$ e $A'$.

<figure class="figura" markdown="span">
![T dividida em A, B ao contrário, A ao contrário e B, com i = 2. A primeira metade é A seguido de B ao contrário.](../../assets/figuras/editoriais/problemas/abc284-f.svg){ .diagrama }
</figure>

**Duas condições.** Chame as metades de $T_1 = A B'$ e $T_2 = A' B$. Para um dado $i$:

1. o começo de $T_1$, com $i$ letras, precisa ser o contrário do começo de $T_2$;
2. o fim de $T_1$, com $N - i$ letras, precisa ser o contrário do fim de $T_2$.

Invertendo uma das metades, cada condição vira "um começo é igual a um fim":

1. as $i$ primeiras letras de $T_1$ são as $i$ **últimas** de $T_2$ invertida;
2. as $N - i$ primeiras letras de $T_1$ invertida são as $N - i$ **últimas** de $T_2$.

**A função $z$.** Ela diz, para cada posição de uma string, quantas letras a partir dali coincidem com o começo. Calcule $z$ de $T_1 + T_2'$. A primeira condição é: a partir da posição $2N - i$, coincidem pelo menos $i$ letras, isto é, tudo até o fim. A segunda é igual, com $T_1' + T_2$ e a posição $N + i$.

Depois de duas passadas para calcular $z$, cada $i$ é testado em tempo constante. Quando um serve, $S$ são as $i$ primeiras letras de $T$ e as $N - i$ últimas.

!!! exemplo "Exemplo: `abcbac`, com $N = 3$"

    $T_1$ = `abc` e $T_2$ = `bac`. Invertidas: `cba` e `cab`.

    | $i$ | Condição 1 | Condição 2 |
    |---:|---|---|
    | 0 | vale (vazia) | `cba` = `bac`? não |
    | 1 | `a` = `b`? não | |
    | 2 | `ab` = `ab`: sim | `c` = `c`: sim |

    Com $i = 2$, $S$ = `ab` + `c` = `abc`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

**Com hashing.** Hashes de $T$ e de $T$ invertida comparam os dois trechos em tempo constante para cada $i$. É mais curto, mas há uma pequena chance de erro. Use módulo grande e base aleatória.

## Código

```cpp title="ABCBAC"
--8<-- "editoriais/problemas/abc284-f.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar cada $i$ comparando letra por letra. Em `aaaa…ab`, isso custa $N^2$.

    -   Esquecer $i = 0$ e $i = N$, em que uma das condições é vazia.

    -   Imprimir só $S$. O problema também pede $i$.

**No guia:** [Seção 14.4](../../14-strings/z.md) (função Z) e [Seção 14.2](../../14-strings/hashing.md) (hashing de strings).

**Testes:** os 4 casos oficiais, 600 casos aleatórios contra o teste de todos os $i$ (434 com solução) e quatro casos com $N = 10^6$ (0,03 s). Um verificador monta $T$ a partir da resposta. Sem envio ao juiz.

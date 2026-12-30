---
title: "Forward and Backward"
description: "Editorial em português de Forward and Backward, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Forward and Backward

<!-- editorial:final2023/f -->

## Enunciado resumido

Dado $N \le 10^{12}$, liste em ordem todas as bases de $2$ a $N$ em que $N$ é palíndromo, ou diga que não há.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Até que base vale a pena converter $N$ diretamente? Quantos dígitos $N$ tem nas bases maiores que $\sqrt{N}$?

??? dica "Dica 2"

    Escreva um palíndromo de dois dígitos iguais a $a$ na base $b$. O que $a$ é de $N$?

## Solução

**Bases pequenas.** Até $\sqrt{N}$ são no máximo $10^6$ bases: converta $N$ em cada uma. Nas maiores delas, $N$ tem três ou quatro dígitos, e a conversão é barata.

**Bases grandes.** Acima de $\sqrt{N}$, $N$ tem dois dígitos. Um palíndromo tem a forma $a b + a = a (b + 1)$, com $a < b$. Logo $a$ é um divisor de $N$, e $b = \frac{N}{a} - 1$. Percorra os $a$ até $\sqrt{N}$.

**Tempo.** O limite era de $0{,}3$ segundo. Duas economias ajudam: pular as bases que dividem $N$, porque o último dígito seria zero, e inverter só a metade de baixo dos dígitos.

!!! cuidado "Cuidado"

    Percorra os divisores do maior para o menor, para as bases saírem em ordem crescente. E a condição $a < b$ elimina casos como $N = 2$, em que $a = 1$ daria a base $1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt{N}\, \log N}$

**Memória:** $\bigO{\sqrt{N}}$

</div>

## Código

```cpp title="Forward and Backward"
--8<-- "editoriais/final2023/f.cpp"
```

**No guia:** [Seção 10.5](../../10-teoria-dos-numeros/fatoracao.md).

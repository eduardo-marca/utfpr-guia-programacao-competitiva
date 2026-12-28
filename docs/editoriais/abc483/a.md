---
title: "Double-Sided Printing"
description: "Editorial em português de Double-Sided Printing, do AtCoder Beginner Contest 483."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Double-Sided Printing

<!-- editorial:abc483/a -->

## Enunciado resumido

Um documento tem $N$ páginas e será impresso em frente e verso, com uma página em cada lado da folha. Quantas folhas são necessárias, no mínimo?

**Limites:** $1 \le N \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas folhas são necessárias para $4$ páginas? E para $5$?

??? dica "Dica 2"

    Quando $N$ é ímpar, o que acontece com a última folha?

## Solução

Cada folha recebe no máximo duas páginas, então $F$ folhas bastam quando $2F \ge N$. O menor $F$ inteiro que satisfaz isso é $\left\lceil N/2 \right\rceil$. Se $N$ é par, todas as folhas ficam cheias; se é ímpar, a última tem um lado em branco.

**Arredondar para cima com inteiros.** Em C++, `n / 2` descarta a parte fracionária, ou seja, arredonda para baixo. Somar $1$ antes de dividir corrige o caso ímpar e não altera o par: $\left\lceil N/2 \right\rceil = \left\lfloor (N + 1)/2 \right\rfloor$. Para um divisor $d$ qualquer, a mesma ideia dá `(n + d - 1) / d`.

!!! exemplo "Exemplo: dois exemplos do enunciado"

    Com $N = 3$, a conta é $(3 + 1)/2 = 2$: uma folha cheia e outra com um lado em branco. Com $N = 6$, a divisão inteira de $7$ por $2$ dá $3$, e as três folhas ficam cheias.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Double-Sided Printing"
--8<-- "editoriais/abc483/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Responder `n / 2`, que perde a última página quando $N$ é ímpar.

    -   Responder `n / 2 + 1`, que gasta uma folha a mais quando $N$ é par.

**No guia:** [Seção 2.2](../../02-cpp-e-stl/tipos.md), sobre os tipos inteiros.

**Testes:** os 3 exemplos oficiais e os 100 valores possíveis de $N$, contra a impressão página por página. Sem envio ao juiz.

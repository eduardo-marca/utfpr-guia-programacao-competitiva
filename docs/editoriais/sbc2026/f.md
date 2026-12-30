---
title: "Flor"
description: "Editorial em português de Flor, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Flor

<!-- editorial:sbc2026/f -->

## Enunciado resumido

Uma função $f$, de inteiros positivos em inteiros positivos, é estritamente crescente e satisfaz $f(f(n)) = 3n$ e $f(n) > n$. Dado $N \le 10^7$, calcule $f(N)$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quanto vale $f(1)$? Use as três condições e depois monte a tabela até $10$.

??? dica "Dica 2"

    Em que pontos a função passa a crescer de $3$ em $3$? E onde ela volta a crescer de $1$ em $1$? Compare com as potências de $3$.

## Solução

**Os primeiros valores.** Se $f(1) = a$, então $f(a) = 3$. Como $f(a) \ge a + 1$, temos $a \le 2$, e portanto $f(1) = 2$ e $f(2) = 3$. Continuando à mão:

| $n$ | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| $f(n)$ | 2 | 3 | 6 | 7 | 8 | 9 | 12 | 15 | 18 | 19 |

A função anda ora de $1$ em $1$, ora de $3$ em $3$, e a troca acontece em $3$, $6$, $9$…

**Por que é assim.** Aplicando $f$ aos dois lados da regra, $f(3n) = f(f(f(n))) = 3 f(n)$. Logo, para toda potência $p = 3^k$, vale $f(p) = 2p$ e $f(2p) = 3p$. Agora separe os casos:

-   entre $p$ e $2p$, a função vai de $2p$ a $3p$: são $p$ passos para subir $p$, e, sendo crescente, só pode subir de $1$ em $1$. Então $f(n) = n + p$;

-   entre $2p$ e $3p$, escreva $n = m + p$, com $m$ entre $p$ e $2p$. Pelo caso anterior $n = f(m)$, e então $f(n) = f(f(m)) = 3m = 3(n - p)$.

Para $n = 13$, $p = 9$ e a resposta é $13 + 9 = 22$.

**Na prova,** a tabela basta: escreva dez valores no papel, veja o padrão e confira com o terceiro exemplo. O limite de $10^7$ também aceita quem preenche um vetor usando a regra.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Flor"
--8<-- "editoriais/sbc2026/f.cpp"
```

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).

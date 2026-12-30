---
title: "Investigando Zeros e Uns"
description: "Editorial em português de Investigando Zeros e Uns, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Investigando Zeros e Uns

<!-- editorial:sbc2023/i -->

## Enunciado resumido

Dada uma sequência de $n$ bits, quantos subvetores contíguos têm uma quantidade ímpar de uns? **Limite:** $n \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Seja $p_i$ a paridade dos uns no prefixo de tamanho $i$. Quando um subvetor tem uma quantidade ímpar?

??? dica "Dica 2"

    Para cada fim, quantos começos servem? Não esqueça o prefixo vazio.

## Solução

Seja $p_i$ a paridade da quantidade de uns nos $i$ primeiros bits. O subvetor de $i + 1$ a $j$ tem quantidade ímpar quando $p_i \ne p_j$. Percorra a sequência contando quantos prefixos de cada paridade já apareceram; para cada fim $j$, some os que têm a outra paridade.

**Cuidado.** O prefixo vazio conta como par, então o contador começa em $1$. A resposta chega a cerca de $2{,}5 \cdot 10^9$, que não cabe em `int`. É a mesma ideia de *Subarray Divisibility*, do [Capítulo 3](../../03-tecnicas-fundamentais/index.md), com módulo $2$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Investigando Zeros e Uns"
--8<-- "editoriais/sbc2023/i.cpp"
```

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md).

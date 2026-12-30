---
title: "Lexicograficamente Máximo"
description: "Editorial em português de Lexicograficamente Máximo, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Lexicograficamente Máximo

<!-- editorial:sbc2024/l -->

## Enunciado resumido

Dada uma lista de $n$ inteiros, uma operação escolhe $i$, $j$ e $k$ e troca o $k$-ésimo bit de $a_i$ com o $k$-ésimo bit de $a_j$. Com quantas operações quiser, qual é a maior sequência em ordem lexicográfica? **Limites:** $n \le 10^5$; $0 \le a_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As trocas misturam posições de bit diferentes? O que se conserva em cada posição?

??? dica "Dica 2"

    Para a sequência ser a maior possível, quem deve receber os uns de cada posição?

## Solução

As posições de bit não se misturam: o que se conserva é a **quantidade de uns em cada posição**, e dentro dela os uns podem ir para qualquer número. Para maximizar $a_1$, dê a ele um bit $1$ de cada posição que tenha algum; depois, o mesmo para $a_2$, e assim por diante. Ou seja, os `qtd[b]` uns da posição $b$ vão para os primeiros `qtd[b]` números.

No exemplo $12, 15, 1, 20$, a resposta é $31, 13, 4, 0$. Os valores têm até $30$ bits, porque $10^9 < 2^{30}$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{30\, n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Lexicograficamente Máximo"
--8<-- "editoriais/sbc2024/l.cpp"
```

**No guia:** Seções [3.8](../../03-tecnicas-fundamentais/bits.md) e [4.4](../../04-paradigmas/gulosos.md).

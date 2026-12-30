---
title: "How many teams?"
description: "Editorial em português de How many teams?, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# How many teams?

<!-- editorial:sbc2025/h -->

## Enunciado resumido

Cada um de $n$ alunos tem um subconjunto de $k$ habilidades. Para cada uma de $m$ consultas, um conjunto $s$ de habilidades, quantos trios de alunos têm união exatamente igual a $s$? **Limites:** $n \le 10^5$; $k \le 20$; $m \le 5 \cdot 10^4$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Contar os trios com união *exatamente* $s$ é difícil. E com união *contida* em $s$?

??? dica "Dica 2"

    Como calcular, para todos os conjuntos $s$ de uma vez, quantos alunos têm habilidades contidas em $s$?

??? dica "Dica 3"

    Você tem a soma sobre os subconjuntos. Como desfazê-la para voltar ao *exatamente*?

## Solução

**“Exatamente” é difícil, “no máximo” é fácil.** A união do trio está contida em $s$ quando os três alunos têm habilidades contidas em $s$. Se $f(s)$ é o número desses alunos, há $\binom{f(s)}{3}$ trios.

**Ida.** $f(s)$ é a soma, sobre os subconjuntos de $s$, da quantidade de alunos com aquele conjunto. A SOS DP calcula todos em $k \, 2^k$ passos, cerca de $2 \cdot 10^7$.

**Volta.** Os trios com união *exatamente* $s$ são os de união contida em $s$ menos os de união contida estritamente. Isso é desfazer a soma sobre subconjuntos: o mesmo laço, com subtração.

**Cuidado.** $\binom{10^5}{3}$ é cerca de $1{,}7 \cdot 10^{14}$, e o produto antes da divisão, $10^{15}$: ambos cabem em `long long`. A ordem dos bits da string não importa, desde que seja a mesma nos alunos e nas consultas.

<div class="complexidade" markdown>

**Tempo:** $\bigO{k \, 2^k + n + m}$

**Memória:** $\bigO{2^k}$

</div>

## Código

```cpp title="How many teams?"
--8<-- "editoriais/sbc2025/h.cpp"
```

**No guia:** [Seção 6.9](../../06-programacao-dinamica/sos.md).

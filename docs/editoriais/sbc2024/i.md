---
title: "Ingredientes Alergênicos"
description: "Editorial em português de Ingredientes Alergênicos, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Ingredientes Alergênicos

<!-- editorial:sbc2024/i -->

## Enunciado resumido

Há $n$ comidas com números $v_i$; os ingredientes de uma comida são os fatores primos de $v_i$. Uma pessoa com número $x$ é alérgica aos fatores primos de $x$. Para cada uma de $q$ pessoas, quantos conjuntos de comidas (inclusive o vazio) não têm nada a que ela seja alérgica, módulo $10^9 + 7$? **Limites:** $n, q \le 10^5$; $v_i, x \le 10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se $c$ comidas são seguras para a pessoa, quantos conjuntos ela pode comer? Que relação há entre $v_i$ e $x$ nas comidas seguras?

??? dica "Dica 2"

    Contar os múltiplos de $d$ é fácil. Como combinar essas contagens para obter os coprimos com $x$?

??? dica "Dica 3"

    Dá para calcular a resposta de todos os $x$ de uma vez, percorrendo múltiplos como no crivo?

## Solução

**Traduza.** A pessoa pode comer as comidas com $\mdc(v_i, x) = 1$. Se há $c$ delas, a resposta é $2^c$. Falta contar os coprimos com $x$.

**Inclusão-exclusão nos primos de $x$.** Seja $m_d$ o número de comidas divisíveis por $d$. Então

$$
c = \sum_{d \mid x} \mu(d) \, m_d,
$$

em que $\mu$ é a função de Möbius: ela zera os $d$ com primo repetido e dá o sinal dos outros.

**Dois crivos.** Calcule $m_d$ percorrendo os múltiplos de $d$ e some $\mu(d) \, m_d$ em todos os múltiplos $x$ de $d$. As duas passadas custam $V/1 + V/2 + V/3 + \cdots$, que é $\bigO{V \log V}$, e deixam a resposta de todo $x$ pronta. Fatorar cada $x$ e percorrer os seus subconjuntos de primos (no máximo $2^7$) também passa.

**Cuidado.** A comida de número $1$ não tem ingredientes e serve para todos. No exemplo, quem tem $x = 1$ pode comer as $6$ comidas: $64$ conjuntos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{V \log V + n + q} \text{, com } V = 10^6$

**Memória:** $\bigO{V}$

</div>

## Código

```cpp title="Ingredientes Alergênicos"
--8<-- "editoriais/sbc2024/i.cpp"
```

**No guia:** Seções [10.10](../../10-teoria-dos-numeros/multiplicativas.md) e [10.4](../../10-teoria-dos-numeros/crivo.md).

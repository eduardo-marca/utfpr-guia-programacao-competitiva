---
title: "k pra Mais, k pra Menos"
description: "Editorial em português de k pra Mais, k pra Menos, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# k pra Mais, k pra Menos

<!-- editorial:sbc2023/k -->

## Enunciado resumido

Dados os coeficientes de dois polinômios $t$ e $p$ de grau $n$, calcule os de $q(x) = t(x + k) + p(x - k)$, módulo $998\,244\,353$. **Limites:** $n \le 10^5$; $|k| \le 10^5$; coeficientes de $0$ a $10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O módulo do enunciado é conhecido. Que algoritmo costuma usá-lo?

??? dica "Dica 2"

    Expanda $(x + k)^j$ pelo binômio de Newton e escreva o coeficiente de $x^i$ em $t(x + k)$. Que parte depende só de $j$, e que parte depende só de $j - i$?

??? dica "Dica 3"

    Convoluções pedem índices de *soma* constante, e aqui aparece uma diferença. O que acontece se você inverter um dos vetores?

## Solução

**O módulo é uma dica.** $998\,244\,353$ é o primo da NTT. Procure uma convolução.

**Deslocar um polinômio.** Pelo binômio de Newton, o coeficiente de $x^i$ em $a(x + k)$ é

$$
\sum_{j \ge i} a_j \binom{j}{i} k^{j - i}
= \frac{1}{i!} \sum_{j \ge i} (a_j \, j!) \cdot \frac{k^{j-i}}{(j-i)!}.
$$

A soma tem um fator que depende de $j$ e outro de $j - i$. Convoluções pedem índices de soma constante, então inverta o primeiro vetor: $f_{n - j} = a_j \, j!$ e $g_d = k^d / d!$. Em $f \cdot g$, a posição $(n - j) + (j - i) = n - i$ tem exatamente a soma do coeficiente $i$.

**Montagem.** Aplique a função a $t$ com $k$ e a $p$ com $-k$ e some. Reduza $-k$ para o intervalo $[0, P)$ antes de elevar a potências.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="k pra Mais, k pra Menos"
--8<-- "editoriais/sbc2023/k.cpp"
```

**No guia:** Seções [12.7](../../12-matrizes-e-polinomios/ntt.md) e [11.2](../../11-combinatoria-e-probabilidade/binomiais.md).

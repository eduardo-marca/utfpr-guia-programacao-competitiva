---
title: "Balanced Balloons"
description: "Editorial em português de Balanced Balloons, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Balanced Balloons

<!-- editorial:final2025/b -->

## Enunciado resumido

Conte as sequências de $N$ números, cada um de $1$ a $K$, em que a soma dos $i$ primeiros é divisível por $i$, para todo $i$. Responda módulo $998244353$. **Limites:** $N \le 10^9$; $K \le 2000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A soma é grande demais para o estado. Como ela é divisível por $i$, que número menor a representa?

??? dica "Dica 2"

    Com média $a$ depois de $i$ pessoas, que restos o próximo número pode ter na divisão por $i + 1$? Quantos valores são?

??? dica "Dica 3"

    O que acontece com a média quando $i + 1 > K$?

## Solução

**Um estado pequeno.** A soma chega a $N K$, grande demais. Mas, como ela é divisível por $i$, vale guardar a **média** $a$, que está entre $1$ e $K$.

**A transição.** Com média $a$ depois de $i$ pessoas, a próxima traz $x$ e a soma $i a + x$ deve ser divisível por $i + 1$. Como $i \equiv -1 \pmod{i + 1}$, isso equivale a $x \equiv a \pmod{i + 1}$.

**Quantos $x$ existem?** Cerca de $K / (i + 1)$. Somando sobre as médias e sobre $i$, dá $K \cdot K (1 + \frac12 + \frac13 + \cdots) = \bigO{K^2 \log K}$: a mesma soma harmônica do crivo.

**E o $N$ de $10^9$?** Quando $i + 1 > K$, só um $x$ de $1$ a $K$ serve, que é o próprio $a$. A média não muda mais, e cada sequência tem uma única continuação. Basta rodar a DP até $\min(N, K)$ e somar tudo.

**Confira.** Para $N = K = 3$ a resposta é $5$, como no exemplo da prova.

<div class="complexidade" markdown>

**Tempo:** $\bigO{K^2 \log K}$

**Memória:** $\bigO{K}$

</div>

## Código

```cpp title="Balanced Balloons"
--8<-- "editoriais/final2025/b.cpp"
```

**No guia:** Seções [6.1](../../06-programacao-dinamica/fundamentos.md) e [10.4](../../10-teoria-dos-numeros/crivo.md).

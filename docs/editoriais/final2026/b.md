---
title: "Between Two Cameras"
description: "Editorial em português de Between Two Cameras, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Between Two Cameras

<!-- editorial:final2026/b -->

## Enunciado resumido

São $N$ pontos com pesos, e câmeras em $(0, 0)$ e $(D, 0)$. Cada câmera começa apontada para a outra e gira $90$ graus para dentro, o que dá uma ordem dos pontos. Some o produto dos pesos dos pares que aparecem em ordens trocadas nas duas câmeras. **Limites:** $N \le 2 \cdot 10^5$, coordenadas até $10^9$ e pesos até $10^4$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Em que ordem cada câmera vê os pontos? Como comparar dois deles sem usar ponto flutuante?

??? dica "Dica 2"

    Com os pontos na ordem da primeira câmera, o que é um par trocado na segunda? Você já contou isso em outro problema, sem os pesos.

## Solução

**Duas ordens.** A primeira câmera vê os pontos em ordem crescente de $\frac{y}{x}$, e a segunda, de $\frac{y}{D - x}$. Compare em cruz: os produtos chegam a $10^{18}$ e cabem em 64 bits, sem ponto flutuante.

**Inversões com peso.** Percorra os pontos na primeira ordem. Para cada um, some os pesos dos que já passaram e estão *depois* dele na segunda ordem, e multiplique pelo seu peso. É a contagem de inversões, com pesos no lugar de $1$ em uma árvore de Fenwick.

!!! cuidado "Cuidado"

    A resposta chega a $\binom{N}{2} \cdot 10^8 \approx 2 \cdot 10^{18}$: cabe em `long long`, mas não em `int`, e um `double` perde dígitos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Between Two Cameras"
--8<-- "editoriais/final2026/b.cpp"
```

**No guia:** [Seção 5.4](../../05-estruturas-de-dados/fenwick.md).

---
title: "Just Four Pieces"
description: "Editorial em português de Just Four Pieces, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Just Four Pieces

<!-- editorial:final2026/j -->

## Enunciado resumido

Corte uma barra $R \times C$ com uma linha horizontal e uma vertical, de modo que os quatro pedaços tenham áreas diferentes, ou diga que é impossível. **Limites:** $2 \le R, C \le 2 \cdot 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Tente o corte mais simples, o que deixa um pedaço de área $1$. Quando ele funciona?

??? dica "Dica 2"

    Em um quadrado, esse corte empata dois pedaços. Qual é o próximo a tentar? Confira os lados pequenos à mão ou com força bruta.

## Solução

**Lados diferentes.** Com $R \ne C$ e os dois a partir de $3$, corte em $(1, 1)$. As áreas são $1$, $R - 1$, $C - 1$ e $(R - 1)(C - 1)$, e a última é maior que as outras.

**Quadrado.** Com $R = C$, o corte $(1, 1)$ empata dois pedaços. O corte $(1, 2)$ dá $2$, $R - 2$, $2(R - 1)$ e $(R - 1)(R - 2)$, que estão em ordem crescente quando $R \ge 5$.

**Impossíveis.** Um lado $2$ só pode ser cortado ao meio, e os pedaços empatam dois a dois. Sobram os quadrados de lados $3$ e $4$, que se conferem à mão. O teste compara a regra com todos os cortes das barras de até $25 \times 25$.

!!! cuidado "Cuidado"

    Foi o problema com mais envios da prova, $1442$ para $376$ aceitos. Os casos são poucos, e uma força bruta em barras pequenas mostra todos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Just Four Pieces"
--8<-- "editoriais/final2026/j.cpp"
```

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).

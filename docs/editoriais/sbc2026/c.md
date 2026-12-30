---
title: "Câmbio"
description: "Editorial em português de Câmbio, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Câmbio

<!-- editorial:sbc2026/c -->

## Enunciado resumido

Um teclado custa $C$ reais no Brasil e $K$ dólares nlogonianos no exterior, e cada dólar vale $T$ reais. Qual é o menor valor, em reais, que se pode pagar por ele? **Limites:** $1 \le T, C, K \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos reais custa o teclado comprado no exterior?

??? dica "Dica 2"

    Só há duas opções para comparar. Confira a ordem em que os valores aparecem na entrada.

## Solução

É o menor entre $C$ e $K \cdot T$. O único cuidado é a ordem da entrada: $T$, $C$, $K$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Câmbio"
--8<-- "editoriais/sbc2026/c.cpp"
```

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md).

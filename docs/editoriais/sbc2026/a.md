---
title: "Alta Frequência"
description: "Editorial em português de Alta Frequência, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Alta Frequência

<!-- editorial:sbc2026/a -->

## Enunciado resumido

Um livro de ofertas tem $N$ níveis; no nível $i$ há $c_i$ ações em pedidos de compra e $v_i$ em pedidos de venda. Para cada uma de $Q$ profundidades $n$, sejam $C$ e $V$ as somas dos $n$ primeiros $c_i$ e $v_i$. Informe o sinal de $(C - V) / (C + V)$: `COMPRA` se positivo, `VENDA` se negativo, `NEUTRO` se zero. **Limites:** $N, Q \le 10^5$; $0 \le c_i, v_i \le 10^4$; $c_1 + v_1 > 0$.

## Solução

O denominador é sempre positivo, então o sinal é o de $C - V$ e a divisão é uma distração. Somar de novo a cada consulta custaria até $10^{10}$ operações; a soma de prefixos de $c_i - v_i$ responde cada uma em $\bigO{1}$. Os valores não passam de $10^9$ e cabem em `int`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Alta Frequência"
--8<-- "editoriais/sbc2026/a.cpp"
```

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md).

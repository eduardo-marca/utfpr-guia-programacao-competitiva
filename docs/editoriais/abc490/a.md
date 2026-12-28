---
title: "Checkout for Merchandise"
description: "Editorial em português de Checkout for Merchandise, do AtCoder Beginner Contest 490."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Checkout for Merchandise

<!-- editorial:abc490/a -->

## Enunciado resumido

Uma camiseta custa $A$ ienes e um broche custa $B$ ienes. Calcule o preço total de $X$ camisetas e $Y$ broches.

**Limites:** $1 \le A, B \le 10000$; $0 \le X, Y \le 100$; todos inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quanto custam só as camisetas? E só os broches?

??? dica "Dica 2"

    Confira em que ordem os quatro números aparecem na entrada.

## Solução

As camisetas custam $A \cdot X$ e os broches, $B \cdot Y$. A resposta é

$$
A \cdot X + B \cdot Y.
$$

Quando $X$ ou $Y$ é zero, a parcela correspondente some sozinha, e nenhum caso especial é necessário.

O total máximo é $10000 \cdot 100 + 10000 \cdot 100 = 2 \cdot 10^6$, que cabe com folga em um `int`.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $A = 1500$, $B = 300$, $X = 2$ e $Y = 3$, o total é $1500 \cdot 2 + 300 \cdot 3 = 3000 + 900 = 3900$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Checkout for Merchandise"
--8<-- "editoriais/abc490/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Ler os valores na ordem $A, X, B, Y$. A entrada traz primeiro os dois preços e depois as duas quantidades.

    -   Imprimir texto junto do número, como a palavra `yen`. O juiz espera só o número.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md), sobre a leitura do enunciado.

**Testes:** os 3 exemplos oficiais, $7056$ entradas com $X, Y \le 20$ contra a soma item por item e o caso com todos os valores máximos. Sem envio ao juiz.

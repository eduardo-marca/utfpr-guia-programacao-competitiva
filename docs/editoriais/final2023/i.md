---
title: "Inversions"
description: "Editorial em português de Inversions, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Inversions

<!-- editorial:final2023/i -->

## Enunciado resumido

Conte as inversões da cadeia $S$ repetida $N$ vezes, módulo $10^9 + 7$: os pares de posições em que a letra da esquerda é maior que a da direita. **Limites:** $\abs{S} \le 10^5$ e $N \le 10^{12}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Separe os pares de posições em dois tipos: os que estão na mesma cópia e os que estão em cópias diferentes.

??? dica "Dica 2"

    Para duas cópias diferentes, a ordem das letras dentro de cada uma importa? Quantos pares de cópias existem?

## Solução

Separe os pares pela cópia a que cada letra pertence:

-   **na mesma cópia**, são as inversões de $S$, vezes $N$. Com $26$ letras, basta manter quantas de cada uma já passaram;

-   **em cópias diferentes**, a ordem dentro da cópia não importa. São $\sum_{x > y} c_x c_y$ pares, com $c$ a contagem de cada letra, para cada um dos $\binom{N}{2}$ pares de cópias.

Com $S = \texttt{cab}$ e $N = 7$: $2$ inversões dentro e $3$ entre cópias dão $2 \cdot 7 + 3 \cdot 21 = 77$.

!!! cuidado "Cuidado"

    $\frac{N(N - 1)}{2}$ chega a $5 \cdot 10^{23}$. Divida por $2$ o fator que é par *antes* de tirar o módulo; depois, a paridade se perde.

<div class="complexidade" markdown>

**Tempo:** $\bigO{26\,|S|}$

**Memória:** $\bigO{|S|}$

</div>

## Código

```cpp title="Inversions"
--8<-- "editoriais/final2023/i.cpp"
```

**No guia:** [Seção 10.3](../../10-teoria-dos-numeros/modular.md).

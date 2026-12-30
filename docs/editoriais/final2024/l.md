---
title: "Latin Squares"
description: "Editorial em português de Latin Squares, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Latin Squares

<!-- editorial:final2024/l -->

## Enunciado resumido

Um quadrado latino de lado $N$ passa por $T$ trocas de duas linhas ou de duas colunas. Encontre um quadrado que termine igual ao que era no começo, ou imprima `*`. **Limites:** $2 \le N \le 500$; $T \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A ordem das trocas não importa, só o resultado: uma permutação das linhas e outra das colunas. Que igualdade as células precisam satisfazer?

??? dica "Dica 2"

    Siga uma célula em um ciclo de linhas de tamanho $a$ e um de colunas de tamanho $b$. O que acontece se $a \ne b$?

??? dica "Dica 3"

    Se todos os ciclos têm tamanho $d$, que função das posições $i$ e $j$ dentro dos ciclos não muda quando as duas andam um passo?

## Solução

**Só o resultado importa.** As trocas compõem uma permutação $p$ das linhas e uma $q$ das colunas. Queremos $A[p(i)][q(j)] = A[i][j]$ para toda célula.

**Uma condição necessária.** Tome uma linha num ciclo de tamanho $a$ e uma coluna num ciclo de tamanho $b$. Partindo da célula em que se cruzam e aplicando $p$ e $q$ juntas, passamos por $\operatorname{mmc}(a, b)$ células, todas com o mesmo valor. Se $a < b$, depois de $a$ passos voltamos à mesma linha em outra coluna: o valor se repete na linha, o que é proibido. O mesmo vale para as colunas. Portanto **todos os ciclos, de linhas e de colunas, têm o mesmo tamanho $d$**, e $d$ divide $N$.

**Ela basta.** Numere os $N / d$ ciclos de linhas e os de colunas, e as posições dentro de cada ciclo. Para a linha de ciclo $x$ e posição $i$, e a coluna de ciclo $y$ e posição $j$, use

$$
\bigl((x + y) \bmod \tfrac{N}{d}\bigr) \cdot d
+ \bigl((i - j) \bmod d\bigr) + 1.
$$

Aplicar as duas permutações soma $1$ a $i$ e a $j$, e a diferença não muda. E cada linha tem todos os valores: $y$ escolhe o grupo de $d$ números e $j$ escolhe o número dentro dele.

**Exemplo.** Se as trocas se cancelam, $d = 1$, e a fórmula dá o quadrado cíclico comum. Com uma troca de linhas e nenhuma de colunas, há ciclos de tamanho $1$ e $2$, e a resposta é `*`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2 + T}$

**Memória:** $\bigO{N^2}$

</div>

## Código

```cpp title="Latin Squares"
--8<-- "editoriais/final2024/l.cpp"
```

**No guia:** [Seção 11.6](../../11-combinatoria-e-probabilidade/burnside.md).

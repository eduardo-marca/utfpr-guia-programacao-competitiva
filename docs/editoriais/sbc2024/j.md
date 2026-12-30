---
title: "Jornada Colorida"
description: "Editorial em português de Jornada Colorida, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Jornada Colorida

<!-- editorial:sbc2024/j -->

## Enunciado resumido

Um mapa tem $n$ cidades e $m$ estradas de mão dupla, cada uma com uma cor (pode haver várias entre o mesmo par). Encontre um passeio que use cada estrada exatamente uma vez, volte ao início e nunca use duas estradas seguidas da mesma cor, contando também a última com a primeira. Imprima a cidade inicial e a ordem das estradas, ou $-1$. **Limites:** $n, m \le 1000$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Sem as cores, que problema é este? O que a restrição das cores diz sobre os pares de estradas (entrada e saída) em cada cidade?

??? dica "Dica 2"

    Quando dá para formar em uma cidade só pares de cores diferentes? Ordene as estradas dela pela cor.

??? dica "Dica 3"

    Os pares podem formar vários circuitos separados. Se dois passam pela mesma cidade, como trocar os pares para juntá-los sem repetir cor?

## Solução

**Pense em cada cidade.** Um circuito euleriano forma, em cada cidade, pares de estradas: por uma entra, pela outra sai. A restrição diz que os dois de cada par têm cores diferentes. Isso só é possível se o grau é par e nenhuma cor aparece em mais da metade das estradas da cidade.

**Formar os pares.** Ordene as $g$ estradas da cidade pela cor e junte a $i$-ésima com a $(i + g/2)$-ésima. Se as duas tivessem a mesma cor, todas entre elas também teriam, mais da metade do total.

**Juntar os circuitos.** Com os pares escolhidos, as estradas formam um ou mais circuitos fechados. Se dois deles passam pela mesma cidade, com pares $(x, y)$ e $(z, w)$, trocar para $(x, z), (y, w)$ ou para $(x, w), (y, z)$ os une num só. **Uma das trocas sempre respeita as cores.** A primeira falha se $x$ e $z$, ou $y$ e $w$, têm a mesma cor; a segunda, se $x$ e $w$, ou $y$ e $z$. Se as duas falhassem, duas estradas de um mesmo par teriam cores iguais: por exemplo, $x$ com a cor de $z$ e também com a de $w$ daria $z$ e $w$ iguais.

**Montagem.** Um DSU sobre as estradas diz quais já estão no mesmo circuito. Em cada cidade, tente unir cada par ao primeiro. No fim, siga os pares a partir da estrada $1$. Se o passeio não usa todas, as estradas não são conexas, e a resposta é $-1$. Cidades sem estradas não atrapalham.

<div class="complexidade" markdown>

**Tempo:** $\bigO{m \log m}$

**Memória:** $\bigO{n + m}$

</div>

## Código

```cpp title="Jornada Colorida"
--8<-- "editoriais/sbc2024/j.cpp"
```

**No guia:** Seções [7.10](../../07-grafos/euler.md) e [5.2](../../05-estruturas-de-dados/dsu.md).

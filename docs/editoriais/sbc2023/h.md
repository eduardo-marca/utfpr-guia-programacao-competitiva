---
title: "Honroso Trabalhador"
description: "Editorial em português de Honroso Trabalhador, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Honroso Trabalhador

<!-- editorial:sbc2023/h -->

## Enunciado resumido

Há $n$ trabalhos. O trabalho $i$ começa no dia $l_i$, termina no dia $r_i$ e exige pagar $c_i$ uma vez. Todos pagam $s$ por dia trabalhado. Só dá para ter um trabalho por vez, mas é possível se demitir no fim de qualquer dia e começar outro no dia seguinte. Qual é o maior lucro? **Limites:** $n \le 10^6$; os demais valores até $10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escolhido um conjunto de trabalhos, o ganho depende de quantos dias?

??? dica "Dica 2"

    Vale a pena escolher um trabalho contido em outro? Em que ordem ficam os inícios e os fins dos escolhidos?

??? dica "Dica 3"

    Na DP em que $i$ é o último trabalho, o anterior pode ter acabado antes de $l_i$ ou ainda estar em andamento. Escreva as duas fórmulas: o que guardar de cada tipo para não testar todos os anteriores?

## Solução

**Troque a pergunta.** Escolhido um conjunto de trabalhos, o lucro é $s$ vezes o número de dias *cobertos* menos os custos: quando dois se sobrepõem, saímos do primeiro na véspera do início do segundo. Num conjunto ótimo nenhum trabalho está contido em outro (o de dentro só custa), então, ordenados pelo início, eles também estão ordenados pelo fim.

**DP.** Seja $dp_i$ o maior lucro em que $i$ é o último trabalho, levado até $r_i$. O anterior, $j$, é de um de dois tipos:

-   terminou antes: $r_j < l_i$, e $dp_i = dp_j + s (r_i - l_i + 1) - c_i$;

-   ainda não terminou: $l_i \le r_j$, e só os dias depois de $r_j$ são novos: $dp_i = (dp_j - s \cdot r_j) + s \cdot r_i - c_i$.

**Sem testar todos os $j$.** Processando por início crescente, um trabalho passa do segundo tipo para o primeiro e nunca volta. Um heap por $r_j$ diz quem terminou, e atualiza o melhor $dp_j$ do primeiro tipo (`livre`). Outro heap guarda o maior $dp_j - s \cdot r_j$ do segundo; os que já terminaram são descartados quando chegam ao topo.

**E se $r_j > r_i$?** A fórmula do segundo tipo daria dias negativos: um valor menor que o verdadeiro, que não atrapalha o máximo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Honroso Trabalhador"
--8<-- "editoriais/sbc2023/h.cpp"
```

**No guia:** Seções [2.4](../../02-cpp-e-stl/adaptadores.md) e [6.1](../../06-programacao-dinamica/fundamentos.md).

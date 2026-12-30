---
title: "Elevated Profits"
description: "Editorial em português de Elevated Profits, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Elevated Profits

<!-- editorial:final2023/e -->

## Enunciado resumido

Em uma árvore de $N$ cidades, uma viagem começa em $R$ e pode repetir cidades. A $i$-ésima cidade *nova*, de número $p_i$, rende $i \cdot p_i$. Maximize a soma. **Limite:** $N \le 3 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Repetir cidades não custa nada. Que ordens de primeira visita são possíveis, com a árvore enraizada em $R$?

??? dica "Dica 2"

    Pense na cidade de menor número, fora a raiz. Assim que o pai dela é visitado, há motivo para esperar?

??? dica "Dica 3"

    Cole essa cidade no pai e trate os dois como um bloco. Com blocos de tamanhos diferentes, o que decide qual deve vir antes?

## Solução

**Reformule.** Como repetir é grátis, vale qualquer ordem em que cada cidade vem depois do pai, com a árvore enraizada em $R$. Queremos os números grandes no fim e os pequenos no começo.

**Quem vem logo depois do pai.** Pegue a menor cidade $v$, fora a raiz. Assim que o pai dela é visitado, não há motivo para esperar: trocar $v$ com o que veio entre os dois nunca piora. Então $v$ e o pai viram um bloco.

**Blocos.** Um bloco é uma sequência que será visitada sem interrupção. Comparando a ordem de dois blocos vizinhos, com somas $s_1, s_2$ e tamanhos $t_1, t_2$, o primeiro deve vir antes se $\frac{s_1}{t_1} < \frac{s_2}{t_2}$. O papel de menor cidade passa a ser do bloco de menor **média**.

**Algoritmo.** Tire da fila de prioridade o bloco de menor média, cole-o no fim do bloco do pai e repita, até sobrar um só. Ao colar, todas as cidades do bloco andam $t_{\mathrm{pai}}$ posições, e o lucro cresce $t_{\mathrm{pai}} \cdot s$. Uma DSU diz em que bloco está o pai.

**Uma tentativa que falha.** Visitar sempre a menor cidade disponível esquece o que há atrás das outras: uma cidade grande pode esconder várias pequenas, e aí vale a pena abri-la cedo. Com raiz $2$, filhos $3$ e $4$, e a cidade $1$ abaixo da $4$, a ordem $2, 3, 4, 1$ rende $24$, e $2, 4, 1, 3$ rende $25$.

!!! cuidado "Cuidado"

    Compare as médias em cruz, com inteiros. E deixe os itens velhos na fila: ignore os que não batem com o tamanho atual do bloco.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Elevated Profits"
--8<-- "editoriais/final2023/e.cpp"
```

**No guia:** Seções [4.4](../../04-paradigmas/gulosos.md) e [5.2](../../05-estruturas-de-dados/dsu.md).

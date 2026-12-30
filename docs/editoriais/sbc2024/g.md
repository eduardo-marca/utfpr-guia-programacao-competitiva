---
title: "Geografia dos Rios"
description: "Editorial em português de Geografia dos Rios, da Primeira fase de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Geografia dos Rios

<!-- editorial:sbc2024/g -->

## Enunciado resumido

Há $n$ nascentes, a $i$-ésima com volume $l_i$ e nome $i$. Os rios se unem dois a dois, numa árvore binária dada, até sobrar um; a $i$-ésima união forma o rio de número $n + i$. O volume dele é a soma, e o nome é o do rio de maior volume (no empate, o do rio de menor número). Depois de cada uma de $q$ chuvas, que somam $q_i$ ao volume de uma nascente para sempre, imprima o nome do rio final. Imprima também o nome antes das chuvas. **Limites:** $n, q \le 10^5$; volumes e chuvas até $10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma chuva muda os volumes em um caminho até a raiz. Que decomposição divide esse caminho em poucas partes?

??? dica "Dica 2"

    Subindo uma cadeia pesada, o nome só muda quando o rio lateral é pelo menos tão grande quanto o que veio de baixo. O que acontece com o volume nesse momento? Quantas vezes isso pode ocorrer?

??? dica "Dica 3"

    Guarde em cada união a diferença entre os dois rios. Que consulta acha a próxima troca de nome, e o que a chuva faz com essas diferenças?

## Solução

**Por que é difícil.** Uma chuva muda os volumes no caminho da nascente até o mar, que pode ter $10^5$ uniões, e cada uma pode trocar o nome. Caminho numa árvore com atualizações sugere a decomposição heavy-light.

**Uma cadeia pesada.** Suba uma cadeia de baixo para cima. Em cada união entra um rio lateral (o filho leve). O nome só pode mudar quando o volume do lateral é **pelo menos** o que veio de baixo. Mas aí o volume total no mínimo dobra. Como o volume cabe em cerca de $50$ bits, isso ocorre $\bigO{\log V}$ vezes em todo o caminho até a raiz, mesmo somando as cadeias.

**Achar essas uniões.** Guarde, em cada união, a diferença `dif` entre o filho pesado e o leve. Uma *segment tree* de mínimo com soma em intervalo encontra, a partir de baixo, a próxima com diferença $\le 0$. Se é negativa, o nome passa a ser o do lateral; se é zero, vence o rio de menor *número*.

**A chuva.** Em cada cadeia do caminho, some a chuva nas diferenças das uniões acima do ponto de entrada e recalcule o nome no topo da cadeia. O topo é filho leve da união seguinte: subtraia a chuva da diferença dela e continue dali.

**O empate** é fácil de errar: o que se compara é o número do rio, que nas uniões é $n + i$, e não o nome que ele carrega. Um rio de número menor pode ter um nome maior. Os exemplos da prova não mostram a diferença.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + q \log V) \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Geografia dos Rios"
--8<-- "editoriais/sbc2024/g.cpp"
```

**No guia:** Seções [8.9](../../08-arvores/hld.md) e [5.6](../../05-estruturas-de-dados/segtree-lazy.md).

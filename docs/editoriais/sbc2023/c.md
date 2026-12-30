---
title: "Caminhada na Montanha"
description: "Editorial em português de Caminhada na Montanha, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Caminhada na Montanha

<!-- editorial:sbc2023/c -->

## Enunciado resumido

Uma árvore tem $n$ vértices com valores $v_i$. Para cada vértice $i \ge 2$, considere o caminho do vértice $1$ até ele e imprima o tamanho da maior subsequência estritamente crescente de valores nesse caminho. A entrada dá, para cada $i \ge 2$, um vizinho $p_i$ (que pode ter número maior que $i$). **Limites:** $n \le 10^5$; $v_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva primeiro para um caminho só, sem a árvore. Quantas posições do vetor da LIS mudam a cada elemento novo?

??? dica "Dica 2"

    Dois irmãos têm o mesmo caminho até o pai. O que fazer ao sair de um vértice para que o vetor volte a servir ao próximo?

## Solução

**Num caminho só.** É a LIS em $\bigO{n \log n}$: `fim[k]` guarda o menor valor que termina uma subsequência crescente de tamanho $k + 1$, e cada elemento novo altera **uma única posição** desse vetor, achada com `lower_bound`.

**Na árvore.** Refazer a LIS para cada vértice custa $\bigO{n^2 \log n}$ numa árvore em forma de caminho. Mas, na DFS, os caminhos de dois irmãos têm o mesmo começo: ao entrar num vértice, faça a troca e anote a posição e o valor antigo; ao sair, desfaça. Assim, em cada vértice o vetor é exatamente o do caminho da raiz até ele, e a resposta é o seu tamanho.

**Detalhes.** Copiar o vetor em vez de desfazer volta a ser quadrático. A árvore pode ter profundidade $10^5$, então o código usa uma pilha explícita. No código, `antigo == 0` indica que o vetor cresceu (os valores são pelo menos $1$).

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Caminhada na Montanha"
--8<-- "editoriais/sbc2023/c.cpp"
```

**No guia:** Seções [6.2](../../06-programacao-dinamica/classicos.md) e [7.3](../../07-grafos/dfs.md).

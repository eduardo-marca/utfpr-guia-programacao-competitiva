---
title: "Hazel's Harvest"
description: "Editorial em português de Hazel's Harvest, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Hazel's Harvest

<!-- editorial:final2026/h -->

## Enunciado resumido

A árvore $i$ é plantada no ano $Y_i$ com $H_i$ metros e cresce um metro por ano. Cada um dos $Q$ pedidos quer $K$ árvores já plantadas com pelo menos $V$ metros. Diga o primeiro ano em que ele pode ser atendido. **Limites:** $N, Q \le 2 \cdot 10^5$, $Y, H \le 10^9$ e $V \le 10^{18}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    A partir de que ano a árvore $i$ serve para um pedido com altura $V$? Escreva isso como um máximo de dois termos.

??? dica "Dica 2"

    Em um ano fixo, contar as árvores que servem é uma contagem com duas condições. Que estrutura responde isso para cada prefixo das árvores, em ordem de plantio?

??? dica "Dica 3"

    Em vez de buscar o ano, busque a posição da árvore cuja chegada completa o pedido. Que outro candidato existe, sem nenhuma chegada nova?

## Solução

**Reformule.** Seja $D_i = Y_i - H_i$. A árvore $i$ serve a partir do ano $\max(Y_i, V + D_i)$, e a resposta é o $K$-ésimo menor desses valores. No ano $t$, servem as árvores com $Y_i \le t$ e $D_i \le t - V$: uma contagem em duas dimensões.

**Estrutura.** Ordene por $Y$ e monte uma *segment tree* persistente: a versão $j$ conta, por valor de $D$, as $j$ primeiras árvores.

**Consulta.** Busque o menor $j$ tal que, no ano $Y_j$, já haja $K$ árvores boas entre as $j$ primeiras. A resposta é o menor entre dois candidatos:

-   $Y_j$, o ano em que a árvore $j$ chega e completa o pedido;

-   $V$ mais o $K$-ésimo menor $D$ da versão $j - 1$, se as que já estavam plantadas crescem o bastante antes disso.

Se nenhum $j$ serve, só o segundo candidato existe, com todas as árvores.

!!! cuidado "Cuidado"

    $D$ pode ser negativo, e $V$ vai até $10^{18}$. Uma busca binária direta no ano faria cerca de $60$ passos por pedido; nas posições, são $18$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q \log N) \log N}$

**Memória:** $\bigO{N \log N}$

</div>

## Código

```cpp title="Hazel's Harvest"
--8<-- "editoriais/final2026/h.cpp"
```

**No guia:** [Seção 5.8](../../05-estruturas-de-dados/segtree-avancada.md).

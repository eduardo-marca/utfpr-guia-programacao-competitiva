---
title: "Keen on Order"
description: "Editorial em português de Keen on Order, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Keen on Order

<!-- editorial:final2023/k -->

## Enunciado resumido

Dada uma sequência $V$ de $N$ valores entre $1$ e $K$, ache uma permutação de $1$ a $K$ que não é subsequência de $V$, ou diga que todas são. **Limites:** $N, K \le 300$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Como testar se uma permutação é subsequência de $V$? Que elemento você escolheria a cada passo para dificultar?

??? dica "Dica 2"

    Quantas posições esse guloso gasta, no mínimo? O que isso diz quando $K$ é grande?

??? dica "Dica 3"

    O guloso pode falhar com $K$ pequeno. Para um conjunto de elementos já usados, que informação basta guardar?

## Solução

**Guloso.** Para testar uma permutação, casamos cada elemento com a sua próxima ocorrência. Para que ela não caiba, escolha sempre o elemento ainda não usado cuja próxima ocorrência está *mais longe*.

**Quando ele sempre basta.** Se faltam $r$ elementos, a próxima ocorrência mais distante está a pelo menos $r$ posições. O guloso gasta pelo menos $K + (K - 1) + \cdots + 1 = \frac{K(K + 1)}{2}$ posições. Com $K \ge 25$ são $325$, mais que $300$: sempre há resposta.

**Quando ele falha.** Com $V = 1\,2\,3\,1\,2\,1$, o guloso escolhe $3, 2, 1$, que cabe. Mas $2\,1\,3$ não cabe.

**DP exata.** Para um conjunto $m$ de elementos já usados, só importa a posição mais distante a que alguma ordem deles obriga. Chegar mais longe nunca atrapalha, porque as próximas ocorrências também ficam mais longe. A DP testa qual elemento de $m$ foi o último.

**Juntando.** Rode o guloso e, só se ele não achar resposta, a DP. Ela teria no máximo $K = 24$, com $2^{24}$ estados. Na prática o guloso resolve bem antes disso: na sequência $1, 2, \ldots, K$ repetida até $300$ posições, a DP só foi necessária até $K = 17$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N K + 2^K K}$

**Memória:** $\bigO{N K + 2^K}$

</div>

## Código

```cpp title="Keen on Order"
--8<-- "editoriais/final2023/k.cpp"
```

**No guia:** [Seção 6.5](../../06-programacao-dinamica/bitmask.md).

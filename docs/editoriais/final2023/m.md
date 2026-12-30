---
title: "Meeting Point"
description: "Editorial em português de Meeting Point, da Final Brasileira de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Meeting Point

<!-- editorial:final2023/m -->

## Enunciado resumido

Em um grafo com pesos, ache todos os vértices $T$ tais que todo caminho mínimo de $P$ a $T$ passa por $G$, e $G$ fica exatamente na metade dele. **Limites:** $N, M \le 10^5$ e pesos até $10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se $G$ está na metade do caminho, que relação há entre as distâncias de $P$ a $T$ e de $P$ a $G$?

??? dica "Dica 2"

    Essa relação não basta: pode haver outro caminho mínimo. Como marcar os vértices que se alcançam por um caminho mínimo *sem* passar por $G$?

## Solução

**Distância.** Com $d$ a distância a partir de $P$, é preciso que $d(T) = 2\,d(G)$. Se um caminho mínimo até $T$ passa por $G$, a metade cai nele sozinha.

**Todos passam por $G$.** Marque quem é alcançado por *algum* caminho mínimo que evita $G$. Em ordem de distância, a marca vai de $u$ para $v$ quando $d(u) + w = d(v)$ e $v \ne G$. Servem os vértices com a distância certa e sem marca. Um Dijkstra só resolve tudo.

**Outro caminho.** Também dá para contar os caminhos mínimos que passam por $G$ e compará-los com o total. Mas essas quantidades são enormes, e seria preciso contar com módulo e aceitar a chance de erro. A marca é exata.

!!! cuidado "Cuidado"

    Só testar $d(T) = 2\,d(G)$ falha quando há empate: em um ciclo de quatro arestas iguais, o vértice oposto a $P$ tem dois caminhos mínimos, e só um passa por $G$. É o quarto exemplo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + M) \log N}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Meeting Point"
--8<-- "editoriais/final2023/m.cpp"
```

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md).

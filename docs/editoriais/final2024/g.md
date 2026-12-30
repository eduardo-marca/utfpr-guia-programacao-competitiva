---
title: "Grand Glory Race"
description: "Editorial em português de Grand Glory Race, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Grand Glory Race

<!-- editorial:final2024/g -->

## Enunciado resumido

Numa árvore com pesos, um corredor sai de cada folha ao mesmo tempo, todos com a mesma velocidade, rumo a um vértice $T$. Cada vértice fica com o primeiro a chegar nele (no empate, o que saiu da folha de menor número). Para cada uma de $Q$ consultas $(S, T)$, com $S$ folha, quantos vértices ficam com o corredor de $S$? **Limites:** $N, Q \le 10^5$; pesos até $10^4$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se outro corredor chega antes de $S$ a um vértice do caminho, o que acontece no resto do caminho? Que forma tem o conjunto dos vértices conquistados?

??? dica "Dica 2"

    Quem ganha o vértice $v$ depende de onde está $T$, mas só da aresta por onde se sai de $v$. Quantas respostas diferentes existem ao todo?

??? dica "Dica 3"

    Para cada aresta e cada sentido, você precisa da folha mais próxima de um dos lados. Que técnica calcula isso para a árvore inteira?

## Solução

**As conquistas formam um prefixo.** O corredor de $S$ só passa pelo caminho de $S$ a $T$. Se alguém chega antes dele num vértice $v$, segue o mesmo caminho a partir dali e continua na frente. Então $S$ ganha os primeiros vértices do caminho e perde todos os outros: dá para fazer **busca binária** no ponto em que ele deixa de ganhar.

**Quem ganha $v$?** Passam por $v$ as folhas que estão do lado oposto a $T$. Se $w$ é o próximo vértice do caminho, são as folhas da parte da árvore que contém $v$ quando se corta a aresta $v$–$w$. A resposta depende só da *aresta orientada* $v \to w$, e são $2(N - 1)$ delas.

**Rerooting.** Enraíze a árvore. `baixo[v]` guarda o melhor par (distância, folha) da subárvore de $v$, e `cima[v]`, o melhor de fora dela, medido no pai de $v$. Para calcular `cima` de um filho é preciso excluir a contribuição dele, e guardar os dois melhores valores de cada vértice resolve. O par já desempata pelo menor número.

**A consulta.** Com o LCA, o $k$-ésimo vértice do caminho sai por saltos em potências de $2$. Na subida, o vencedor está em `baixo`; na descida, em `cima` do vértice seguinte; em $T$, compare os dois lados.

!!! cuidado "Cuidado"

    Se $T$ é folha, o corredor que sai dela já está lá no instante zero. E a raiz escolhida pode ser uma folha: ela também manda um corredor.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q \log N) \log N}$

**Memória:** $\bigO{N \log N}$

</div>

## Código

```cpp title="Grand Glory Race"
--8<-- "editoriais/final2024/g.cpp"
```

**No guia:** Seções [8.7](../../08-arvores/rerooting.md) e [8.3](../../08-arvores/lca.md).

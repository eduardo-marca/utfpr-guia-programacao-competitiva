---
title: "Grande Tratado da Bytelândia"
description: "Editorial em português de Grande Tratado da Bytelândia, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Grande Tratado da Bytelândia

<!-- editorial:sbc2023/g -->

## Enunciado resumido

São dadas $n$ capitais, pontos distintos do plano. Cada ponto do plano pertence à capital mais próxima. Quais reinos têm área infinita? Imprima os números em ordem crescente. **Limites:** $2 \le n \le 10^5$; coordenadas inteiras de $0$ a $10^4$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O problema não pede as regiões, só quais são infinitas. O que significa se afastar para sempre em uma direção e continuar mais perto de $p$?

??? dica "Dica 2"

    Que pontos são os mais distantes em alguma direção?

??? dica "Dica 3"

    E uma capital que está no meio de uma aresta, entre outras duas alinhadas? A sua rotina a descarta?

## Solução

**Não é preciso calcular as regiões.** O enunciado descreve um diagrama de Voronoi, mas só pergunta quais regiões são ilimitadas. A região de $p$ é ilimitada quando existe uma direção em que dá para se afastar para sempre continuando mais perto de $p$ que dos outros. Isso acontece exatamente quando nenhum outro ponto está mais longe que $p$ nessa direção, isto é, quando $p$ está na **borda do fecho convexo**.

**Pontos no meio de uma aresta contam.** Se três capitais estão alinhadas na borda, a do meio tem uma faixa infinita entre as outras duas. O fecho do guia descarta esses pontos; aqui, só tiramos um ponto da pilha quando ele vira *estritamente* para o lado errado. No primeiro exemplo, com $4$ capitais, todas entram na resposta.

**Detalhes.** Com todos os pontos alinhados, as partes de baixo e de cima são iguais; o `set` elimina as repetições e já ordena a saída.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Grande Tratado da Bytelândia"
--8<-- "editoriais/sbc2023/g.cpp"
```

**No guia:** [Seção 15.7](../../15-geometria/fecho-convexo.md).

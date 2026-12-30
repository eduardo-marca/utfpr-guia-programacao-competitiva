---
title: "Lookout Towers"
description: "Editorial em português de Lookout Towers, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Lookout Towers

<!-- editorial:final2026/l -->

## Enunciado resumido

Em uma árvore de $N$ vértices, alguns têm uma torre. Ache a menor distância entre duas torres e quantos pares estão a essa distância. **Limite:** $N \le 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Duas torres se encontram no LCA delas. O que cada vértice precisa saber sobre as torres da sua subárvore?

??? dica "Dica 2"

    Junte os filhos um por vez. Se os dois lados têm empates na torre mais próxima, quantos pares aparecem?

## Solução

**O que guardar.** Para cada vértice, a distância da torre mais próxima dentro da subárvore e quantas torres empatam nela.

**Juntar.** Os filhos entram um por vez. Se o que já foi visto em $v$ tem a torre mais próxima a distância $a$, com $x$ empates, e o filho tem a sua a distância $b$ de $v$, com $y$ empates, aparecem $x y$ pares a distância $a + b$. Cada par é contado uma única vez, no LCA das duas torres.

**Por que as mais próximas bastam.** Suponha que um par ótimo se encontra em $v$ e que uma das torres não é a mais próxima no seu lado. Trocar por essa mais próxima daria um par menor, o que contradiz o ótimo.

!!! cuidado "Cuidado"

    Uma estrela com todas as folhas marcadas tem cerca de $2 \cdot 10^{10}$ pares: a contagem precisa de 64 bits. E a árvore pode ser um caminho, com $2 \cdot 10^5$ níveis de recursão. O código usa a ordem da BFS.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Lookout Towers"
--8<-- "editoriais/final2026/l.cpp"
```

**No guia:** [Seção 6.7](../../06-programacao-dinamica/arvores.md).

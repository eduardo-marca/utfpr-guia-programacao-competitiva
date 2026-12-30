---
title: "Escape Plan"
description: "Editorial em português de Escape Plan, da Final Brasileira de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Escape Plan

<!-- editorial:final2026/e -->

## Enunciado resumido

Em uma árvore com arestas dirigidas da raiz $1$ para as folhas, cada folha $s$ deve ganhar uma aresta para um ancestral $e(s)$. Os destinos têm de ser diferentes, e toda folha deve conseguir chegar à raiz. Dê uma solução ou diga que não existe. **Limite:** $N \le 5 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Olhe para a subárvore de um vértice $v$. O que é preciso para conseguir sair dela?

??? dica "Dica 2"

    Processe a árvore das folhas para a raiz. Quando $v$ pode receber uma das folhas que ainda não têm destino?

??? dica "Dica 3"

    Quantas folhas precisam continuar subindo, no mínimo? Faz diferença qual delas você usa em $v$?

## Solução

**O que significa chegar à raiz.** Tome a subárvore de um nó $v \ne 1$. Para sair dela, é preciso que alguma folha de dentro tenha destino *acima* de $v$. Isso também basta: da folha se sobe a $e(s)$, dali se desce até a folha que escapa da subárvore de $e(s)$, e assim por diante até a raiz.

**Guloso.** Processe os nós dos filhos para os pais, com a lista das folhas da subárvore que ainda não têm destino. Em um nó interno $v$, dê $v$ a uma delas, desde que sobre *pelo menos uma* para subir. Recusar uma folha sem necessidade só deixa mais gente para menos ancestrais. Qual delas usar não importa, porque todas podem ir aos mesmos nós daqui para cima.

**Na raiz.** Ela recebe a última folha. Se sobrar alguma, a resposta é `*`. É o que acontece sempre que a raiz tem dois ou mais filhos, pois cada um manda ao menos uma folha.

**Implementação.** Juntar as listas dos filhos tem de custar $\bigO{1}$. Guarde o começo e o fim de cada lista encadeada. Como $P_i < i$, basta percorrer os nós de $N$ a $1$, sem recursão.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Escape Plan"
--8<-- "editoriais/final2026/e.cpp"
```

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md).

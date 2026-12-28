---
title: "Advent Calendar"
description: "Editorial em português de Advent Calendar, do AtCoder Beginner Contest 489."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Advent Calendar

<!-- editorial:abc489/a -->

## Enunciado resumido

Um calendário do Advento tem uma porta para cada dia de 1 a 24 de dezembro. A partir do dia 1, toda manhã é aberta a porta daquele dia. Quantas portas ainda estão fechadas na noite do dia $D$?

**Limites:** $1 \le D \le 24$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas portas já foram abertas na noite do dia 1? E na do dia 2?

??? dica "Dica 2"

    A porta do próprio dia $D$ está aberta ou fechada à noite?

## Solução

A porta do dia é aberta de manhã, então na noite do dia $D$ já estão abertas as portas $1, 2, \ldots, D$. São $D$ portas abertas de um total de $24$, e restam $24 - D$ fechadas.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $D = 20$, continuam fechadas as portas $21$, $22$, $23$ e $24$. São $24 - 20 = 4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Advent Calendar"
--8<-- "editoriais/abc489/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar a porta do dia $D$ como fechada e responder $25 - D$. O caso $D = 24$ mostra o erro: a resposta certa é $0$.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md), sobre a leitura do enunciado.

**Testes:** os 3 exemplos oficiais e os 24 valores possíveis de $D$, contra a simulação das portas. Sem envio ao juiz.

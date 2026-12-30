---
title: "João João"
description: "Editorial em português de João João, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# João João

<!-- editorial:sbc2025/j -->

## Enunciado resumido

Uma prova precisa de uma questão de cada nível, de $1$ a $4$. Dados os níveis de $10$ questões prontas, quantas faltam criar?

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Questões repetidas do mesmo nível ajudam?

??? dica "Dica 2"

    Quantos níveis diferentes já aparecem? Que estrutura conta isso sozinha?

## Solução

A resposta é $4$ menos o número de níveis distintos. Um `set` conta os distintos sem nenhum caso especial.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="João João"
--8<-- "editoriais/sbc2025/j.cpp"
```

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md).

---
title: "A healthy menu"
description: "Editorial em português de A healthy menu, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# A healthy menu

<!-- editorial:sbc2025/a -->

## Enunciado resumido

Uma pesquisa perguntou de quais das $n$ frutas gostam os alunos de cada uma das $m$ turmas: $g_{ij}$ alunos da turma $j$ gostam da fruta $i$. Um aluno pode gostar de várias, e todos gostam de pelo menos uma. Qual é o menor número total de alunos? **Limites:** $n, m \le 1000$; $g_{ij} \le 10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As turmas dependem umas das outras? Resolva para uma só.

??? dica "Dica 2"

    Em uma turma, qual é o menor número de alunos que explica todas as contagens? Confira na entrada o que é linha e o que é coluna.

## Solução

As turmas são independentes. Uma turma tem pelo menos tantos alunos quanto a sua fruta mais popular, e esse número basta: os que gostam das outras frutas podem ser escolhidos entre eles. A resposta é a soma dos máximos das colunas: no primeiro exemplo, $20 + 20 + 14 = 54$.

**Cuidado.** As linhas são as frutas, e as turmas são as colunas: somar os máximos das linhas é o erro natural. O primeiro exemplo o denuncia, porque daria $20 + 20 + 18$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n m}$

**Memória:** $\bigO{m}$

</div>

## Código

```cpp title="A healthy menu"
--8<-- "editoriais/sbc2025/a.cpp"
```

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md).

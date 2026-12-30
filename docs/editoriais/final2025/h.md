---
title: "Harder Horizons"
description: "Editorial em português de Harder Horizons, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Harder Horizons

<!-- editorial:final2025/h -->

## Enunciado resumido

Divida uma sequência de $N$ números em grupos consecutivos, de modo que o máximo de cada grupo seja maior que o do anterior. Qual é o maior número de grupos? **Limites:** $N, D_i \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que o máximo de um grupo é em relação a *tudo* o que veio antes dele?

??? dica "Dica 2"

    Em quais elementos um grupo novo pode começar? Dá para começar um em todos eles?

## Solução

O máximo de cada grupo é maior que tudo o que veio antes dele. Então há no máximo um grupo para cada elemento que é **maior que todos os anteriores**. E esse número é atingido: comece um grupo novo em cada um deles. Em $2\ 1\ 4\ 2\ 3\ 5$ são três: $2$, $4$ e $5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Harder Horizons"
--8<-- "editoriais/final2025/h.cpp"
```

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md).

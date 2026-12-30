---
title: "LLMs"
description: "Editorial em português de LLMs, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# LLMs

<!-- editorial:sbc2025/l -->

## Enunciado resumido

Implemente um previsor de palavras. O dicionário tem $n$ palavras, cada uma com um vetor inteiro $(x, y)$; há também um texto de $m$ palavras. Dada uma frase, tome as suas últimas $k$ palavras e ache todas as ocorrências desse trecho no texto. As palavras que vêm logo depois são as candidatas (as que não estão no dicionário valem $(0, 0)$). A previsão é a palavra $d$ do dicionário com a maior soma dos produtos escalares com as candidatas; no empate, a primeira do dicionário. Sem candidatas, repita com $k - 1$; se $k$ chega a $0$, a previsão é `*`. **Limites:** $n, m \le 1000$; até $10$ frases de até $8$ palavras; $k \le 5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Não há truque escondido: separe a tarefa em funções pequenas. O que muda quando nenhuma ocorrência gera candidata?

??? dica "Dica 2"

    Em vez de um produto escalar por candidata, dá para fazer um só por palavra do dicionário?

??? dica "Dica 3"

    Confira os casos de borda: uma ocorrência no fim do texto, candidatas que valem $(0, 0)$ e pontuações negativas.

## Solução

**Não há truque**, e é por isso que o problema assusta mais do que devia: o desafio é ler com calma e implementar sem erro. Bom para quem gosta de código organizado enquanto os colegas pensam nos outros.

**Uma simplificação.** A soma dos produtos escalares de $d$ com as candidatas é o produto de $d$ com a *soma* das candidatas. Some os vetores uma vez e faça um produto por palavra do dicionário.

**Os detalhes.**

-   Uma ocorrência no fim do texto não tem palavra seguinte e não gera candidata.

-   Se há candidatas, há previsão, mesmo que todas valham $(0, 0)$: nesse caso, todas empatam em $0$ e vence a primeira do dicionário. Por isso o código conta as ocorrências, em vez de olhar a soma.

-   As pontuações podem ser negativas: comece o máximo em `LLONG_MIN`, não em $0$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{q k (m k + n)} \text{ comparações}$

**Memória:** $\bigO{n + m}$

</div>

## Código

```cpp title="LLMs"
--8<-- "editoriais/sbc2025/l.cpp"
```

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md).

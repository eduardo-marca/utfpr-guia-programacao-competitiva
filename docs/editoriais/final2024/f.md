---
title: "Finding Privacy"
description: "Editorial em português de Finding Privacy, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Finding Privacy

<!-- editorial:final2024/f -->

## Enunciado resumido

Há $N$ lugares em fila, todos livres. Uma pessoa só ocupa um lugar livre que não tenha vizinho ocupado. Mostre uma ocupação com exatamente $K$ pessoas em que mais ninguém consiga entrar, ou imprima `*`. **Limites:** $1 \le K \le N \le 10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Entre duas pessoas seguidas, quantos lugares livres pode haver no fim? E nas pontas da fila?

??? dica "Dica 2"

    Com $K$ pessoas, qual é o menor $N$ possível? E o maior? Todos os valores entre eles servem?

## Solução

**Olhe para os vãos.** Entre duas pessoas seguidas há pelo menos $1$ lugar livre. Com $3$, alguém caberia no do meio, então são $1$ ou $2$. Nas pontas da fila, pelo mesmo motivo, sobram $0$ ou $1$.

**Quais $N$ servem.** São $K - 1$ vãos internos e duas pontas. O menor tamanho é $K + (K - 1) = 2K - 1$. Cada um dos $K + 1$ espaços aceita mais um lugar, e o maior é $3K$. Tudo entre os dois também serve: basta distribuir os $N - (2K - 1)$ lugares extras, no máximo um por espaço.

**Confira com um caso pequeno.** Com $K = 1$, servem $N = 1$, $2$ e $3$. Para $N = 5$ a resposta é `*`, como no primeiro exemplo da prova. Foram $1369$ envios para $323$ aceitos: o erro comum é esquecer que as pontas têm uma regra diferente dos vãos do meio.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Finding Privacy"
--8<-- "editoriais/final2024/f.cpp"
```

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md).

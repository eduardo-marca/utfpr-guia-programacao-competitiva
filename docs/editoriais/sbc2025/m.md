---
title: "Minas Gerais' walls"
description: "Editorial em português de Minas Gerais' walls, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Minas Gerais' walls

<!-- editorial:sbc2025/m -->

## Enunciado resumido

Um muro tem $n$ trechos com alturas $x_i$. Um reforço de tamanho $k$, aplicado no trecho $j$, soma $k$ à altura de $j$, $k - 1$ à de $j - 1$, e assim por diante, até somar $1$ à de $j - k + 1$ (o que passar do começo do muro é ignorado). Com exatamente um reforço, qual é a maior altura mínima possível? **Limites:** $k \le n \le 10^5$; $x_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se dá para deixar tudo com altura pelo menos $h$, dá também para alturas menores. O que isso sugere?

??? dica "Dica 2"

    Fixe $h$. Um trecho baixo $i$ precisa de um certo ganho. Em que posições $j$ o reforço dá esse ganho a ele?

## Solução

**Testar cada $j$ é caro**, a menos de uma estrutura de dados. Mas “a maior altura mínima” pede busca binária na resposta: se dá para deixar tudo com pelo menos $h$, dá também para qualquer altura menor.

**O teste.** Fixe $h$. Cada trecho $i$ com $x_i < h$ precisa ganhar $h - x_i$. O reforço em $j \ge i$ dá a ele $k - (j - i)$, então $j$ precisa satisfazer

$$
i \le j \le i + k - (h - x_i).
$$

Cada trecho baixo impõe um intervalo para $j$; o teste passa se a interseção de todos não é vazia. Se nenhum trecho é baixo, qualquer $j$ serve.

**Limites da busca.** A altura $1$ sempre serve, e a resposta não passa de $10^9 + 10^5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log V}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Minas Gerais' walls"
--8<-- "editoriais/sbc2025/m.cpp"
```

**No guia:** [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md).

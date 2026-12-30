---
title: "Baralho Embaralhado"
description: "Editorial em português de Baralho Embaralhado, da Primeira fase de 2023."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Baralho Embaralhado

<!-- editorial:sbc2023/b -->

## Enunciado resumido

Um embaralhamento justo divide o baralho em duas partes (a de cima e a de baixo, talvez vazias) e as intercala, mantendo a ordem dentro de cada uma. Partindo de $1, 2, \ldots, n$, qual é o menor número de embaralhamentos que produz a permutação dada? **Limite:** $n \le 10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Olhe para os valores consecutivos. Em que casos $x + 1$ aparece antes de $x$ na permutação?

??? dica "Dica 2"

    Divida os valores em blocos que aparecem em ordem. Quantos blocos pode haver depois de um embaralhamento? E depois de $k$?

??? dica "Dica 3"

    Pense de trás para a frente: como desfazer um embaralhamento de modo que os blocos se juntem dois a dois?

## Solução

**Olhe os valores consecutivos.** Divida $1, \ldots, n$ em blocos de valores consecutivos que aparecem em ordem: o valor $x + 1$ começa um bloco novo quando está *antes* de $x$ na permutação. O baralho inicial tem um bloco.

**Cada embaralhamento no máximo dobra os blocos.** O corte separa o baralho em duas partes, e cada bloco pode ser dividido entre elas. Intercalar mantém a ordem de cada parte, então de $b$ blocos saem no máximo $2b$. Logo, com $k$ embaralhamentos, há no máximo $2^k$ blocos.

**E dá para alcançar.** Pense de trás para a frente: numere os blocos de $0$ a $b - 1$ e desfaça um embaralhamento pondo em cima as cartas dos blocos de número par, e embaixo as dos ímpares, sem mudar a ordem em cada parte. Os blocos $2i$ e $2i + 1$ ficam em ordem um depois do outro e se juntam: sobram $\lceil b / 2 \rceil$. Então a resposta é o menor $k$ com $2^k \ge b$.

No exemplo de $10$ cartas, há $5$ blocos, e a resposta é $3$. O teste compara a fórmula com uma BFS em todas as permutações de até $6$ cartas.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Baralho Embaralhado"
--8<-- "editoriais/sbc2023/b.cpp"
```

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).

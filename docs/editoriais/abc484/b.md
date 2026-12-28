---
title: "Nineball"
description: "Editorial em português de Nineball, do AtCoder Beginner Contest 484."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Nineball

<!-- editorial:abc484/b -->

## Enunciado resumido

Numa partida de sinuca com bolas numeradas de $1$ a $9$, restam $K$ bolas na mesa, com números $A_1, \ldots, A_K$. O jogador deve mirar na de menor número. Se a bola $9$ não está mais na mesa, porém, o jogo já acabou. Imprima o número da bola a mirar, ou $-1$ se o jogo acabou.

**Limites:** $1 \le K \le 9$; $1 \le A_i \le 9$, todos diferentes.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Há duas perguntas independentes sobre a lista. Quais são?

??? dica "Dica 2"

    A biblioteca padrão responde a cada uma com uma função: `count` (ou `find`) e `min_element`.

## Solução

Primeiro verificamos se o $9$ aparece na lista. Se não aparece, a resposta é $-1$, sejam quais forem as outras bolas. Se aparece, a resposta é o menor elemento.

Também dá para responder às duas perguntas durante a leitura, sem vetor.

!!! exemplo "Exemplo: os três exemplos do enunciado"

    Em $(6, 4, 2, 9, 8)$, o $9$ está presente e o menor é $2$. Em $(8, 2, 4, 6)$, o menor também é $2$, mas falta o $9$, e a resposta é $-1$. Em $(7, 9, 6)$, a resposta é $6$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{K}$

**Memória:** $\bigO{K}$

</div>

## Código

```cpp title="Nineball"
--8<-- "editoriais/abc484/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Imprimir o mínimo sem conferir a bola $9$, como no segundo exemplo.

    -   Supor que a lista vem ordenada e olhar só o primeiro ou o último elemento.

    -   Tratar à parte o caso em que só resta a bola $9$. Ela é o mínimo, e a regra geral já responde $9$.

**No guia:** [Seção 2.6](../../02-cpp-e-stl/algoritmos.md), sobre os algoritmos da biblioteca padrão.

**Testes:** os 3 exemplos oficiais e todos os $511$ conjuntos de bolas, cada um em 10 ordens aleatórias. Sem envio ao juiz.

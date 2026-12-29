---
title: "Containers"
description: "Editorial em português de Containers, da primeira fase da Maratona SBC de 2016."
problema: https://judge.beecrowd.com/pt/problems/view/2237
---

# Containers

<!-- editorial:problema -->

## Enunciado resumido

Um navio tem $8$ containers, em $2$ fileiras de $4$. Um movimento troca de lugar dois containers vizinhos, na mesma linha ou na mesma coluna, e custa a soma dos pesos dos dois. Dadas a arrumação inicial e a final, ache o menor custo para passar de uma à outra.

**Limites:** pesos de $1$ a $1000$. Pode haver pesos iguais. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Levar um container por vez ao lugar certo mexe nos outros. Em vez de planejar, quantas arrumações diferentes existem?

??? dica "Dica 2"

    São no máximo $8!$. Pense em cada arrumação como um vértice de um grafo. O que são as arestas?

??? dica "Dica 3"

    As arestas têm custos diferentes. Que algoritmo acha o caminho mais barato?

## Solução

**Por que um plano guloso falha.** Pôr cada container no lugar, um a um, pode carregar várias vezes um container pesado que bastava contornar com um leve. É difícil decidir isso localmente.

**Um grafo de arrumações.** São $8$ containers em $8$ posições: no máximo $8! = 40\,320$ arrumações. É pouco. Monte um grafo em que

- cada **vértice** é uma arrumação completa;
- cada **aresta** é uma troca entre vizinhos, com custo igual à soma dos dois pesos.

De cada arrumação saem $10$ trocas: $3$ em cada linha e $4$ entre as linhas. A resposta é o caminho mais barato da arrumação inicial à final.

**Dijkstra, e não BFS.** A BFS acharia o menor **número** de trocas. Aqui os custos variam: três trocas leves podem ser mais baratas que uma pesada. Como todos são positivos, o algoritmo de Dijkstra resolve.

**Sem construir o grafo.** Os vizinhos são gerados na hora: troque duas posições, use o resultado e desfaça. As distâncias ficam em um `map` com a arrumação, um vetor de $8$ pesos, como chave. Pesos iguais não exigem cuidado: arrumações com os mesmos pesos nas mesmas posições são o mesmo vértice.

!!! exemplo "Exemplo: segundo exemplo da prova"

    A segunda linha precisa passar de $5, 10, 7, 8$ para $5, 8, 7, 10$:

    | Troca | Segunda linha | Custo | Total |
    |---|---|---|---|
    | 10 e 7 | $5, 7, 10, 8$ | 17 | 17 |
    | 10 e 8 | $5, 7, 8, 10$ | 18 | 35 |
    | 7 e 8 | $5, 8, 7, 10$ | 15 | 50 |

    Passar pela primeira linha, com pesos de $1$ a $4$, não compensa neste caso: os containers leves também precisariam voltar ao lugar. O Dijkstra confirma que $50$ é o mínimo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{8! \cdot 10 \cdot \log(8!)}$

**Memória:** $\bigO{8!}$

</div>

O nosso teste mais lento levou cerca de 0,2 s.

## Código

```cpp title="Containers"
--8<-- "editoriais/problemas/beecrowd-2237.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar BFS. Ela minimiza o número de trocas, e não o custo.

    -   Ligar o fim da primeira linha ao começo da segunda. As posições $3$ e $4$, contando de zero, não são vizinhas.

    -   Esquecer de desfazer a troca antes de testar a próxima.

    -   Fixar o custo de uma troca pelas posições. Ele depende dos pesos que estão nelas naquele momento.

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md) (Dijkstra) e [Seção 4.1](../../04-paradigmas/busca-completa.md) (espaço de estados).

**Testes:** os 3 exemplos oficiais e 12 casos aleatórios, 8 deles com pesos repetidos, contra outro algoritmo de caminho mínimo. Sem envio ao juiz.

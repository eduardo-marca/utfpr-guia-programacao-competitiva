---
title: "Disjoint Set Union"
description: "Editorial em português de Disjoint Set Union, do AtCoder Library Practice Contest, problema A."
problema: https://atcoder.jp/contests/practice2/tasks/practice2_a
---

# Disjoint Set Union

<!-- editorial:problema -->

## Enunciado resumido

Um grafo começa com $N$ vértices e nenhuma aresta. Processe $Q$ pedidos de dois tipos: `0 u v` cria a aresta entre $u$ e $v$, e `1 u v` pergunta se existe caminho entre $u$ e $v$ (1 para sim, 0 para não).

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$, com vértices de 0 a $N - 1$. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma busca em cada pergunta responde certo. Quanto ela custa?

??? dica "Dica 2"

    O caminho exato não importa. O que basta saber sobre cada vértice?

??? dica "Dica 3"

    Dê a cada grupo de vértices conectados um representante. Como juntar dois grupos sem atualizar todos os vértices?

## Solução

**Por que buscar a cada pergunta falha.** Uma BFS pode visitar $2 \cdot 10^5$ vértices, e há até $2 \cdot 10^5$ perguntas.

**Só os grupos importam.** As arestas nunca são apagadas, então os grupos de vértices conectados só se juntam. Precisamos de duas operações: descobrir o grupo de um vértice e juntar dois grupos.

**Union-find.** Cada grupo é uma árvore. Cada vértice aponta para um pai, e a raiz, que aponta para si mesma, representa o grupo.

- **Mesma componente?** Suba de $u$ e de $v$ até as raízes e compare.
- **Nova aresta:** faça a raiz de um grupo apontar para a raiz do outro. Se já são a mesma, nada muda.

Dois cuidados deixam as árvores baixas: o grupo **menor** passa a apontar para o maior, e, ao subir, cada vértice visitado passa a apontar para o avô. Com os dois, o custo por operação é praticamente constante.

!!! exemplo "Exemplo: o caso oficial, com 4 vértices"

    | Pedido | Resposta | Grupos depois |
    |---|:---:|---|
    | `1 0 1` | 0 | $\{0\}, \{1\}, \{2\}, \{3\}$ |
    | `0 0 1` | | $\{0, 1\}, \{2\}, \{3\}$ |
    | `0 2 3` | | $\{0, 1\}, \{2, 3\}$ |
    | `1 0 1` | 1 | |
    | `1 1 2` | 0 | |
    | `0 0 2` | | $\{0, 1, 2, 3\}$ |
    | `1 1 3` | 1 | |

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \, \alpha(N)}$

**Memória:** $\bigO{N}$

</div>

$\alpha$ é uma função que cresce tão devagar que não passa de 4 na prática.

## Código

```cpp title="Disjoint Set Union"
--8<-- "editoriais/problemas/practice2-a.cpp"
```

!!! cuidado "Erros comuns"

    -   Ligar $u$ diretamente a $v$, e não as raízes. Parte do grupo de $u$ ficaria para trás.

    -   Comparar `pai[u] == pai[v]`. Os pais podem ser diferentes mesmo no mesmo grupo. Compare as raízes.

    -   Somar os tamanhos quando os dois já estavam no mesmo grupo.

**No guia:** [Seção 5.2](../../05-estruturas-de-dados/dsu.md) (union-find).

**Testes:** o caso oficial, 300 casos aleatórios contra a atualização de todos os vértices e dois casos com $N = Q = 2 \cdot 10^5$ (0,06 s). Sem envio ao juiz.

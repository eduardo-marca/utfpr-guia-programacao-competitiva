---
title: "Biketopia's Cyclic Track"
description: "Editorial em português de Biketopia's Cyclic Track, da Final Brasileira de 2024."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Biketopia's Cyclic Track

<!-- editorial:final2024/b -->

## Enunciado resumido

Um grafo simples e conexo tem todos os vértices com grau pelo menos $3$. Encontre um ciclo, sem repetir arestas, tal que o grafo continue conexo depois de removidas as arestas dele, ou imprima `*`. **Limites:** $N \le 2 \cdot 10^5$; $M \le 3 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Monte uma árvore de DFS. Que forma têm os ciclos que uma única aresta de fora da árvore fecha?

??? dica "Dica 2"

    Para o resto continuar conexo, cada vértice do ciclo precisa chegar à raiz por fora dele. O que o grau pelo menos $3$ garante?

??? dica "Dica 3"

    Entre todas as arestas de retorno, qual ponta de cima escolher para que nenhuma outra termine dentro do ciclo?

## Solução

**Por onde começar.** Numa árvore de DFS, toda aresta fora da árvore liga um vértice a um ancestral. Cada uma delas fecha um ciclo com o caminho da árvore. Qual escolher?

**O extremo certo.** Escolha a aresta de retorno cuja ponta de cima é a mais funda. Seja $x$ essa ponta e $y$ a de baixo. O ciclo é a aresta $x$–$y$ mais o caminho da árvore entre elas.

**Por que o resto continua conexo.** Basta mostrar que cada vértice do ciclo ainda chega à raiz. O próprio $x$ sobe pela árvore, que está intacta acima dele. Seja $v$ outro vértice do ciclo. Ele tem grau pelo menos $3$, e o ciclo usa só duas das suas arestas. Olhe para uma terceira:

-   se é uma aresta de retorno que sobe, ela termina em $x$ ou acima, pela escolha de $x$, e dali há caminho até a raiz;

-   uma aresta de retorno que desce não existe: a ponta de cima dela seria $v$, mais funda que $x$;

-   se é uma aresta da árvore que desce, siga por filhos até uma folha. A folha tem grau pelo menos $3$, e portanto uma aresta de retorno, que termina em $x$ ou acima.

Nenhum desses caminhos usa uma aresta do ciclo. Logo sempre existe resposta, e o `*` do enunciado é uma isca.

**Uma tentativa que falha.** O menor ciclo do grafo parece inofensivo, mas pode separar partes ligadas só por ele. O que protege aqui é a profundidade, e não o tamanho.

**Implementação.** A profundidade da DFS chega a $2 \cdot 10^5$: prefira a versão com pilha explícita.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Biketopia's Cyclic Track"
--8<-- "editoriais/final2024/b.cpp"
```

**No guia:** Seções [7.3](../../07-grafos/dfs.md) e [7.8](../../07-grafos/pontes.md).

---
title: "Odd Cycle"
description: "Editorial em português de Odd Cycle, do AtCoder Beginner Contest 472."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Odd Cycle

<!-- editorial:abc472/e -->

## Enunciado resumido

É dado um grafo simples, conexo e não dirigido, com $N$ vértices e $M$ arestas. Encontre um ciclo com quantidade ímpar de vértices, todos distintos, e imprima o tamanho $K$ e os vértices na ordem do ciclo. Se não existe, imprima $-1$. Qualquer ciclo ímpar é aceito. São $T$ casos de teste.

**Limites:** $1 \le T \le 2 \cdot 10^5$; $1 \le N, M \le 2 \cdot 10^5$; a soma dos $N$ e a soma dos $M$ são no máximo $2 \cdot 10^5$ cada.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Que grafos não têm nenhum ciclo ímpar? Como se testa isso?

??? dica "Dica 2"

    Faça uma BFS e olhe o nível de cada vértice. Entre quais níveis pode haver uma aresta?

??? dica "Dica 3"

    Achou uma aresta entre dois vértices do mesmo nível? Suba pelos pais dos dois ao mesmo tempo.

## Solução

Um grafo tem ciclo ímpar exatamente quando não é bipartido. O teste usual de bipartição responde se existe, mas aqui precisamos do ciclo. A BFS dá as duas coisas.

**Passo 1: onde as arestas podem estar.** Seja $\mathit{nivel}[v]$ a distância do vértice $1$ até $v$. Os níveis das duas pontas de uma aresta diferem em no máximo $1$, porque quem está ligado a $v$ está no máximo um passo mais longe que ele. Então toda aresta liga níveis vizinhos ou fica dentro de um mesmo nível.

**Passo 2: quando a resposta é $-1$.** Se nenhuma aresta fica dentro de um nível, toda aresta liga um nível par a um ímpar. Ao andar por um ciclo, a paridade troca a cada passo, e só volta ao valor inicial depois de um número par de passos. Logo, não há ciclo ímpar.

**Passo 3: quando existe.** Suponha que há uma aresta entre $x$ e $y$, os dois no mesmo nível. Subimos de $x$ e de $y$ pelos pais da BFS, um passo de cada lado, até os dois caminhos se encontrarem em um vértice $p$. Como os níveis são iguais, os dois chegam a $p$ depois do mesmo número $d$ de passos. O ciclo

$$
x \to \cdots \to p \to \cdots \to y \to x
$$

tem $d$ vértices do lado de $x$, $d$ do lado de $y$ e mais o $p$: são $2d + 1$, um número ímpar. Como $x \ne y$, temos $d \ge 1$ e o ciclo tem ao menos três vértices. Eles são distintos porque $p$ é o *primeiro* encontro: antes dele, os dois caminhos não têm vértice em comum.

**Por que a ideia ingênua falha.** Uma tentação é parar ao ver a aresta $x$–$y$ e imprimir os caminhos inteiros de $x$ e de $y$ até a raiz. Isso é um passeio fechado de tamanho ímpar, mas os vértices acima de $p$ aparecem duas vezes, e a saída exige vértices distintos.

!!! exemplo "Exemplo: terceiro caso do enunciado"

    O grafo é o ciclo $1, 2, 3, 4, 5$. A BFS a partir de $1$ dá os níveis da figura, com as arestas para os pais em traço grosso.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc472/e-1.svg){ .diagrama }
    </figure>

    A aresta $3$–$4$ fica dentro do nível $2$. No código, a última vez que ela é vista é a partir do $4$, então $x = 4$ e $y = 3$. Subindo, os pares são $(4, 3)$, $(5, 2)$ e $(1, 1)$. O lado de $x$ é $4, 5$, o encontro é $1$, e o lado de $y$, de cima para baixo, é $2, 3$. A saída é `4 5 1 2 3`. O enunciado mostra outra ordem, e as duas são válidas.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Odd Cycle"
--8<-- "editoriais/abc472/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Imprimir os dois lados na mesma direção. O segundo precisa ser invertido, senão há vizinhos na saída sem aresta entre eles.

    -   Incluir o encontro $p$ duas vezes, o que deixa o ciclo com tamanho par.

    -   Usar vetores globais do tamanho máximo e limpá-los inteiros em cada caso. Com $T = 2 \cdot 10^5$, isso custa $4 \cdot 10^{10}$ operações.

    -   Interromper a leitura das arestas de um caso ao descobrir a resposta. O resto da entrada fica desalinhado.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md) e [Seção 7.3](../../07-grafos/dfs.md), que trata de grafos bipartidos.

**Testes:** o exemplo oficial, todos os grafos conexos com $2 \le N \le 6$ e 4 casos grandes, com $N$ ou $M$ perto de $2 \cdot 10^5$. O teste confere o ciclo impresso (tamanho, vértices distintos e arestas) e compara a existência com todas as pinturas em duas cores. Sem envio ao juiz.

# Algoritmo húngaro

<!-- apostila:inicio -->

**Problema.** Há $n$ trabalhadores e $m \ge n$ tarefas; o trabalhador $i$ cobra $a_{ij}$ pela tarefa $j$. Dar uma tarefa diferente a cada trabalhador com o menor custo total (Task Assignment, CSES). É um emparelhamento perfeito de custo mínimo num bipartido completo. Com $n \le 20$, a DP em máscaras ([Código 6.10](../06-programacao-dinamica/bitmask.md#cod-tsp)) resolve; com fluxo de custo mínimo, custa $\bigO{n \cdot n^2 \log n}$. O algoritmo húngaro resolve em $\bigO{n^2 m}$, com um código curto.

!!! ideia "Ideia principal"

    Mantenha *potenciais* $u_i$ (linhas) e $v_j$ (colunas) com $u_i + v_j \le a_{ij}$ para todo par. Uma aresta é *justa* se $u_i + v_j = a_{ij}$. Se existe um emparelhamento perfeito só com arestas justas, ele é ótimo: o seu custo é $\sum u_i + \sum v_j$, e todo emparelhamento perfeito custa pelo menos isso (com $m > n$, as colunas que sobram têm $v_j \le 0$, o que mantém o argumento). O algoritmo insere os trabalhadores um a um, procurando um caminho aumentante por arestas justas e ajustando os potenciais quando ele não existe.

Ao inserir o trabalhador $i$, o algoritmo faz uma espécie de Dijkstra sobre as colunas, com distâncias dadas pelos custos reduzidos $a_{ij} - u_i - v_j \ge 0$. A cada passo, a menor distância $\delta$ entre as colunas não visitadas é subtraída dos potenciais: as colunas visitadas e suas linhas mudam de forma que as arestas já justas continuam justas e pelo menos uma aresta nova fica justa. Quando o caminho chega a uma coluna livre, invertemos o caminho alternante e o emparelhamento cresce em um. Cada inserção custa $\bigO{nm}$ e, ao fim, o custo ótimo é $-v_0$ (o potencial da coluna fictícia usada como ponto de partida acumula as mudanças).

<a id="cod-hungaro" class="ancora"></a>

```cpp title="Código 9.9 · Algoritmo húngaro"
--8<-- "09-fluxo-e-emparelhamento/hungaro.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2 m}$

**Memória:** $\bigO{nm}$

</div>

!!! dica "Dica"

    Para maximizar, troque o sinal dos custos. Se houver menos tarefas que trabalhadores, transponha a matriz. Se alguns pares forem proibidos, use um custo grande (mas que não estoure ao ser somado $n$ vezes) e confira, no fim, se algum par proibido foi usado.

<!-- apostila:fim -->

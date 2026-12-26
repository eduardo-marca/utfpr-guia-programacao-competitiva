# Componentes fortemente conexas

<!-- apostila:inicio -->

**Problema.** Num grafo dirigido, quais vértices conseguem chegar uns aos outros? Em CSES *Flight Routes Check*, pergunta-se se todo vértice alcança todos os outros; em *Planets and Kingdoms*, pede-se para agrupar os vértices mutuamente alcançáveis.

!!! definicao "Definição 7.5"

    Dois vértices $u$ e $v$ são **fortemente conectados** se há caminho de $u$ para $v$ e de $v$ para $u$. Essa relação é de equivalência, e suas classes são as **componentes fortemente conexas** (SCCs). Contraindo cada SCC num único vértice, obtemos o **grafo de condensação**, que é sempre um DAG: um ciclo entre componentes as juntaria numa só.

!!! ideia "Ideia principal"

    Como a condensação é um DAG, muitos problemas em grafos dirigidos com ciclos se resolvem em dois passos: encontre as SCCs, depois faça DP sobre o DAG de componentes ([Seção 7.4](topologica.md)).

## Algoritmo de Kosaraju

1.  Faça uma DFS em todo o grafo, anotando a ordem em que os vértices *terminam*.

2.  No grafo *transposto* (arestas invertidas), faça DFSs a partir dos vértices em ordem *decrescente* de término. Cada DFS da segunda fase visita exatamente uma SCC.

!!! teorema "Lema 7.6"

    Se há uma aresta da componente $C$ para a componente $C' \ne C$, o maior tempo de término em $C$ é maior que o maior tempo de término em $C'$.

??? prova "Ideia da prova"

    Se a DFS entrou em $C$ antes de $C'$, ela alcança todo $C'$ antes de terminar o primeiro vértice de $C$. Se entrou em $C'$ antes, termina todo $C'$ sem alcançar $C$ (não há caminho de volta, senão seriam a mesma componente), e só depois visita $C$.

Logo o vértice de maior término está numa componente *fonte* da condensação. No transposto, ela vira sumidouro: a DFS a partir dele não sai da componente. Removida essa componente, o argumento se repete. As componentes saem em ordem topológica da condensação.

## Algoritmo de Tarjan

Tarjan encontra as SCCs com uma única DFS. Cada vértice recebe o tempo de entrada $tin[u]$ e o valor

$$
low[u] = \text{menor } tin \text{ alcançável a partir da subárvore de } u
\text{ usando arestas para vértices ainda na pilha}.
$$

Os vértices visitados vão para uma pilha. Se, ao terminar $u$, $low[u] = tin[u]$, nenhum vértice da subárvore de $u$ volta para cima de $u$: $u$ é o primeiro vértice visitado da sua SCC, que é formada por $u$ e tudo acima dele na pilha. As componentes saem em ordem topológica *inversa* (a primeira é um sumidouro).

<a id="cod-scc" class="ancora"></a>

```cpp title="Código 7.12 · Componentes fortemente conexas (Tarjan e Kosaraju)"
--8<-- "07-grafos/scc.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

!!! exemplo "Exemplo: Coin Collector, CSES"

    Cada sala tem moedas e os corredores são de mão única; queremos o máximo de moedas num passeio. Dentro de uma SCC, dá para pegar todas as moedas e voltar. Então somamos as moedas de cada componente e fazemos a DP de caminho de maior peso no DAG de condensação ([Código 7.5](topologica.md#cod-topologica)).

!!! cuidado "Cuidado"

    -   Lembre qual é a ordem das componentes: Tarjan dá a topológica inversa; Kosaraju, a topológica.

    -   As duas implementações são recursivas. Com $n$ grande e grafos em forma de caminho, cuidado com a pilha ([Seção 2.1](../02-cpp-e-stl/recursos.md)).

<!-- apostila:fim -->

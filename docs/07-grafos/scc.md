# Componentes fortemente conexas

<!-- animacao:scc antes:cod-scc -->

<!-- apostila:inicio -->

**Problema.** Num grafo dirigido, quais vértices conseguem chegar uns aos outros? Em CSES *Flight Routes Check*, pergunta-se se todo vértice alcança todos os outros; em *Planets and Kingdoms*, pede-se para agrupar os vértices mutuamente alcançáveis.

!!! definicao "Definição 7.6"

    Dois vértices $u$ e $v$ são **fortemente conectados** se há caminho de $u$ para $v$ e de $v$ para $u$. Essa relação é de equivalência, e suas classes são as **componentes fortemente conexas** (SCCs). Contraindo cada SCC num único vértice, obtemos o **grafo de condensação**, que é sempre um DAG: um ciclo entre componentes as juntaria numa só.

!!! ideia "Ideia principal"

    Como a condensação é um DAG, muitos problemas em grafos dirigidos com ciclos se resolvem em dois passos: encontre as SCCs, depois faça DP sobre o DAG de componentes ([Seção 7.4](topologica.md)).

## Algoritmo de Kosaraju

1.  Faça uma DFS em todo o grafo, anotando a ordem em que os vértices *terminam*.

2.  No grafo *transposto* (arestas invertidas), faça DFSs a partir dos vértices em ordem *decrescente* de término. Cada DFS da segunda fase visita exatamente uma SCC.

!!! teorema "Lema 7.7"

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

```cpp title="Código 7.15 · Componentes fortemente conexas (Tarjan e Kosaraju)"
--8<-- "07-grafos/scc.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

!!! exemplo "Exemplo: Coin Collector, CSES"

    Cada sala tem moedas e os corredores são de mão única; queremos o máximo de moedas num passeio. Dentro de uma SCC, dá para pegar todas as moedas e voltar. Então somamos as moedas de cada componente e fazemos a DP de caminho de maior peso no DAG de condensação ([Código 7.6](topologica.md#cod-topologica)).

!!! cuidado "Cuidado"

    -   Lembre qual é a ordem das componentes: Tarjan dá a topológica inversa; Kosaraju, a topológica.

    -   As duas implementações são recursivas. Com $n$ grande e grafos em forma de caminho, cuidado com a pilha ([Seção 2.1](../02-cpp-e-stl/recursos.md)).

## Tornando o grafo fortemente conexo { #conexidade-forte }

**Problema.** As ruas de uma cidade são de mão única. Qual é o menor número de ruas novas para que se possa ir de qualquer cruzamento a qualquer outro? É pergunta sobre a condensação: dentro de uma SCC não falta nada.

!!! teorema "Teorema 7.8 (Eswaran e Tarjan)"

    Sejam $f$ o número de fontes (componentes em que nenhuma aresta entra) e $s$ o de sumidouros (de que nenhuma sai) da condensação. Se ela tem mais de um vértice, o mínimo é $\max(f, s)$ arestas. Com uma só componente, é $0$.

**Por que não menos.** Toda fonte precisa de uma aresta nova que entre nela, e todo sumidouro, de uma que saia. Uma aresta resolve no máximo uma fonte e um sumidouro. Uma componente isolada é fonte *e* sumidouro, e conta nos dois lados.

**Como conseguir.** Para cada fonte, procure com uma DFS um sumidouro ainda não visitado; as buscas compartilham os vértices visitados, e o custo total é linear. Obtemos $p$ pares $(f_i, t_i)$ em que $f_i$ alcança $t_i$. Toda fonte que sobra alcança um sumidouro já usado, e todo sumidouro que sobra é alcançado por uma fonte já usada. Agora:

1.  ligue $t_i \to f_{i+1}$, em círculo: os $p$ pares ficam num ciclo;

2.  ligue cada sumidouro que sobra a uma fonte que sobra. Cada aresta dessas forma um desvio que sai do ciclo e volta a ele;

3.  se sobrar só um dos tipos, ligue os sumidouros a $f_1$, ou $t_1$ às fontes.

São $\max(f, s)$ arestas ([Eswaran et al., 1976](../referencia/bibliografia.md#eswaran-tarjan-aumento)). Qualquer outra componente está num caminho de uma fonte a um sumidouro, e portanto também entra no ciclo.

<a id="cod-conexidade-forte" class="ancora"></a>

```cpp title="Código 7.16 · Menor conjunto de arestas que torna o grafo fortemente conexo"
--8<-- "07-grafos/conexidade-forte.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

!!! exemplo "Exemplo"

    Com as arestas $1 \to 2$ e $1 \to 3$ e o vértice $4$ isolado, são $f = 2$ fontes ($1$ e $4$) e $s = 3$ sumidouros ($2$, $3$ e $4$): bastam $3$ arestas, como $2 \to 4$, $4 \to 1$ e $3 \to 1$.

!!! cuidado "Cuidado"

    Se já há uma única SCC, a fórmula $\max(f, s)$ daria $1$ (a componente é fonte e sumidouro), mas a resposta é $0$. Quando o problema pede só o número, como o H da primeira fase de 2022, conte fontes e sumidouros e trate esse caso à parte.

<!-- apostila:fim -->

# Ordenação topológica e DAGs

<!-- animacao:topologica antes:"**Via DFS.**" -->
<!-- animacao:topologica-dfs antes:cod-topologica -->

<!-- apostila:inicio -->

**Problema.** Há $n$ tarefas e restrições “a tarefa $u$ deve ser feita antes de $v$”. Em que ordem fazer as tarefas? Modelando cada restrição como uma aresta $u \to v$, procuramos uma **ordenação topológica**: uma ordem dos vértices em que toda aresta vai de um vértice anterior para um posterior. Ela existe se e somente se o grafo é um DAG.

**Algoritmo de Kahn.** Um vértice sem arestas de entrada pode ser o primeiro. Coloque todos os vértices com grau de entrada 0 numa fila; ao retirar $u$, coloque-o na ordem e “apague” suas arestas, decrementando o grau de entrada de cada vizinho; quem chegar a 0 entra na fila. Se no fim sobrarem vértices, eles estão em ciclos (ou dependem de ciclos), e não há ordenação.

**Via DFS.** Numa DFS, quando $u$ termina, todos os vértices alcançáveis a partir de $u$ já terminaram. Logo, a ordem *decrescente* de término é uma ordenação topológica: basta empilhar $u$ ao terminar e inverter no fim.

<a id="cod-topologica" class="ancora"></a>

```cpp title="Código 7.6 · Ordenação topológica (Kahn e DFS) e DP em DAG"
--8<-- "07-grafos/topologica.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Para a menor ordenação topológica em ordem lexicográfica, troque a fila do algoritmo de Kahn por uma `priority_queue` de mínimo: $\bigO{(n + m) \log n}$.

## Programação dinâmica em DAGs

Toda DP é, no fundo, um cálculo num DAG cujos vértices são os estados e cujas arestas são as transições ([Seção 6.1](../06-programacao-dinamica/fundamentos.md)). A recíproca também vale: num DAG, processando os vértices em ordem topológica, cada vértice é visitado depois de todos os seus predecessores, e podemos calcular, por exemplo:

-   o **caminho mais longo** terminando em cada vértice: $\mathit{maior}[v] = \max_{u \to v} (\mathit{maior}[u] + 1)$ (em grafos gerais esse problema é NP-difícil, mas em DAGs é linear);

-   o **número de caminhos** de $s$ até cada vértice: $\mathit{cnt}[v] = \sum_{u \to v} \mathit{cnt}[u]$, com $\mathit{cnt}[s] = 1$;

-   caminhos mínimos com pesos quaisquer, inclusive negativos.

!!! exemplo "Exemplo: Longest Flight Route, CSES"

    Dado um DAG, encontre o caminho com mais vértices de $1$ até $n$. Com $\mathit{maior}[v]$ inicializado como $-\infty$ (exceto na origem) e o pai de cada vértice guardado na transição, a resposta é reconstruída como na BFS.

## Redução transitiva { #reducao-transitiva }

**Problema.** Num projeto com muitas dependências, várias são redundantes: se $a$ vem antes de $b$ e $b$ antes de $c$, dizer que $a$ vem antes de $c$ não acrescenta nada. Qual é o menor conjunto de arestas que mantém exatamente a mesma alcançabilidade? É a **redução transitiva** do DAG, o contrário do fecho transitivo.

!!! ideia "Ideia principal"

    Uma aresta $u \to v$ é redundante se e somente se existe *outro* caminho de $u$ a $v$. Num DAG, todas as redundantes podem sair ao mesmo tempo.

!!! teorema "Teorema 7.2"

    A redução transitiva de um DAG é única: são os pares $(u, v)$ em que $u$ alcança $v$ e nenhum outro vértice está num caminho de $u$ a $v$.

??? prova "Demonstração"

    Um par desses precisa de aresta direta: qualquer outro caminho teria um vértice no meio. E eles bastam: se $u$ alcança $v$ com alguém no meio, dividimos o caminho em dois e repetimos em cada parte. Como não há ciclos, o processo acaba, só com pares dessa forma.

<figure class="figura" markdown="span" id="fig-reducao-transitiva">
![As arestas tracejadas são redundantes: 0 → 3 tem o caminho por 1 (ou por 2), e 2 → 4, o caminho por 3. Ficam as cinco grossas.](../assets/figuras/07-grafos/reducao-transitiva.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 7.3.</strong> As arestas tracejadas são redundantes: $0 \to 3$ tem o caminho por 1 (ou por 2), e $2 \to 4$, o caminho por 3. Ficam as cinco grossas.</figcaption>
</figure>

**Algoritmo.** Processe os vértices do fim para o começo da ordem topológica, guardando em cada um o conjunto de vértices que ele alcança. Em $u$, percorra os sucessores do mais próximo ao mais distante *na ordem topológica*. Se $u$ já alcança $v$ por um sucessor anterior, a aresta é redundante; senão, ela fica, e $u$ passa a alcançar $v$ e tudo o que $v$ alcança. A ordem importa: um caminho alternativo até $v$ começa por um sucessor que vem antes de $v$, então ele já foi visto. Com `bitset`, cada união custa $n/64$ ([Seção 16.4](../16-topicos-adicionais/bitset.md)).

<a id="cod-reducao-transitiva" class="ancora"></a>

```cpp title="Código 7.7 · Redução transitiva de um DAG com bitset"
--8<-- "07-grafos/reducao-transitiva.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{m \log n + n m / 64}$

**Memória:** $\bigO{n^2 / 64} \text{ palavras}$

</div>

!!! dica "Dica"

    Com $n$ grande demais para os `bitset`s, as arestas costumam ter uma estrutura que simplifica o teste. Em Codeforces 2283F, as arestas que chegam em $i$ vêm de um intervalo $[l_i, r_i]$, com $r_i < i$. Aí, $j \to i$ é redundante se e somente se $j$ tem aresta para algum vértice $\le r_i$, e basta guardar o menor destino de cada $j$.

!!! cuidado "Cuidado"

    Com ciclos, a redução não é única e as arestas mínimas podem nem estar no grafo original. Comprima antes as componentes fortemente conexas ([Seção 7.7](scc.md)): cada uma com $c \ge 2$ vértices vira um ciclo de $c$ arestas, e a redução é feita na condensação.

<!-- apostila:fim -->

## Exemplos e detalhes

### O algoritmo de Kahn passo a passo

Considere o grafo:

```mermaid
flowchart LR
    A((A)) --> C((C))
    B((B)) --> C
    B --> D((D))
    C --> E((E))
    D --> E
    E --> F((F))
```

#### Calculando os graus de entrada

| Vértice | Grau de entrada |
|---|---:|
| A | 0 |
| B | 0 |
| C | 2 |
| D | 1 |
| E | 2 |
| F | 1 |

Os vértices `A` e `B` não possuem dependências.

Portanto, inicialmente:

```text
Fila: [A, B]
Ordenação: []
```

#### Processando os vértices

Vamos utilizar uma fila FIFO e considerar os vizinhos na ordem apresentada no grafo.

| Iteração | Vértice removido | Atualização | Fila após a operação | Ordenação |
|---|---|---|---|---|
| 1 | A | C: 2 → 1 | [B] | [A] |
| 2 | B | C: 1 → 0, D: 1 → 0 | [C, D] | [A, B] |
| 3 | C | E: 2 → 1 | [D] | [A, B, C] |
| 4 | D | E: 1 → 0 | [E] | [A, B, C, D] |
| 5 | E | F: 1 → 0 | [F] | [A, B, C, D, E] |
| 6 | F | Nenhuma | [] | [A, B, C, D, E, F] |

Como todos os seis vértices foram processados, a ordenação é válida.

Resultado:

```text
A → B → C → D → E → F
```

!!! cuidado "A ordenação não representa necessariamente um caminho"
    A sequência acima não significa que existem arestas entre todos os vértices consecutivos.

    Uma ordenação topológica apenas determina uma ordem que respeita todas as dependências.

### Menor ordem lexicográfica

A implementação tradicional de Kahn utiliza uma fila e pode retornar diferentes ordenações válidas.

Se um problema pedir a menor ordenação lexicográfica, podemos utilizar uma fila de prioridade mínima:

```cpp
priority_queue<
    int,
    vector<int>,
    greater<int>
> pq;
```

Assim, escolhemos sempre o menor vértice disponível.

Essa variação possui complexidade:

$$
O(V+E+V\log V)
$$

pois cada vértice entra e sai da fila de prioridade no máximo uma vez.

### Erros comuns

!!! cuidado "1. Confundir grau de entrada com grau de saída"
    O algoritmo de Kahn utiliza o grau de entrada, pois queremos processar um vértice apenas quando suas dependências tiverem sido resolvidas.

!!! cuidado "2. Ignorar ciclos"
    Nem todo grafo direcionado possui ordenação topológica.

    Sempre verifique se todos os vértices foram processados.

!!! cuidado "3. Assumir uma ordenação única"
    Um mesmo DAG pode possuir diversas ordenações topológicas válidas.

    Não compare a resposta diretamente com uma única sequência, a menos que o problema exija uma ordem específica.

!!! cuidado "4. Confundir ordenação com caminho"
    Uma ordenação topológica não representa necessariamente um caminho no grafo.

# Ordenação topológica e DAGs

<!-- animacao:topologica antes:"**Via DFS.**" -->
<!-- animacao:topologica-dfs antes:cod-topologica -->

<!-- apostila:inicio -->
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

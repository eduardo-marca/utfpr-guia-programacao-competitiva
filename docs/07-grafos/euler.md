# Caminhos e circuitos eulerianos

<!-- apostila:inicio -->

**Problema.** Percorrer *todas as arestas* exatamente uma vez (CSES *Mail Delivery*: sair da agência, passar por todas as ruas e voltar). Esse é um **circuito euleriano**; se não precisa voltar ao início, é um **caminho euleriano**. Ao contrário do caminho hamiltoniano (todos os *vértices*), este tem solução linear.

!!! teorema "Teorema 7.13 (Condições de existência)"

    Considere só os vértices com arestas; eles precisam estar numa mesma componente conexa (no dirigido, conexa ignorando a direção).

    -   Não dirigido: há circuito se e somente se todo grau é par; há caminho se e somente se há 0 ou 2 vértices de grau ímpar (e, com 2, o caminho vai de um ao outro).

    -   Dirigido: há circuito se e somente se, em todo vértice, grau de entrada $=$ grau de saída; há caminho se e somente se isso vale em todos menos dois: o início, com uma saída a mais, e o fim, com uma entrada a mais.

A necessidade é simples: cada passagem por um vértice usa uma aresta de chegada e uma de saída. A suficiência vem do algoritmo.

**Algoritmo de Hierholzer.** Ande a partir de $s$ usando arestas ainda não usadas até ficar preso; com as condições acima, isso só acontece no vértice final. Arestas não usadas podem ter ficado para trás: volte pelo caminho e, em cada vértice com arestas livres, faça outro passeio e “encaixe-o” ali. Com uma pilha, isso fica simples: o topo avança por uma aresta livre se houver; senão, é desempilhado e vai para a resposta. A resposta sai invertida.

<a id="cod-euler" class="ancora"></a>

```cpp title="Código 7.20 · Caminho e circuito euleriano (Hierholzer)"
--8<-- "07-grafos/euler.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

O código devolve vazio quando não há caminho a partir de $s$: ou o passeio não usou todas as arestas (grafo desconexo), ou os graus não permitem.

!!! exemplo "Exemplo: Sequência de De Bruijn"

    Queremos a menor string binária que contém todas as $2^k$ strings de tamanho $k$ como substring (CSES *De Bruijn Sequence*). Crie um vértice para cada string de tamanho $k - 1$ e, para cada string $w$ de tamanho $k$, uma aresta do prefixo de $w$ para o seu sufixo. Todo vértice tem duas entradas e duas saídas, então há circuito euleriano; ele usa cada $w$ uma vez, e a sequência tem tamanho $2^k + k - 1$.

!!! cuidado "Cuidado"

    No grafo não dirigido, cada aresta aparece nas duas listas de adjacência: marque-a como usada pelo identificador, não pelo vértice. O ponteiro `pos[u]` garante que cada lista é percorrida uma vez só; sem ele, o algoritmo vira quadrático.

Quando não há circuito euleriano, o menor percurso que usa todas as arestas *pelo menos* uma vez é o problema do carteiro chinês ([Seção 9.8.2](../09-fluxo-e-emparelhamento/modelagem.md#carteiro)).

<!-- apostila:fim -->

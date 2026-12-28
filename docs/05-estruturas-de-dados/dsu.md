# Union-Find (DSU)

<!-- animacao:dsu antes:cod-dsu -->

<!-- apostila:inicio -->

**Problema.** Há $n$ cidades e, uma a uma, estradas são construídas. Depois de cada construção, quantas componentes conexas existem? E duas cidades dadas estão ligadas? Refazer uma busca no grafo a cada estrada custa $\bigO{n + m}$ por operação.

A estrutura **Union-Find**, ou **DSU** (*Disjoint Set Union*), mantém uma partição de $\{0, \ldots, n-1\}$ em conjuntos disjuntos com duas operações: *find*$(x)$, que devolve o representante do conjunto de $x$, e *unir*$(a, b)$, que junta os conjuntos de $a$ e $b$. Dois elementos estão no mesmo conjunto se e somente se têm o mesmo representante.

!!! ideia "Ideia principal"

    Cada conjunto é uma árvore em que cada elemento aponta para um pai; o representante é a raiz. Para unir, basta pendurar uma raiz na outra.

Sem cuidados, as árvores podem virar caminhos longos e *find* custa $\bigO{n}$. Duas otimizações resolvem isso:

-   **União por tamanho:** pendure sempre a árvore *menor* na maior. Um elemento só desce um nível quando o tamanho do seu conjunto pelo menos dobra, então a altura é $\bigO{\log n}$.

-   **Compressão de caminho:** ao fazer *find*$(x)$, faça todos os elementos do caminho apontarem diretamente para a raiz.

Com as duas, uma sequência de $m$ operações custa $\bigO{m \, \alpha(n)}$, em que $\alpha$ é a inversa da função de Ackermann, que não passa de 4 para qualquer $n$ imaginável: na prática, cada operação é constante.

<a id="cod-dsu" class="ancora"></a>

```cpp title="Código 5.2 · Union-Find com compressão de caminho e união por tamanho"
--8<-- "05-estruturas-de-dados/dsu.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\alpha(n)} \text{ amortizado por operação}$

**Memória:** $\bigO{n}$

</div>

!!! cuidado "Cuidado"

    A versão recursiva de `find` tem profundidade igual à altura da árvore, que é $\bigO{\log n}$ graças à união por tamanho. Sem a união por tamanho, a recursão pode chegar a profundidade $n$ e estourar a pilha.

**DSU com informações extras.** Como cada conjunto tem um representante, é fácil guardar dados do conjunto inteiro na raiz: tamanho (como em [Código 5.2](#cod-dsu)), soma, mínimo, número de arestas etc., combinando os dados das duas raízes em *unir*. Também é possível guardar informações *relativas* de cada elemento ao seu pai. Um exemplo importante é a **paridade**: com ela, o DSU responde se dois elementos estão “do mesmo lado” e detecta contradições em restrições como “$a$ e $b$ estão em lados opostos”, o que equivale a testar, enquanto as arestas chegam, se um grafo continua bipartido. Na compressão de caminho, a paridade de $x$ até a raiz é o XOR das paridades no caminho.

<a id="cod-dsu-paridade" class="ancora"></a>

```cpp title="Código 5.3 · DSU com paridade"
--8<-- "05-estruturas-de-dados/dsu-paridade.cpp"
```

!!! exemplo "Exemplo: Road Construction, CSES"

    São construídas $m$ estradas; depois de cada uma, imprima o número de componentes e o tamanho da maior. Com o DSU, `componentes` já é mantido em `unir`, e o maior tamanho só pode crescer, então basta atualizá-lo com `tamanho(a)` depois de cada união: $\bigO{m \, \alpha(n)}$ no total.

## DSU com rollback

Algumas técnicas precisam *desfazer* uniões: uma busca que tenta uma escolha e volta atrás, ou um processamento offline em que arestas existem só durante um intervalo de tempo. Com a compressão de caminho, desfazer é difícil (ela altera muitos ponteiros). Sem ela, cada união altera só o pai de uma raiz e o tamanho de outra: basta guardar essas mudanças numa pilha e, para voltar a um momento anterior, desempilhar e restaurar. A união por tamanho continua garantindo altura $\bigO{\log n}$, então *find* custa $\bigO{\log n}$.

<a id="cod-dsu-rollback" class="ancora"></a>

```cpp title="Código 5.4 · DSU com rollback"
--8<-- "05-estruturas-de-dados/dsu-rollback.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ por operação; desfazer } \bigO{1} \text{ por união}$

**Memória:** $\bigO{n}$

</div>

**Conectividade dinâmica offline.** Arestas são inseridas e removidas, e após cada evento queremos o número de componentes (CSES *Dynamic Connectivity*). O DSU não sabe remover, mas, conhecendo todos os eventos de antemão, sabemos o intervalo de tempo $[i, j]$ em que cada aresta existe. Construímos uma segment tree sobre os instantes $0, \ldots, q - 1$ e guardamos cada aresta nos $\bigO{\log q}$ nós que cobrem o seu intervalo ([Seção 5.5](segtree.md)). Uma DFS nessa árvore une as arestas do nó ao entrar e as desfaz ao sair; numa folha $t$, o DSU contém exatamente as arestas vivas no instante $t$. Como exercício, acrescente ao DSU com rollback a paridade do [Código 5.3](#cod-dsu-paridade) (sem compressão de caminho, a paridade até a raiz é o XOR ao subir): a mesma técnica passa a testar se o grafo continua bipartido após cada evento (CF *Bipartite Checking*).

<a id="cod-conectividade-offline" class="ancora"></a>

```cpp title="Código 5.5 · Conectividade dinâmica offline com DSU com rollback"
--8<-- "05-estruturas-de-dados/conectividade-offline.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + q) \log q \log n}$

**Memória:** $\bigO{n + q \log q}$

</div>

<!-- apostila:fim -->

## Exemplos e detalhes

### Simulação passo a passo

Considere seis cidades, inicialmente sem estradas.

Adicionaremos as seguintes conexões, nessa ordem:

```text
(1, 2)
(2, 3)
(4, 5)
(3, 5)
(2, 5)
(5, 6)
```

Vamos acompanhar os conjuntos existentes após cada operação.

| Operação | Conjuntos | Componentes | Maior tamanho |
|---|---|---:|---:|
| Inicial | {1}, {2}, {3}, {4}, {5}, {6} | 6 | 1 |
| unite(1, 2) | {1,2}, {3}, {4}, {5}, {6} | 5 | 2 |
| unite(2, 3) | {1,2,3}, {4}, {5}, {6} | 4 | 3 |
| unite(4, 5) | {1,2,3}, {4,5}, {6} | 3 | 3 |
| unite(3, 5) | {1,2,3,4,5}, {6} | 2 | 5 |
| unite(2, 5) | {1,2,3,4,5}, {6} | 2 | 5 |
| unite(5, 6) | {1,2,3,4,5,6} | 1 | 6 |

Observe dois detalhes importantes:

1. Ao executar `unite(3, 5)`, unimos conjuntos inteiros, e não apenas os elementos `3` e `5`.
2. A operação `unite(2, 5)` não altera os conjuntos, pois esses elementos já estão conectados.

Esse comportamento torna a DSU ideal para manter a conectividade de um grafo enquanto novas arestas são adicionadas.

### Remoções: processe de trás para frente

A DSU é especialmente eficiente para unir conjuntos, mas não oferece suporte direto à separação de conjuntos.

Em alguns problemas envolvendo remoção de arestas, podemos processar as operações em ordem inversa.

Assim, as remoções se tornam adições, permitindo utilizar a DSU normalmente.

Essa técnica é importante em problemas de conectividade offline.

### Quando não usar DSU

Apesar de eficiente, a DSU não resolve todos os problemas de conectividade.

A estrutura tradicional não é adequada quando precisamos:

- Remover arestas arbitrariamente e atualizar a conectividade online.
- Encontrar o menor caminho entre dois vértices.
- Recuperar o caminho entre dois elementos.
- Trabalhar diretamente com conectividade forte em grafos direcionados.

Nesses casos, outras estruturas e algoritmos podem ser necessários, como DFS, BFS, Dijkstra ou técnicas mais avançadas de conectividade dinâmica.

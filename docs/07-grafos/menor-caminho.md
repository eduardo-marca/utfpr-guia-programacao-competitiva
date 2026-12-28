# Caminhos mínimos

<!-- animacao:dijkstra antes:cod-dijkstra -->
<!-- animacao:bellman-ford antes:cod-bellman-ford -->

<!-- apostila:inicio -->

Num grafo ponderado, o **comprimento** de um caminho é a soma dos pesos das suas arestas, e $\mathit{dist}(s, v)$ é o menor comprimento de um caminho de $s$ a $v$. Todos os algoritmos abaixo se baseiam na **relaxação** de uma aresta $u \to v$ de peso $w$:

$$
\text{se } \mathit{dist}[u] + w < \mathit{dist}[v], \text{ então }
\mathit{dist}[v] \gets \mathit{dist}[u] + w.
$$

| Algoritmo | Pesos | Origens | Complexidade |
|---|---|---|---|
| BFS | todos iguais | uma (ou várias) | $\bigO{n + m}$ |
| BFS 0-1 | 0 ou 1 | uma | $\bigO{n + m}$ |
| Dijkstra | $\ge 0$ | uma | $\bigO{(n + m) \log n}$ |
| Bellman-Ford | quaisquer | uma | $\bigO{n m}$ |
| Floyd-Warshall | quaisquer | todas | $\bigO{n^3}$ |

## Dijkstra

!!! ideia "Ideia principal"

    Com pesos não negativos, o vértice ainda não “fechado” com a menor distância provisória já tem a distância definitiva: qualquer outro caminho até ele passaria por um vértice mais distante e só poderia ficar mais longo. Feche esse vértice, relaxe suas arestas e repita.

O algoritmo de Dijkstra mantém as distâncias provisórias numa `priority_queue` de mínimo com pares $\{\mathit{dist}, v\}$. Ao retirar o par $\{d, u\}$: se $d > \mathit{dist}[u]$, é uma entrada velha (o vértice já foi fechado com distância menor) e é ignorada; senão, relaxamos as arestas de $u$, inserindo os vizinhos melhorados na fila. Em vez de diminuir a chave de um elemento da fila, inserimos uma cópia nova: a fila pode ter até $m$ elementos, o que dá $\bigO{m \log m} = \bigO{m \log n}$.

!!! teorema "Teorema 7.3"

    Com pesos não negativos, quando $u$ é retirado da fila com $d = \mathit{dist}[u]$, vale $\mathit{dist}[u] = \mathit{dist}(s, u)$.

??? prova "Demonstração"

    Suponha o contrário e tome o primeiro $u$ retirado com valor errado. Num caminho mínimo de $s$ a $u$, seja $y$ o primeiro vértice ainda não fechado e $x$ o seu antecessor (já fechado, com distância correta). Ao fechar $x$, a aresta $x \to y$ foi relaxada, então $\mathit{dist}[y] = \mathit{dist}(s, y) \le \mathit{dist}(s, u) < \mathit{dist}[u]$, onde a primeira desigualdade usa que os pesos são não negativos. Então $y$ teria saído da fila antes de $u$, uma contradição.

<a id="cod-dijkstra" class="ancora"></a>

```cpp title="Código 7.8 · Dijkstra com reconstrução do caminho"
--8<-- "07-grafos/dijkstra.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + m) \log n}$

**Memória:** $\bigO{n + m}$

</div>

!!! exemplo "Exemplo: Dijkstra no grafo da [Figura 7.1](conceitos.md#fig-exemplo), a partir de 0"

    Fecha 0 ($d = 0$): $\mathit{dist}[1] = 4$, $\mathit{dist}[2] = 1$. Fecha 2 ($d = 1$): $\mathit{dist}[1] = \min(4, 1 + 2) = 3$, $\mathit{dist}[3] = 9$. Fecha 1 ($d = 3$): $\mathit{dist}[3] = \min(9, 3 + 5) = 8$. Fecha 3 ($d = 8$): $\mathit{dist}[4] = 11$. A entrada $\{4, 1\}$ e a $\{9, 3\}$ são velhas e ignoradas. O caminho até 4 é $0 \to 2 \to 1 \to 3 \to 4$.

<figure class="figura" markdown="span" id="fig-dijkstra">
![Resultado do exemplo: distâncias a partir de 0 e, em traço grosso, a árvore de caminhos mínimos. A aresta direta 0–1 (peso 4) perde para o caminho por 2 (peso 1 + 2 = 3).](../assets/figuras/07-grafos/dijkstra.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 7.4.</strong> Resultado do exemplo: distâncias a partir de 0 e, em traço grosso, a árvore de caminhos mínimos. A aresta direta $0$–$1$ (peso 4) perde para o caminho por 2 (peso $1 + 2 = 3$).</figcaption>
</figure>

!!! cuidado "Cuidado"

    -   Dijkstra **não funciona com pesos negativos**, mesmo sem ciclos negativos: um vértice pode ser fechado cedo demais.

    -   Esquecer o teste `if (d > dist[u]) continue;` mantém a resposta correta, mas pode deixar o algoritmo quadrático.

    -   Use `long long` nas distâncias: $10^5$ arestas de peso $10^9$ estouram o `int`.

    -   A `priority_queue` padrão é de *máximo*; use `greater<>` (ou guarde distâncias negativas).

**Variações.**

-   **Grafo em camadas** : se o problema tem um estado extra pequeno (“já usei o cupom?”, “quantas trocas fiz?”, “estou a pé ou de carro?”), os vértices do novo grafo são pares (vértice, estado). Com um cupom que divide o preço de uma aresta por 2 (CSES *Flight Discount*), há duas camadas e uma aresta extra da camada 0 para a 1 com metade do peso.

-   **$k$ menores caminhos**: deixe cada vértice sair da fila até $k$ vezes; a $j$-ésima vez em que $t$ sai dá o $j$-ésimo menor comprimento (CSES *Flight Routes*).

-   **Contar caminhos mínimos**, ou o mínimo de arestas entre eles: ao fechar $u$, propague as contagens aos vizinhos com $\mathit{dist}[u] + w = \mathit{dist}[v]$, como numa DP em DAG (CSES *Investigation*).

-   **Distâncias até $t$** a partir de todos os vértices: rode Dijkstra a partir de $t$ no grafo com as arestas invertidas.

<a id="cod-dijkstra-variacoes" class="ancora"></a>

```cpp title="Código 7.9 · Variações de Dijkstra: k menores caminhos e grafo em camadas"
--8<-- "07-grafos/dijkstra-variacoes.cpp"
```

**Dois rótulos por vértice.**

Há várias origens, cada uma com um *rótulo* (uma cor, um dono), e cada vértice quer a origem mais próxima com rótulo *diferente do seu*. O Dijkstra com várias origens só dá a mais próxima de todas, que pode ser justamente a proibida.

!!! ideia "Ideia principal"

    Guarde em cada vértice as duas menores distâncias *com rótulos diferentes*. Se a melhor tem o rótulo proibido, a segunda serve.

Cada item da fila leva a distância, o vértice e o rótulo da origem. Ao sair da fila, ele é aceito se for o primeiro do vértice, ou o segundo e com rótulo diferente do primeiro; os outros são descartados. O descarte é seguro: se dois rótulos já chegaram a $u$ com distâncias menores ou iguais, em qualquer vértice adiante de $u$ esses dois também chegam antes do terceiro. Cada vértice é aceito no máximo duas vezes, e a complexidade continua a de Dijkstra.

Uma aplicação menos óbvia são os **desvios**: para cada vizinho $v$ de $s$, o menor caminho de $s$ a $v$ que não usa a aresta direta. Use como rótulo o *primeiro vizinho* do caminho, e peça em $v$ o melhor rótulo diferente de $v$. Nesse caso, $s$ precisa ficar proibido depois da partida: um caminho que voltasse a $s$ poderia usar a aresta $s$–$v$ com o rótulo de outro vizinho.

<a id="cod-dijkstra-dois-rotulos" class="ancora"></a>

```cpp title="Código 7.10 · Dijkstra com dois rótulos por vértice; desvios"
--8<-- "07-grafos/dijkstra-dois-rotulos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + m) \log n}$

**Memória:** $\bigO{n + m}$

</div>

## Bellman-Ford

Com pesos negativos, Dijkstra falha, e pode nem existir resposta: se um ciclo de peso total negativo é alcançável, podemos dar voltas nele e diminuir o comprimento indefinidamente. O algoritmo de Bellman-Ford simplesmente relaxa *todas* as arestas, $n - 1$ vezes.

!!! teorema "Teorema 7.4"

    Sem ciclos negativos alcançáveis de $s$, após $k$ rodadas de relaxação de todas as arestas, $\mathit{dist}[v]$ é no máximo o comprimento do menor caminho de $s$ a $v$ com até $k$ arestas. Como um caminho mínimo simples tem no máximo $n - 1$ arestas, $n - 1$ rodadas bastam.

Se, depois das $n - 1$ rodadas, alguma aresta ainda puder ser relaxada, existe um ciclo negativo. O [Código 7.11](#cod-bellman-ford) faz mais $n$ rodadas marcando como $-\infty$ todo vértice que ainda melhora ou que é alcançável de um vértice $-\infty$: são exatamente os vértices cuja distância não é definida. A segunda função encontra um ciclo negativo qualquer: começando com todas as distâncias 0 (como se houvesse uma origem ligada a todos), o último vértice relaxado na $n$-ésima rodada é alcançável a partir de um ciclo negativo; voltando $n$ vezes pelo vetor de pais, caímos dentro do ciclo.

<a id="cod-bellman-ford" class="ancora"></a>

```cpp title="Código 7.11 · Bellman-Ford e detecção de ciclo negativo"
--8<-- "07-grafos/bellman-ford.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n m}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Em CSES *High Score* (maior caminho), troque os sinais dos pesos e procure o menor caminho: a resposta é $-1$ se $n$ for $-\infty$. Atenção: um ciclo negativo que não alcança o destino não importa.

## Floyd-Warshall

Para as distâncias entre *todos* os pares com $n$ pequeno ($n \le 500$, aproximadamente), seja $d_k[i][j]$ o menor caminho de $i$ a $j$ que usa como vértices intermediários apenas $0, \ldots, k - 1$. Ou o caminho não passa por $k$, ou passa uma vez:

$$
d_{k+1}[i][j] = \min\big(d_k[i][j],\ d_k[i][k] + d_k[k][j]\big).
$$

A camada $k$ pode ser atualizada sobre a mesma matriz, o que dá três laços aninhados com $k$ **por fora**. No fim, $d[i][i] < 0$ indica que $i$ está num ciclo negativo.

<a id="cod-floyd" class="ancora"></a>

```cpp title="Código 7.12 · Floyd-Warshall com reconstrução de caminhos"
--8<-- "07-grafos/floyd-warshall.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^3}$

**Memória:** $\bigO{n^2}$

</div>

!!! cuidado "Cuidado"

    O laço de $k$ precisa ser o mais externo. Antes de somar, teste se as parcelas são finitas, para não somar $\infty + \infty$ (estouro) nem $\infty + (\text{negativo})$ (falsa melhora). Com ciclos negativos, os valores podem decrescer exponencialmente; por isso o código limita em $-\infty$.

!!! dica "Dica"

    O mesmo laço calcula o **fecho transitivo** (“$j$ é alcançável de $i$?”) com `||` e `&&` no lugar de $\min$ e $+$; com `bitset` ([Seção 2.7](../02-cpp-e-stl/bits.md)), em $\bigO{n^3 / 64}$.

<!-- apostila:fim -->

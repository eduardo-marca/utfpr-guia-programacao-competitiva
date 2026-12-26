# Sequências notáveis

<!-- apostila:inicio -->

## Números de Catalan

$1, 1, 2, 5, 14, 42, 132, \ldots$ O número de Catalan $C_n$ conta, entre muitas outras coisas:

-   sequências de $n$ pares de parênteses bem formadas (CSES *Bracket Sequences I*);

-   árvores binárias com $n$ nós;

-   triangulações de um polígono convexo com $n + 2$ lados;

-   caminhos em grade de $(0, 0)$ a $(n, n)$, com passos para a direita e para cima, que não passam acima da diagonal.

Fixando o par de parênteses que fecha o primeiro: $(A)B$, em que $A$ tem $i$ pares e $B$ tem $n - 1 - i$, obtemos a recorrência $C_{n} = \sum_{i=0}^{n-1} C_i C_{n-1-i}$, com $C_0 = 1$.

!!! teorema "Teorema 11.3"

    $C_n = \binom{2n}{n} - \binom{2n}{n+1} = \frac{1}{n+1}\binom{2n}{n}$.

??? prova "Prova (princípio da reflexão)"

    Há $\binom{2n}{n}$ caminhos de $(0,0)$ a $(n,n)$. Num caminho *ruim*, que passa acima da diagonal, refletimos em relação à reta $y = x + 1$ o trecho a partir do primeiro ponto acima da diagonal. O caminho passa a terminar em $(n - 1, n + 1)$, e essa reflexão é uma bijeção entre os ruins e *todos* os caminhos até $(n-1, n+1)$, que são $\binom{2n}{n+1}$.

<figure class="figura" markdown="span" id="fig-reflexao">
![Princípio da reflexão com n = 3. O caminho contínuo é ruim: passa acima da diagonal. Refletindo o trecho depois do primeiro ponto ruim (tracejado), ele termina em (n - 1, n + 1) = (2, 4).](../assets/figuras/11-combinatoria-e-probabilidade/reflexao.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 11.1.</strong> Princípio da reflexão com $n = 3$. O caminho contínuo é ruim: passa acima da diagonal. Refletindo o trecho depois do primeiro ponto ruim (tracejado), ele termina em $(n - 1, n + 1) = (2, 4)$.</figcaption>
</figure>

A mesma reflexão conta sequências de parênteses com um prefixo já fixado (CSES *Bracket Sequences II*) e caminhos que não cruzam uma reta qualquer paralela à diagonal. Com os fatoriais do [Código 11.2](binomiais.md#cod-binomial), cada $C_n$ sai em $\bigO{1}$.

## Números de Stirling e de Bell

-   **Stirling de segunda espécie** $S(n, k)$: modos de particionar $n$ elementos em $k$ blocos não vazios (sem ordem entre os blocos). O elemento $n$ fica sozinho num bloco novo, ou entra num dos $k$ blocos de uma partição dos outros: $S(n, k) = k\,S(n-1, k) + S(n-1, k-1)$.

-   **Stirling de primeira espécie** (sem sinal) $s(n, k)$: permutações de $n$ elementos com exatamente $k$ ciclos. O elemento $n$ forma um ciclo sozinho, ou é inserido depois de um dos $n - 1$ outros, num ciclo existente: $s(n, k) = (n-1)\,s(n-1, k) + s(n-1, k-1)$.

-   **Bell** $B_n = \sum_k S(n, k)$: total de partições de um conjunto de $n$ elementos ($1, 1, 2, 5, 15, 52, \ldots$). O *triângulo de Bell* calcula todos até $n$ em $\bigO{n^2}$ só com somas.

<a id="cod-sequencias" class="ancora"></a>

```cpp title="Código 11.5 · Catalan, Stirling (1ª e 2ª espécies) e Bell"
--8<-- "11-combinatoria-e-probabilidade/sequencias.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2}$

**Memória:** $\bigO{n^2}$

</div>

!!! nota "Observação"

    Os números de Fibonacci ($F_{n} = F_{n-1} + F_{n-2}$) contam, por exemplo, as formas de cobrir uma faixa $1 \times n$ com peças de tamanho 1 e 2. Para $n$ até $10^{18}$, eles saem por exponenciação de matrizes ([Seção 12.1](../12-matrizes-e-polinomios/matrizes.md)).

!!! dica "Dica"

    Quando uma sequência de contagem desconhecida aparece, calcule os primeiros termos por força bruta e procure-os na memória: 1, 2, 5, 14 é Catalan; 1, 2, 5, 15, 52 é Bell. (Na prova não há internet para consultar a OEIS.)

## Fórmula de Cayley

Quantas árvores diferentes existem com os vértices $1, 2, \ldots, n$ (**árvores rotuladas**)? Para $n = 3$ são 3 (qualquer vértice pode ser o do meio), e em geral a resposta é a **fórmula de Cayley**:

$$
n^{n-2}.
$$

A prova clássica é uma bijeção com as sequências de $n - 2$ rótulos, o **código de Prüfer**. Para obter o código de uma árvore, repita $n - 2$ vezes: remova a folha de menor rótulo e anote o vizinho dela. Sobram dois vértices ligados por uma aresta.

Para voltar da sequência à árvore, note que cada vértice aparece no código exatamente $\text{grau} - 1$ vezes: ele é anotado uma vez para cada vizinho removido antes dele. A sequência dá, então, todos os graus. A menor folha é o menor vértice de grau 1, ligado ao primeiro valor do código; descontamos essa aresta dos graus e repetimos com o resto. Como toda sequência de $n - 2$ rótulos produz uma única árvore, há $n^{n-2}$ árvores.

!!! exemplo "Exemplo: Código de uma árvore"

    Com vértices de 0 a 5 e arestas $0$–$3$, $1$–$3$, $2$–$3$, $3$–$4$ e $4$–$5$: saem as folhas 0, 1 e 2, anotando 3 a cada vez; agora 3 é folha, sai e anota 4. O código é $[3, 3, 3, 4]$. O vértice 3 tem grau 4 e aparece 3 vezes.

Um ponteiro que só avança encontra as folhas em $\bigO{n}$ no total: se a remoção cria uma folha menor que o ponteiro, ela é a próxima a sair; se cria uma maior, o ponteiro chegará nela.

<a id="cod-prufer" class="ancora"></a>

```cpp title="Código 11.6 · Código de Prüfer: da árvore à sequência e de volta"
--8<-- "11-combinatoria-e-probabilidade/prufer.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Para testar soluções de problemas em árvores, sorteie $n - 2$ valores e use `arvore_de`: todas as árvores rotuladas saem com a mesma probabilidade. Sortear um pai menor para cada vértice é mais simples, mas gera quase só árvores rasas.

Da contagem dos graus no código sai a primeira destas variações úteis:

-   árvores com graus $d_1, \ldots, d_n$ prescritos (com $\sum d_i = 2n - 2$): $\dfrac{(n-2)!}{\prod_i (d_i - 1)!}$;

-   florestas com $k$ árvores em que os vértices $1, \ldots, k$ ficam em árvores diferentes: $k\,n^{n-k-1}$.

Para contar as árvores geradoras de um grafo qualquer (não completo), use o teorema de Kirchhoff ([Seção 12.3](../12-matrizes-e-polinomios/kirchhoff.md)), que dá $n^{n-2}$ no grafo completo.

<!-- apostila:fim -->

## Exemplos e detalhes

### Outras interpretações dos números de Catalan

`C_n` também conta:

- árvores binárias enraizadas com `n` nós internos;
- formas de triangular um polígono com `n+2` lados;
- caminhos de `(0,0)` a `(n,n)` que nunca passam acima da diagonal;
- maneiras de empilhar corretamente operações de push e pop.

Reconhecer uma dessas estruturas pode transformar um problema de DP em uma fórmula binomial, ou o contrário.

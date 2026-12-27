# Modelagem com fluxo

<!-- apostila:inicio -->

Algumas construções aparecem em quase todo problema de fluxo:

-   **Várias fontes ou sorvedouros:** crie uma superfonte ligada a todas as fontes (e um supersorvedouro), com capacidade igual à oferta (ou demanda) de cada uma.

-   **Capacidade em vértices:** divisão de vértices ([Seção 9.4](corte-minimo.md)).

-   **Arestas não dirigidas:** duas arestas dirigidas com a mesma capacidade.

-   **Designação com limites:** trabalhador $i$ faz até $a_i$ tarefas e cada tarefa precisa de $b_j$ trabalhadores: $s \to i$ com capacidade $a_i$, $j \to t$ com $b_j$ e $i \to j$ com 1 quando $i$ pode fazer $j$. Todas as tarefas são atendidas se e somente se o fluxo é $\sum b_j$.

-   **Busca binária na resposta:** “qual o menor tempo $T$ tal que…?” vira uma sequência de testes de fluxo, cada um com a rede montada para $T$ ([Seção 3.6](../03-tecnicas-fundamentais/busca-binaria.md)).

-   **Tempo:** quando algo acontece em instantes $0, 1, \ldots, T$, crie uma cópia de cada vértice por instante (rede expandida no tempo).

!!! cuidado "Cuidado"

    Antes de modelar, estime o tamanho da rede: divisão de vértices dobra $V$, e a rede expandida no tempo multiplica $V$ e $E$ por $T$.

## Fluxo com demandas

**Problema.** Cada aresta $u \to v$ exige um fluxo entre $\ell$ e $h$ (um *limite inferior*, além da capacidade). Existe um fluxo viável? Qual o maior (ou o menor) fluxo de $s$ a $t$ que respeita os limites? Sem fonte e sorvedouro (conservação em *todos* os vértices), o problema é o da **circulação** viável.

!!! ideia "Ideia principal"

    Envie à força $\ell$ unidades em cada aresta e fique só com a folga $h - \ell$ como capacidade. Isso deixa os vértices desequilibrados: $v$ recebeu $\ell$ a mais e $u$ enviou $\ell$ a mais. Corrija os desequilíbrios com uma nova fonte $S'$ que dá a cada vértice o que ele precisa enviar e um novo sorvedouro $T'$ que recebe o que cada vértice tem sobrando. Há solução se e somente se o fluxo máximo de $S'$ a $T'$ satura todas as arestas de $S'$.

Seja $\mathit{exc}(v)$ a soma dos $\ell$ que entram em $v$ menos a dos que saem. Para $\mathit{exc}(v) > 0$, criamos $S' \to v$ com capacidade $\mathit{exc}(v)$; para $\mathit{exc}(v) < 0$, $v \to T'$ com $-\mathit{exc}(v)$. Um fluxo de $S'$ a $T'$ que satura essas arestas, somado aos $\ell$ forçados, conserva o fluxo em todo vértice: é uma circulação viável, e vice-versa.

Com fonte e sorvedouro, acrescente uma aresta $t \to s$ de capacidade infinita: o fluxo que volta por ela é o fluxo de $s$ a $t$, e o problema vira uma circulação. Para obter o *maior* fluxo, retire a aresta $t \to s$ e aumente com um fluxo máximo de $s$ a $t$ no residual; para o *menor*, devolva o que der com um fluxo máximo de $t$ a $s$.

<a id="cod-demandas" class="ancora"></a>

```cpp title="Código 9.10 · Fluxo com demandas (limites inferiores)"
--8<-- "09-fluxo-e-emparelhamento/demandas.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\text{a de um fluxo máximo (Dinic)}$

**Memória:** $\bigO{V + E}$

</div>

!!! exemplo "Exemplo: Cada linha e coluna com quantidade mínima"

    Numa grade, cada célula livre pode receber um objeto; cada linha $i$ precisa ter entre $p_i$ e $q_i$ objetos e cada coluna $j$, entre $r_j$ e $s_j$. Arestas $s \to \text{linha}_i$ com limites $[p_i, q_i]$, $\text{linha}_i \to \text{coluna}_j$ com $[0, 1]$ para cada célula livre e $\text{coluna}_j \to t$ com $[r_j, s_j]$: um fluxo viável é uma distribuição válida, e o menor fluxo usa o menor número de objetos.

## O problema do carteiro chinês { #carteiro }

**Problema.** Um carteiro sai do correio, precisa passar por *todas as ruas* pelo menos uma vez e volta ao correio. Qual é o menor percurso? Se o grafo tem um circuito euleriano ([Seção 7.10](../07-grafos/euler.md)), a resposta é a soma dos pesos. Senão, algumas ruas serão repetidas.

!!! ideia "Ideia principal"

    Repetir uma rua é acrescentar uma *cópia* da aresta. O percurso existe exatamente quando o grafo com as cópias é euleriano: escolha as cópias mais baratas que consertam os graus.

**Grafo dirigido: fluxo de custo mínimo.** Num circuito euleriano dirigido, cada vértice tem tantas chegadas quanto saídas. Seja $\mathit{sobra}[v]$ o número de chegadas menos o de saídas. Quem tem sobra positiva precisa sair mais vezes; quem tem negativa, chegar mais vezes. Uma cópia de $u \to v$ leva uma unidade de sobra de $u$ para $v$ e custa o peso da aresta. É um transporte:

-   da fonte a cada $v$ com sobra positiva, capacidade $\mathit{sobra}[v]$ e custo $0$;

-   de cada $v$ com sobra negativa ao sumidouro, capacidade $-\mathit{sobra}[v]$ e custo $0$;

-   cada aresta do grafo, com capacidade grande e o seu peso como custo.

A resposta é a soma dos pesos mais o custo mínimo do fluxo que escoa todas as sobras. O percurso existe se e somente se os vértices que têm aresta formam uma só componente fortemente conexa. Por exemplo, com duas arestas $0 \to 1$ de peso $1$ e uma $1 \to 0$ de peso $5$, o vértice $1$ tem sobra $1$: a volta é repetida, e o total é $7 + 5 = 12$.

**Grafo não dirigido: emparelhamento dos ímpares.** Agora a condição é que todo grau seja par. Os vértices de grau ímpar são sempre em número par, e as cópias formam caminhos que os ligam *dois a dois*. Calcule as distâncias entre eles e ache o emparelhamento perfeito de menor custo. O grafo não é bipartido, então o húngaro não serve; com até uns 20 ímpares, uma DP em máscaras resolve ([Seção 6.5](../06-programacao-dinamica/bitmask.md)): o menor ímpar ainda sem par escolhe o seu parceiro.

<figure class="figura" markdown="span" id="fig-carteiro">
![Os vértices 0 e 2 têm grau ímpar. O menor caminho entre eles passa por 3 e custa 5 (traço grosso), menos que a diagonal. Repetindo essas duas arestas, o percurso custa 17 + 5 = 22.](../assets/figuras/09-fluxo-e-emparelhamento/carteiro.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 9.3.</strong> Os vértices 0 e 2 têm grau ímpar. O menor caminho entre eles passa por 3 e custa $5$ (traço grosso), menos que a diagonal. Repetindo essas duas arestas, o percurso custa $17 + 5 = 22$.</figcaption>
</figure>

<a id="cod-carteiro" class="ancora"></a>

```cpp title="Código 9.11 · Carteiro chinês: grafo dirigido e não dirigido"
--8<-- "09-fluxo-e-emparelhamento/carteiro.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{m \cdot m \log n} \text{ (dirigido)}, \bigO{n^3 + 2^k k} \text{ (não dirigido, } k \text{ ímpares)}$

**Memória:** $\bigO{n + m}; \bigO{n^2 + 2^k}$

</div>

!!! dica "Dica"

    -   Para o percurso em si, acrescente as cópias ao grafo e rode o algoritmo de Hierholzer ([Código 7.20](../07-grafos/euler.md#cod-euler)).

    -   **Sem voltar ao início** (dirigido, começando em $s$ e terminando onde quiser): conte uma chegada extra em $s$ e deixe uma unidade de qualquer vértice ir de graça ao sumidouro. É o ABC 486 G, em que não é preciso conexidade forte, só que $s$ alcance tudo.

!!! cuidado "Cuidado"

    Com ruas de mão única *e* de mão dupla no mesmo grafo, o problema é NP-difícil. Se isso aparecer, procure uma restrição do enunciado que o simplifique.

<!-- apostila:fim -->

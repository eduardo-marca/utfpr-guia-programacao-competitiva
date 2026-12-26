# Algoritmos aleatorizados

<!-- apostila:inicio -->

**Gerando números aleatórios.** `rand()` tem período curto e, em alguns compiladores, só gera valores até $32767$. Use o `mt19937_64` (Mersenne Twister de 64 bits) com uma semente que muda a cada execução (o relógio): uma semente fixa pode ser explorada por testes feitos sob medida (*hacks*). Para um inteiro uniforme em $[l, r]$, use `uniform_int_distribution`; `rng() % m` tem um viés pequeno, irrelevante na prática quando $m$ é pequeno perto de $2^{64}$. Para embaralhar, `shuffle(all(v), rng)`.

Há dois tipos de algoritmo aleatorizado:

-   **Las Vegas**: a resposta é sempre correta; o *tempo* é que é aleatório (por exemplo, o quickselect a seguir, ou embaralhar a entrada antes de inserir numa árvore de busca).

-   **Monte Carlo**: o tempo é garantido, mas a resposta pode estar errada com uma probabilidade pequena, controlada pelo número de repetições (hashing, Miller-Rabin com bases aleatórias, Freivalds).

## Quickselect

Para achar o $k$-ésimo menor elemento, particione em torno de um pivô aleatório (menores, iguais, maiores) e continue só na parte que contém a posição $k$. Com pivô aleatório, a parte restante tem no máximo $\frac34$ do tamanho atual com probabilidade pelo menos $\frac12$ (o pivô cai entre o primeiro e o terceiro quartis); então o tamanho cai geometricamente e o tempo esperado é $\bigO{n}$. Na STL, `nth_element` faz o mesmo.

<a id="cod-aleatorio" class="ancora"></a>

```cpp title="Código 16.6 · Gerador aleatório e quickselect"
--8<-- "16-topicos-adicionais/aleatorio.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ esperado}$

**Memória:** $\bigO{1}$

</div>

## Hashing aleatório de conjuntos

**Problema.** Muitas consultas: “$a[l_1..r_1]$ é uma permutação de $a[l_2..r_2]$?”, ou “$a[l..r]$ é uma permutação de $1, 2, \ldots, r - l + 1$?”.

!!! ideia "Ideia principal"

    Associe a cada valor um número aleatório de 64 bits e represente um multiconjunto pela soma dos números dos seus elementos. Somas são comutativas (a ordem não importa) e saem de somas de prefixos em $\bigO{1}$.

Se os multiconjuntos são diferentes, a diferença das somas é uma combinação não nula de números aleatórios independentes, que vale zero (mod $2^{64}$) com probabilidade cerca de $2^{-64}$. É o mesmo raciocínio do hashing de strings ([Seção 14.2](../14-strings/hashing.md)), com números aleatórios no lugar das potências da base. Trocando a soma pelo XOR, testamos paridades (próxima subseção).

<a id="cod-hash-multiconjunto" class="ancora"></a>

```cpp title="Código 16.7 · Hash aleatório de multiconjuntos"
--8<-- "16-topicos-adicionais/hash-multiconjunto.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n} \text{ pré-cálculo}, \bigO{1} \text{ por consulta}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Subpermutações"

    Para saber se $a[l..r]$ é uma permutação de $1, \ldots, k$, com $k = r - l + 1$, compare o hash do trecho com o de $\{1, \ldots, k\}$, que é uma soma de prefixos dos números aleatórios dos valores $1, 2, \ldots$ (CF *The Number of Subpermutations*).

## XOR hashing

**Problema.** Quantos subvetores de $a$ têm todos os valores aparecendo um número *par* de vezes? E, num grafo conexo, quantos pares de arestas desconectam o grafo quando removidos juntos?

!!! ideia "Ideia principal"

    Dê a cada valor um número aleatório de 64 bits e represente um trecho pelo XOR dos números dos seus elementos. Como $x \oplus x = 0$, quem aparece um número par de vezes some, e o XOR de um trecho é o XOR de dois prefixos. Logo $a[l..r]$ tem todas as contagens pares se e somente se (com alta probabilidade) os XORs de prefixo em $l - 1$ e em $r$ são iguais: basta contar pares de prefixos iguais.

Para um trecho cujas paridades não são todas pares, o XOR é o de um conjunto não vazio de números aleatórios independentes, que vale zero com probabilidade $2^{-64}$. Com $n = 10^6$ há cerca de $5 \cdot 10^{11}$ pares de prefixos, e a chance de alguma colisão ainda é menor que $10^{-7}$.

**Em grafos.** Fixe uma árvore geradora (a da BFS serve). Cada aresta fora da árvore recebe um número aleatório, e cada aresta da árvore recebe o XOR dos números das arestas de fora cujo ciclo fundamental (a aresta mais o caminho na árvore) passa por ela. Uma aresta $(u, v)$ de fora passa pela aresta da árvore que liga $w$ ao seu pai se e somente se exatamente uma das pontas está na subárvore de $w$; então esse rótulo é o XOR, na subárvore de $w$, dos números das arestas de fora que tocam cada vértice, e uma passada de baixo para cima calcula todos.

!!! teorema "Lema 16.1"

    Num grafo conexo, um conjunto de arestas $C$ é um corte (o conjunto das arestas entre $S$ e $V \setminus S$, para algum $S$) se e somente se todo ciclo usa um número par de arestas de $C$. Com os rótulos acima, isso equivale (com alta probabilidade) a o XOR dos rótulos de $C$ ser zero.

Em particular, $e$ é ponte se e somente se o seu rótulo é zero, e duas arestas $e \ne f$ que não são pontes desconectam o grafo juntas se e somente se têm o mesmo rótulo.

<a id="cod-xor-hash" class="ancora"></a>

```cpp title="Código 16.8 · XOR hashing: subvetores com contagens pares e cortes em grafos"
--8<-- "16-topicos-adicionais/xor-hash.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n} \text{ (subvetores)}, \bigO{n + m} \text{ (rótulos)}$

**Memória:** $\bigO{n + m}$

</div>

!!! exemplo "Exemplo: Pares de arestas que desconectam"

    Com $m$ arestas, das quais $b$ são pontes, os pares que contêm uma ponte são $b(m - 1) - \binom{b}{2}$. Some $\binom{c}{2}$ para cada grupo de $c$ arestas com o mesmo rótulo não nulo. Num ciclo simples, todas as arestas têm o mesmo rótulo, e qualquer par desconecta.

!!! cuidado "Cuidado"

    O XOR só enxerga *paridades*: para comparar multiconjuntos, use a soma ([Código 16.7](#cod-hash-multiconjunto)). Use sempre números de 64 bits e semente do relógio ([Código 16.6](#cod-aleatorio)); com 32 bits, $10^6$ prefixos já colidem com boa probabilidade (paradoxo do aniversário).

## Verificação de Freivalds

Verificar se $AB = C$ multiplicando custa $\bigO{n^3}$. Sorteie um vetor $x$ com entradas 0 ou 1 e compare $A(Bx)$ com $Cx$: são três produtos matriz-vetor, $\bigO{n^2}$. Se $AB \ne C$, a matriz $D = AB - C$ tem uma linha $i$ não nula, com $D_{ij} \neq 0$; fixadas as outras coordenadas de $x$, no máximo um dos dois valores de $x_j$ anula $(Dx)_i$. Então cada rodada detecta o erro com probabilidade $\ge \frac12$, e $k$ rodadas erram com probabilidade $\le 2^{-k}$.

<a id="cod-freivalds" class="ancora"></a>

```cpp title="Código 16.9 · Verificação de produto de matrizes (Freivalds)"
--8<-- "16-topicos-adicionais/freivalds.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{k n^2}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Elemento frequente por amostragem"

    “Existe um valor que aparece em pelo menos metade de $a[l..r]$?” Sorteie $25$ posições do intervalo e, para cada valor sorteado, conte suas ocorrências no intervalo por busca binária na lista de posições daquele valor. Se o valor existe, cada sorteio o encontra com probabilidade $\ge \frac12$, e a chance de errar é $\le 2^{-25}$ (CF *Cut and Stick*).

!!! dica "Dica"

    Outras ideias aleatorizadas que já apareceram no guia: hashing de strings com base aleatória ([Seção 14.2](../14-strings/hashing.md)), hash resistente para `unordered_map` ([Código 2.7](../02-cpp-e-stl/associativos.md#cod-hash-seguro)) e o gerador de testes do stress testing ([Código A.5](../a-ambiente-de-prova/stress.md#cod-stress-sh)).

<!-- apostila:fim -->

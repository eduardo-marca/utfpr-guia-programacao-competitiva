# Problemas clássicos

<!-- animacao:lis antes:cod-lis -->

<!-- apostila:inicio -->

## Troco

Na [Seção 4.4](../04-paradigmas/gulosos.md) vimos que o algoritmo guloso nem sempre dá o menor número de moedas. Com moedas $c_1, \ldots, c_n$ ilimitadas, seja $\mathit{dp}[v]$ o menor número de moedas que somam $v$. A última moeda usada é alguma $c_i \le v$, e o restante é um troco ótimo para $v - c_i$:

$$
\mathit{dp}[0] = 0, \qquad
\mathit{dp}[v] = 1 + \min_{c_i \le v} \mathit{dp}[v - c_i].
$$

Com moedas $\{1, 3, 4\}$ e $v = 6$, obtemos $\mathit{dp}[6] = 2$ ($3+3$).

A mesma estrutura conta soluções, trocando $\min$ por soma, mas é preciso cuidado com o que se conta:

-   **Sequências** (a ordem importa, $2+3$ e $3+2$ são diferentes): para cada valor $v$, some as formas para todas as últimas moedas possíveis. O laço externo é sobre $v$.

-   **Multiconjuntos** (a ordem não importa): processe as moedas uma de cada vez, no laço *externo*. Assim cada combinação é construída em uma ordem fixa (primeiro as moedas do tipo 1, depois as do tipo 2…) e contada uma única vez.

<a id="cod-troco" class="ancora"></a>

```cpp title="Código 6.2 · Troco: menor número de moedas, sequências e combinações"
--8<-- "06-programacao-dinamica/troco.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \cdot x}$

**Memória:** $\bigO{x}$

</div>

!!! exemplo "Exemplo: Moedas $\{2, 3, 5\}$ e valor 9"

    O menor troco usa 3 moedas ($2+2+5$ ou $3+3+3$). Há 8 sequências ($2{+}2{+}5$ em 3 ordens, $2{+}2{+}2{+}3$ em 4 ordens, e $3{+}3{+}3$) e 3 combinações.

## Maior subsequência crescente (LIS)

Uma **subsequência** é obtida apagando elementos, sem mudar a ordem dos restantes. A **LIS** (*Longest Increasing Subsequence*) é a maior subsequência estritamente crescente: em $[3, 1, 4, 1, 5, 9, 2, 6]$, uma LIS é $[1, 4, 5, 9]$, de tamanho 4.

**Solução $\bigO{n^2}$.** Seja $\mathit{dp}[i]$ o tamanho da maior subsequência crescente que *termina* em $i$. Ela é $a[i]$ sozinho ou estende a melhor que termina em algum $j < i$ com $a[j] < a[i]$: $\mathit{dp}[i] = 1 + \max\{\mathit{dp}[j] : j < i,\ a[j] < a[i]\}$.

**Solução $\bigO{n \log n}$.** Mantenha $\mathit{fim}[k]$: o *menor* valor com que pode terminar uma subsequência crescente de tamanho $k + 1$ entre os elementos já vistos. Terminar com um valor menor é sempre melhor (deixa mais espaço para crescer), e o vetor $\mathit{fim}$ é estritamente crescente. Ao processar $a[i]$, encontre com busca binária a primeira posição $k$ com $\mathit{fim}[k] \ge a[i]$: $a[i]$ estende uma subsequência de tamanho $k$, e então $\mathit{fim}[k] \gets a[i]$ (ou, se $k$ é o fim do vetor, a LIS cresce). O tamanho final de $\mathit{fim}$ é o tamanho da LIS.

!!! exemplo "Exemplo: $a = [3, 1, 4, 1, 5, 9, 2, 6]$"

    | elemento | $\mathit{fim}$ depois |
    |---|---|
    | 3 | $[3]$ |
    | 1 | $[1]$ |
    | 4 | $[1, 4]$ |
    | 1 | $[1, 4]$ |
    | 5 | $[1, 4, 5]$ |
    | 9 | $[1, 4, 5, 9]$ |
    | 2 | $[1, 2, 5, 9]$ |
    | 6 | $[1, 2, 5, 6]$ |

    A LIS tem tamanho 4. Atenção: $\mathit{fim}$ nem sempre é uma subsequência do vetor. Para $a = [3, 4, 1]$, termina como $[1, 4]$, mas o 1 vem depois do 4. Para reconstruir uma LIS, guarde para cada elemento o índice do anterior, como no [Código 6.3](#cod-lis).

<a id="cod-lis" class="ancora"></a>

```cpp title="Código 6.3 · LIS em O(n²) e em O(n log n) com reconstrução"
--8<-- "06-programacao-dinamica/lis.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Para a maior subsequência *não decrescente*, troque `lower_bound` por `upper_bound`. Para decrescente, inverta o sinal dos valores. Problemas com pares (“caixas que cabem umas dentro das outras”) costumam virar LIS depois de ordenar por uma coordenada.

## Maior subsequência comum (LCS)

Dadas duas strings $s$ e $t$, a **LCS** (*Longest Common Subsequence*) é a maior string que é subsequência de ambas. Seja $\mathit{dp}[i][j]$ a LCS dos prefixos $s[0..i)$ e $t[0..j)$. Olhando os últimos caracteres:

$$
\mathit{dp}[i][j] =
\begin{cases}
\mathit{dp}[i-1][j-1] + 1 & \text{se } s[i-1] = t[j-1], \\
\max(\mathit{dp}[i-1][j],\ \mathit{dp}[i][j-1]) & \text{caso contrário.}
\end{cases}
$$

Se os últimos caracteres são iguais, vale a pena casá-los; senão, um dos dois não faz parte da LCS e pode ser descartado. A reconstrução refaz as escolhas a partir de $(n, m)$.

<a id="cod-lcs" class="ancora"></a>

```cpp title="Código 6.4 · Maior subsequência comum com reconstrução"
--8<-- "06-programacao-dinamica/lcs.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n m}$

**Memória:** $\bigO{n m}$

</div>

## Distância de edição

A **distância de edição** (ou de Levenshtein) entre $s$ e $t$ é o menor número de operações (inserir, remover ou substituir um caractere) que transformam $s$ em $t$. Com $\mathit{dp}[i][j]$ para os prefixos, a última operação sobre $s[0..i)$ e $t[0..j)$ é uma das três:

$$
\mathit{dp}[i][j] = \min
\begin{cases}
\mathit{dp}[i-1][j] + 1 & \text{(remove } s[i-1]\text{)}, \\
\mathit{dp}[i][j-1] + 1 & \text{(insere } t[j-1]\text{)}, \\
\mathit{dp}[i-1][j-1] + [s[i-1] \ne t[j-1]] & \text{(substitui ou mantém)},
\end{cases}
$$

com $\mathit{dp}[i][0] = i$ e $\mathit{dp}[0][j] = j$. Por exemplo, a distância entre `love` e `movie` é 2 (troca `l` por `m` e insere `i`).

<a id="cod-edicao" class="ancora"></a>

```cpp title="Código 6.5 · Distância de edição"
--8<-- "06-programacao-dinamica/edicao.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n m}$

**Memória:** $\bigO{n m}, \text{ ou } \bigO{m} \text{ guardando duas linhas}$

</div>

## Dois caminhos ao mesmo tempo { #dois-caminhos }

**Problema.** Numa grade $n \times n$ com valores, vá do canto superior esquerdo ao inferior direito (só para baixo ou para a direita) e volte (só para cima ou para a esquerda). Some os valores das células visitadas, contando uma única vez as repetidas. Qual é a maior soma?

A volta, lida ao contrário, é outra ida: queremos *dois* caminhos de ida que, juntos, cubram a maior soma. Escolher o melhor caminho e depois o melhor segundo, dado o primeiro, não funciona. Na grade

$$
\begin{pmatrix} 0 & 0 & 1 \\ 1 & 1 & 2 \\ 0 & 1 & 0 \end{pmatrix}
$$

o melhor caminho sozinho soma $1 + 1 + 2 = 4$ (a linha do meio). Restam dois valores $1$, em cantos opostos, e o segundo caminho só pega um deles: total $5$. Mas dois caminhos de soma $3$ cobrem tudo, com total $6$: um passa pelo $1$ de cima e pelo $2$; o outro, pelos outros três valores $1$.

!!! ideia "Ideia principal"

    Ande com os dois caminhos *juntos*, um passo de cada por vez. Eles estão sempre na mesma diagonal, então só podem se encontrar numa célula *no mesmo passo*: basta comparar as posições atuais para não contar a célula duas vezes.

Depois de $d$ passos, um caminho na linha $i$ está na coluna $d - i$. O estado é $(d, i, j)$, com as linhas $i$ e $j$ dos dois. Cada um desceu ou foi para a direita no último passo, o que dá quatro transições:

$$
\mathit{dp}_d[i][j] = \mathit{ganho} + \max
\begin{cases}
\mathit{dp}_{d-1}[i][j] & \text{(os dois para a direita)}, \\
\mathit{dp}_{d-1}[i-1][j] & \text{(só o primeiro desceu)}, \\
\mathit{dp}_{d-1}[i][j-1] & \text{(só o segundo desceu)}, \\
\mathit{dp}_{d-1}[i-1][j-1] & \text{(os dois desceram)},
\end{cases}
$$

em que $\mathit{ganho}$ é a soma das duas células, ou de uma só se $i = j$. Guardar as duas posições completas daria $n^4$ estados; a diagonal em comum elimina uma dimensão, e guardar só a diagonal anterior elimina outra da memória.

<a id="cod-dois-caminhos" class="ancora"></a>

```cpp title="Código 6.6 · Dois caminhos simultâneos numa grade"
--8<-- "06-programacao-dinamica/dois-caminhos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^3}$

**Memória:** $\bigO{n^2}$

</div>

!!! dica "Dica"

    A ideia vale sempre que dois percursos interagem: escolha uma ordem de avanço em que a interação apareça no estado atual. Num DAG em ordem topológica, avance sempre o caminho que está *mais atrás*: o outro já está adiante, então o vértice novo só pode repetir o do outro caminho se for exatamente a posição atual dele. Com muitos caminhos em vez de dois, o modelo passa a ser fluxo de custo mínimo ([Seção 9.6](../09-fluxo-e-emparelhamento/custo-minimo.md)).

<!-- apostila:fim -->

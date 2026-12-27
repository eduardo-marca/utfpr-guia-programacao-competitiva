# DP em intervalos

<!-- apostila:inicio -->

Em muitos problemas, o subproblema natural é um *trecho contíguo* $a[i..j]$ da entrada: o estado é o par $(i, j)$ e a resposta de um intervalo depende de intervalos menores contidos nele. Calculamos os estados em ordem crescente de tamanho $j - i + 1$, o que garante que todo subintervalo já foi resolvido.

## Multiplicação de cadeias de matrizes

**Problema.** Queremos o produto $M_0 M_1 \cdots M_{n-1}$, em que $M_i$ tem dimensões $d_i \times d_{i+1}$. Multiplicar uma matriz $p \times q$ por uma $q \times r$ custa $pqr$ multiplicações escalares, e o produto é associativo, mas o custo depende da parentização: com dimensões $10 \times 30$, $30 \times 5$ e $5 \times 60$, fazer $(M_0 M_1) M_2$ custa $1500 + 3000 = 4500$, enquanto $M_0 (M_1 M_2)$ custa $9000 + 18000 = 27000$.

!!! ideia "Ideia principal"

    Olhe para a *última* multiplicação feita no intervalo $[i, j]$: ela junta o produto de $M_i..M_k$ com o de $M_{k+1}..M_j$, para algum $k$. As duas metades são subproblemas independentes, e basta testar todos os $k$.

$$
dp[i][j] = \min_{i \le k < j} \Big( dp[i][k] + dp[k+1][j] +
d_i\, d_{k+1}\, d_{j+1} \Big), \qquad dp[i][i] = 0.
$$

O produto de $M_i..M_k$ é uma matriz $d_i \times d_{k+1}$ e o de $M_{k+1}..M_j$ é $d_{k+1} \times d_{j+1}$, o que explica o último termo. Guardando o $k$ ótimo de cada intervalo, reconstruímos a parentização recursivamente.

<a id="cod-cadeia-matrizes" class="ancora"></a>

```cpp title="Código 6.8 · Multiplicação de cadeias de matrizes"
--8<-- "06-programacao-dinamica/cadeia-matrizes.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^3}$

**Memória:** $\bigO{n^2}$

</div>

O mesmo molde (“escolha o ponto de corte $k$”) resolve a triangulação de polígono de peso mínimo, a árvore binária de busca ótima e problemas de juntar pilhas vizinhas com custo igual à soma (*Slimes*, AtCoder DP). Quando o custo satisfaz certas desigualdades, a otimização de Knuth reduz o tempo para $\bigO{n^2}$ ([Seção 6.10](otimizacoes.md)).

## Jogos nas pontas

Outro padrão comum: em cada passo retira-se um elemento de uma das *pontas* da sequência, então o que resta é sempre um intervalo.

!!! exemplo "Exemplo: Removal Game, CSES"

    Dois jogadores retiram, alternadamente, o primeiro ou o último número da lista, somando o que retiram; ambos jogam de forma ótima. Quantos pontos o primeiro jogador faz?

    Em vez de guardar os pontos de cada jogador, guardamos $dif[i][j]$ = (pontos de quem joga) $-$ (pontos do outro) em $a[i..j]$. Ao tirar $a[i]$, o adversário passa a ser “quem joga” em $a[i+1..j]$, então a diferença vira $a[i] - dif[i+1][j]$:

    $$
    dif[i][j] = \max\big(a[i] - dif[i+1][j],\ a[j] - dif[i][j-1]\big).
    $$

    Se $T$ é a soma total, o primeiro jogador faz $(T + dif[0][n-1]) / 2$ pontos. Para $[4, 5, 1, 3]$, a resposta é 8.

<a id="cod-jogo-pontas" class="ancora"></a>

```cpp title="Código 6.9 · Jogo nas pontas (DP em intervalos)"
--8<-- "06-programacao-dinamica/jogo-pontas.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2}$

**Memória:** $\bigO{n^2}$

</div>

!!! cuidado "Cuidado"

    A ordem de cálculo é a armadilha mais comum: percorrer $i$ de $0$ a $n-1$ e $j$ de $i$ a $n-1$ usa $dp[i+1][j]$ antes de calculá-lo. Use laço por tamanho, ou $i$ *decrescente* e $j$ crescente.

<!-- apostila:fim -->

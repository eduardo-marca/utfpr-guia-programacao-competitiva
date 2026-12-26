# Distribuições e stars and bars

<!-- apostila:inicio -->

**Problema.** De quantas formas é possível distribuir $n$ maçãs idênticas entre $k$ crianças (CSES *Distributing Apples*)? Ou seja, quantas soluções inteiras tem $x_1 + x_2 + \cdots + x_k = n$ com $x_i \ge 0$?

!!! ideia "Ideia principal"

    Represente as maçãs como $n$ estrelas e separe as crianças com $k - 1$ barras. Cada distribuição é uma sequência de $n + k - 1$ símbolos, e ela fica determinada por quais posições têm barras.

Por exemplo, com $n = 5$ e $k = 3$, a sequência $\star\star|\,|\star\star\star$ significa $x_1 = 2$, $x_2 = 0$, $x_3 = 3$. Escolher as posições das barras dá

$$
\binom{n + k - 1}{k - 1}
$$

soluções. Variações comuns:

-   **Cada $x_i \ge 1$**: dê uma maçã a cada criança antes: $\binom{n - 1}{k - 1}$.

-   **Cada $x_i \ge l_i$**: subtraia os mínimos de $n$ e caia no caso anterior.

-   **Soma $\le n$**: acrescente uma variável de folga $x_{k+1} \ge 0$: $\binom{n + k}{k}$.

-   **Multiconjuntos**: escolher $n$ elementos de $k$ tipos, com repetição, é o mesmo que decidir quantos de cada tipo: $\binom{n + k - 1}{k - 1}$. Por exemplo, sequências *não decrescentes* de tamanho $n$ com valores em $[1, k]$.

-   **Limites superiores** ($x_i \le u_i$): exige inclusão-exclusão ([Seção 11.4](inclusao-exclusao.md)).

## Caminhos em grade

Os caminhos de $(0, 0)$ a $(a, b)$ andando só para a direita ou para baixo têm $a + b$ passos, dos quais $a$ são para baixo: há $\binom{a+b}{a}$ caminhos. Se algumas células estão bloqueadas e são poucas ($k$ bloqueios, mas grade enorme, como em CSES *Grid Paths II*), ordene os bloqueios e seja $f[i]$ o número de caminhos até o bloqueio $i$ que *não passam* por nenhum bloqueio anterior. Subtraia de todos os caminhos até $i$ aqueles cujo primeiro bloqueio é $j$:

$$
f[i] = \binom{x_i + y_i}{x_i} - \sum_{j:\ x_j \le x_i,\ y_j \le y_i}
f[j] \binom{(x_i - x_j) + (y_i - y_j)}{x_i - x_j}.
$$

Tratando o destino como o último “bloqueio”, $f$ dele é a resposta, em $\bigO{k^2}$. A função `caminhos_grade` do [Código 11.2](binomiais.md#cod-binomial) implementa essa recorrência, e o struct `Comb` também traz `estrelas` e `multinomial`.

!!! exemplo "Exemplo: Two Arrays, Codeforces 1288C"

    Contar pares de vetores $a$ (não decrescente) e $b$ (não crescente) de tamanho $m$ com valores em $[1, n]$ e $a_i \le b_i$. A sequência $a_1, \ldots, a_m, b_m, \ldots, b_1$ é não decrescente, tem tamanho $2m$ e valores em $[1, n]$; e toda sequência assim gera um par válido. Por *stars and bars*, a resposta é $\binom{2m + n - 1}{n - 1}$.

<!-- apostila:fim -->

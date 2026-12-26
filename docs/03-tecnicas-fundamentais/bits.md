# Manipulação de bits

<!-- apostila:inicio -->

| **Operador** | **Nome** | **Exemplo ($a = 1100_2$, $b = 1010_2$)** |
|---|---|---|
| `a & b` | E (AND) | $1000_2$ |
| <code>a &#124; b</code> | OU (OR) | $1110_2$ |
| `a ^ b` | OU exclusivo (XOR) | $0110_2$ |
| `~a` | NÃO (complemento) | inverte todos os bits |
| `a << k` | deslocamento à esquerda | $a \cdot 2^k$ |
| `a >> k` | deslocamento à direita | $\floor{a / 2^k}$ para $a \ge 0$ |

**Máscaras como conjuntos.** Um inteiro de $n$ bits representa um subconjunto de $\{0, 1, \ldots, n-1\}$: o elemento $i$ pertence ao conjunto se o bit $i$ está ligado. Essa **máscara de bits** permite operações de conjunto em $\bigO{1}$: união é `|`, interseção é `&`, diferença simétrica é `^`, e o tamanho é `__builtin_popcount`. Percorrer todos os inteiros de $0$ a $2^n - 1$ visita todos os subconjuntos: é a base da busca completa ([Seção 4.1](../04-paradigmas/busca-completa.md)) e da DP sobre subconjuntos ([Capítulo 6](../06-programacao-dinamica/index.md)).

**Truques úteis.**

-   `x & (x - 1)` desliga o bit 1 mais baixo de $x$; $x$ é potência de 2 se $x > 0$ e `(x & (x - 1)) == 0`.

-   `x & -x` isola o bit 1 mais baixo (usado na árvore de Fenwick, [Seção 5.4](../05-estruturas-de-dados/fenwick.md)).

-   `(1 << n) - 1` é a máscara com os $n$ bits mais baixos ligados (o conjunto completo).

-   $a \oplus a = 0$ e $a \oplus 0 = a$: o XOR de todos os elementos de um vetor em que todos aparecem duas vezes, exceto um, é esse elemento.

**Submáscaras.** Muitas DPs precisam, para cada máscara $m$, percorrer todas as suas **submáscaras** $s \subseteq m$. O laço `s = (s - 1) & m` faz isso em ordem decrescente: subtrair 1 de $s$ desliga o bit mais baixo e liga todos os bits abaixo dele, e o `& m` descarta os bits fora de $m$. O resultado é a maior submáscara de $m$ menor que $s$.

<a id="cod-bits" class="ancora"></a>

```cpp title="Código 3.10 · Operações com máscaras, subconjuntos e submáscaras"
--8<-- "03-tecnicas-fundamentais/bits.cpp"
```

!!! teorema "Proposição 3.2"

    Percorrer as submáscaras de todas as máscaras de $n$ bits custa $\bigO{3^n}$ no total.

??? prova "Demonstração"

    Cada par $(s, m)$ com $s \subseteq m$ corresponde a uma escolha, para cada um dos $n$ elementos, entre três possibilidades: fora de $m$; em $m$ mas não em $s$; em $s$ (e portanto em $m$). Há $3^n$ escolhas.

!!! cuidado "Cuidado"

    -   `1 << k` é `int`: para $k \ge 31$ use `1LL << k`.

    -   A precedência de `&`, `|` e `^` é *menor* que a de `==`: `x & 1 == 0` significa `x & (1 == 0)`. Use parênteses: `(x & 1) == 0`.

    -   Deslocar por um valor maior ou igual ao número de bits do tipo é comportamento indefinido.

<!-- apostila:fim -->

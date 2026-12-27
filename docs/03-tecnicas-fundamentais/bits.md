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

```cpp title="Código 3.11 · Operações com máscaras, subconjuntos e submáscaras"
--8<-- "03-tecnicas-fundamentais/bits.cpp"
```

!!! teorema "Proposição 3.2"

    Percorrer as submáscaras de todas as máscaras de $n$ bits custa $\bigO{3^n}$ no total.

??? prova "Demonstração"

    Cada par $(s, m)$ com $s \subseteq m$ corresponde a uma escolha, para cada um dos $n$ elementos, entre três possibilidades: fora de $m$; em $m$ mas não em $s$; em $s$ (e portanto em $m$). Há $3^n$ escolhas.

## Código de Gray { #gray }

**Problema.** Queremos visitar todos os $2^n$ subconjuntos, mas atualizar a resposta custa caro. Na ordem $0, 1, 2, \ldots$, passar de um número ao seguinte pode trocar muitos bits: de $0111$ para $1000$, trocam os quatro.

!!! ideia "Ideia principal"

    O **código de Gray** é uma ordem dos números de $n$ bits em que cada um difere do anterior em *um único bit*. O $i$-ésimo é $g(i) = i \oplus (i \gg 1)$.

Para $n = 3$, a ordem é $000$, $001$, $011$, $010$, $110$, $111$, $101$, $100$, ou seja, $0, 1, 3, 2, 6, 7, 5, 4$. O último também difere do primeiro em um só bit: a ordem é um ciclo.

!!! teorema "Proposição 3.3"

    $g(i - 1)$ e $g(i)$ diferem só no bit $t$, em que $t$ é a posição do bit 1 mais baixo de $i$. Além disso, $g$ é uma bijeção.

??? prova "Demonstração"

    Passar de $i - 1$ para $i$ inverte exatamente os bits $0, \ldots, t$. Então $(i - 1) \oplus i = 2^{t+1} - 1$, e $g(i - 1) \oplus g(i) = (2^{t+1} - 1) \oplus (2^t - 1) = 2^t$. Quanto à bijeção, o bit $j$ de $g(i)$ é o XOR dos bits $j$ e $j + 1$ de $i$. Do mais alto para o mais baixo, cada bit de $i$ é recuperado como o XOR dos bits de $g(i)$ da posição $j$ para cima.

A proposição dá um laço muito curto: comece no conjunto vazio e, para $i = 1, \ldots, 2^n - 1$, ponha ou tire o elemento $t$. Cada subconjunto custa uma única atualização, e o que se mantém (uma soma, um XOR, um `bitset`) nunca é recalculado do zero.

<a id="cod-gray" class="ancora"></a>

```cpp title="Código 3.12 · Código de Gray, sua inversa e subconjuntos por trocas"
--8<-- "03-tecnicas-fundamentais/gray.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^n} \text{ trocas; } \bigO{\log g} \text{ a inversa}$

**Memória:** $\bigO{1}$

</div>

!!! dica "Dica"

    O código de Gray também é a resposta de problemas construtivos que pedem “uma ordem em que vizinhos diferem em um bit” (CSES *Gray Code*), isto é, um ciclo que passa por todos os vértices do hipercubo.

!!! cuidado "Cuidado"

    -   `1 << k` é `int`: para $k \ge 31$ use `1LL << k`.

    -   A precedência de `&`, `|` e `^` é *menor* que a de `==`: `x & 1 == 0` significa `x & (1 == 0)`. Use parênteses: `(x & 1) == 0`.

    -   Deslocar por um valor maior ou igual ao número de bits do tipo é comportamento indefinido.

<!-- apostila:fim -->

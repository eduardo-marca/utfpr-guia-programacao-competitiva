# Somas de prefixo e vetor de diferenças

<!-- apostila:inicio -->

**Problema.** Dado um vetor fixo $a$ com $n$ elementos, responda $q$ consultas “qual a soma de $a[l..r]$?”. Somando a cada consulta, o custo é $\bigO{n q}$, o que é lento para $n = q = 2 \cdot 10^5$.

!!! ideia "Ideia principal"

    Pré-calcule $p[i] = a[0] + \cdots + a[i-1]$, a soma dos $i$ primeiros elementos. A soma de $a[l..r]$ é a soma dos $r + 1$ primeiros menos a dos $l$ primeiros: $p[r+1] - p[l]$.

Os **prefixos** são calculados em $\bigO{n}$ por $p[0] = 0$ e $p[i+1] = p[i] + a[i]$, e cada consulta é respondida em $\bigO{1}$. Usar $p$ com uma posição a mais, com $p[0] = 0$, evita tratar $l = 0$ como caso especial.

!!! exemplo "Exemplo"

    Para $a = [3, 1, 4, 1, 5]$, temos $p = [0, 3, 4, 8, 9, 14]$. A soma de $a[1..3] = 1 + 4 + 1 = 6$ é $p[4] - p[1] = 9 - 3 = 6$.

<figure class="figura" markdown="span" id="fig-prefixos">
![A soma de a(1..3) é a diferença de dois prefixos: p(4) soma a(0..3) e p(1) soma a(0..0).](../assets/figuras/03-tecnicas-fundamentais/prefixos.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 3.1.</strong> A soma de $a[1..3]$ é a diferença de dois prefixos: $p[4]$ soma $a[0..3]$ e $p[1]$ soma $a[0..0]$.</figcaption>
</figure>

**Prefixos em duas dimensões.** Em uma matriz, seja $p[i][j]$ a soma do retângulo com cantos $(0,0)$ e $(i-1, j-1)$. Pelo princípio da inclusão e exclusão,

$$
p[i+1][j+1] = a[i][j] + p[i][j+1] + p[i+1][j] - p[i][j],
$$

pois o retângulo $p[i][j]$ foi somado duas vezes. Da mesma forma, a soma do retângulo de $(x_1, y_1)$ a $(x_2, y_2)$ é $p[x_2{+}1][y_2{+}1] - p[x_1][y_2{+}1] - p[x_2{+}1][y_1] + p[x_1][y_1]$.

**Vetor de diferenças.** O problema inverso: muitas operações “some $v$ a todos os elementos de $a[l..r]$” e, no final, imprima o vetor. A ideia é guardar $d[i] = a[i] - a[i-1]$: somar $v$ ao intervalo altera apenas $d[l]$ (que aumenta $v$) e $d[r+1]$ (que diminui $v$). No final, $a$ é a soma de prefixos de $d$. Cada operação custa $\bigO{1}$ e a reconstrução, $\bigO{n}$.

<a id="cod-prefixos" class="ancora"></a>

```cpp title="Código 3.5 · Prefixos 1D e 2D, vetor de diferenças e subvetores com soma x"
--8<-- "03-tecnicas-fundamentais/prefixos.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ de pré-processamento}, \bigO{1} \text{ por consulta}$

**Memória:** $\bigO{n}$

</div>

**Contando subvetores com soma $x$.** A função `contar_soma_x` do [Código 3.5](#cod-prefixos) combina prefixos com um `map`: um subvetor $a[l..r]$ tem soma $x$ exatamente quando $p[r+1] - p[l] = x$, isto é, $p[l] = p[r+1] - x$. Percorrendo $r$ da esquerda para a direita e contando quantos prefixos anteriores valem $p[r+1] - x$, obtemos a resposta em $\bigO{n \log n}$, mesmo com valores negativos.

**Outras operações.** A técnica vale para qualquer operação que tenha *inversa*. Para XOR, o inverso de uma operação é ela mesma: com $p[i+1] = p[i] \oplus a[i]$, o XOR de $a[l..r]$ é `p[r + 1] ^ p[l]`. Para produtos módulo primo, a inversa é o inverso modular ([Capítulo 10](../10-teoria-dos-numeros/index.md)). Já para mínimo e máximo não há inversa, e prefixos não respondem consultas em intervalos arbitrários: para isso existem a *sparse table* e a *segment tree* ([Capítulo 5](../05-estruturas-de-dados/index.md)).

!!! cuidado "Cuidado"

    Somas de prefixos crescem rapidamente: com $n = 2 \cdot 10^5$ valores até $10^9$, o total chega a $2 \cdot 10^{14}$. Use `long long`.

<!-- apostila:fim -->

## Exemplos e detalhes

### Um exemplo com números

Para um vetor `A`, definimos `prefix[i]` como a soma dos primeiros `i` elementos. Usar um prefixo com uma posição extra elimina casos especiais:

```text
prefix[0] = 0
prefix[i + 1] = prefix[i] + A[i]
```

Considere:

```text
Índice:       0   1   2   3   4   5
A:           [3, -2,  4,  1, -5,  2]

prefix:   [0,  3,  1,  5,  6,  1,  3]
índice:     0   1   2   3   4   5   6
```

A soma do intervalo inclusivo `[L, R]` é:

$$
sum(L,R) = prefix[R+1] - prefix[L]
$$

Por exemplo, a soma de `[2, 4]` é `4 + 1 - 5 = 0`:

```text
prefix[5] - prefix[2] = 1 - 1 = 0
```

Subtrair `prefix[L]` remove exatamente todos os elementos que estão antes do intervalo.

### Erros comuns

1. Usar `prefix[R] - prefix[L]` com a convenção de prefixo deslocado; o correto para `[L,R]` é `prefix[R+1] - prefix[L]`.
2. Esquecer o prefixo vazio, que representa subvetors iniciados na primeira posição.
3. Usar `int` para somas grandes.
4. Aplicar prefix sums em consultas com atualizações sem reconstruir os valores.
5. Errar o sinal do quarto termo na consulta 2D.

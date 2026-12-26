# Divisibilidade, MDC e MMC

<!-- apostila:inicio -->

Dizemos que $a$ **divide** $b$ ($a \mid b$) se $b = ka$ para algum inteiro $k$. O **máximo divisor comum** $\mdc(a, b)$ é o maior inteiro que divide ambos, e o **mínimo múltiplo comum** $\operatorname{mmc}(a, b)$ é o menor positivo que é múltiplo de ambos. Pela fatoração em primos, o MDC usa o *menor* expoente de cada primo, e o MMC, o *maior*; daí

$$
\mdc(a, b) \cdot \operatorname{mmc}(a, b) = a \cdot b.
$$

!!! ideia "Ideia principal"

    Todo divisor comum de $a$ e $b$ também divide $a - b$ e, portanto, $a \bmod b$. Logo $\mdc(a, b) = \mdc(b, a \bmod b)$, e o problema diminui rapidamente até $\mdc(g, 0) = g$.

!!! exemplo "Exemplo: $\mdc(252, 105)$"

    $\mdc(252, 105) = \mdc(105, 42) = \mdc(42, 21) = \mdc(21, 0) = 21$. Logo $\operatorname{mmc}(252, 105) = 252 \cdot 105 / 21 = 1260$.

**Complexidade.** A cada dois passos, o maior número pelo menos cai pela metade: se $b \le a/2$, então $a \bmod b < b \le a/2$; senão, $a \bmod b = a - b < a/2$. Assim, o algoritmo de Euclides faz $\bigO{\log \min(a, b)}$ passos. O pior caso são números de Fibonacci consecutivos.

<a id="cod-mdc" class="ancora"></a>

```cpp title="Código 10.1 · MDC e MMC"
--8<-- "10-teoria-dos-numeros/mdc.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log \min(a, b)}$

**Memória:** $\bigO{\log \min(a, b)} \text{ (recursão)}$

</div>

**Propriedades úteis.**

-   $\mdc(a, 0) = |a|$ e $\mdc(a, b) = \mdc(a - kb, b)$ para qualquer $k$: o MDC de um vetor não muda se subtrairmos um elemento dos outros. Por exemplo, $\mdc(a_1 + x, \ldots, a_n + x) = \mdc(a_1 + x, a_2 - a_1, \ldots, a_n - a_1)$ (CF *Row GCD*).

-   O MDC de um vetor é calculado acumulando: $\mdc(a_1, \ldots, a_n) = \mdc(\mdc(a_1, \ldots, a_{n-1}), a_n)$. O MDC é associativo e idempotente, então também cabe numa *sparse table* ([Seção 5.3](../05-estruturas-de-dados/sparse-table.md)).

-   Os prefixos $\mdc(a_1..a_i)$ assumem no máximo $\bigO{\log \max a}$ valores distintos, pois cada mudança pelo menos divide o valor por 2.

!!! cuidado "Cuidado"

    Calcule o MMC como `a / mdc(a, b) * b`, nessa ordem. Mesmo assim, o MMC de vários números cresce muito rápido e pode estourar `long long`; use `__int128` ou pare quando passar de um limite.

<!-- apostila:fim -->

## Exemplos e detalhes

### Critérios de divisibilidade

| Divisor | Critério |
|---|---|
| 2 | último dígito par |
| 3 | soma dos dígitos múltipla de 3 |
| 4 | últimos dois dígitos formam múltiplo de 4 |
| 5 | último dígito é 0 ou 5 |
| 6 | divisível por 2 e por 3 |
| 8 | últimos três dígitos formam múltiplo de 8 |
| 9 | soma dos dígitos múltipla de 9 |
| 10 | último dígito é 0 |
| 11 | soma alternada dos dígitos é múltipla de 11 |

As regras de 3 e 9 existem porque $10\equiv1$ nesses módulos. As de 4 e 8 existem porque $100$ e $1000$ já são múltiplos deles. Para 7, uma regra prática é remover o último dígito `d`, subtrair `2d` do restante e repetir; a equivalência vem de $10\equiv3\pmod7$.

### Restos de números enormes em strings

Quando o número não cabe em `long long`, processe seus dígitos e mantenha apenas o resto atual:

$$
r_{novo}=(10r_{atual}+d)\bmod m
$$

```cpp
int remainder_of_decimal_string(const string& s, int mod) {
    int remainder = 0;
    for (char c : s) {
        remainder = (10LL * remainder + (c - '0')) % mod;
    }
    return remainder;
}
```

Essa mesma ideia testa uma string binária, trocando `10` por `2`, ou uma representação em base `B`, trocando `10` por `B`.

### Pares, ímpares e contagens simples

Há `⌊n/2⌋` pares e `⌈n/2⌉` ímpares em `1..n`. Logo, o número de pares `(i,j)` com `1 ≤ i < j ≤ n` é:

$$
\binom{n}{2}=\frac{n(n-1)}{2}
$$

Essa fórmula também conta arestas de um grafo completo, substrings de comprimento pelo menos 2 e pares de posições em uma string. A identidade

$$
\sum_{d\mid n}\varphi(d)=n
$$

será retomada em [Totiente de Euler](phi.md): funções aritméticas frequentemente são somadas sobre divisores, não sobre todos os inteiros.

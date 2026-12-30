# Divisibilidade, MDC e MMC

<!-- apostila:inicio -->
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

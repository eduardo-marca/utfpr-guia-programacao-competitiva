# Somas de prefixo e vetor de diferenças

<!-- apostila:inicio -->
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

# Base XOR (eliminação em GF(2))

<!-- animacao:base-xor antes:cod-base-xor -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### A base depois de cada inserção

| Insere | Redução | `base[3]` | `base[2]` | `base[1]` | `base[0]` |
|---|---|---:|---:|---:|---:|
| 6 | 6 | – | 6 | – | – |
| 10 | 10 | 10 | 6 | – | – |
| 12 | $12 \oplus 10 \oplus 6 = 0$ | 10 | 6 | – | – |
| 13 | $13 \oplus 10 \oplus 6 = 1$ | 10 | 6 | – | 1 |

O 12 não entra porque $12 = 10 \oplus 6$. O 13 entra como 1: o que a base ganha é a parte de 13 que os outros não explicam.

### Responder com a base pronta

O posto é 3, então os XORs possíveis são $2^3 = 8$: 0, 1, 6, 7, 10, 11, 12 e 13. Os quatro números têm $2^4 = 16$ subconjuntos, e cada valor sai de $16 / 8 = 2$ deles.

| Pergunta | Conta | Resposta |
|---|---|---|
| 7 é possível? | $7 \oplus 6 = 1$, $1 \oplus 1 = 0$ | sim |
| 8 é possível? | $8 \oplus 10 = 2$, e `base[1]` está vazia | não |
| Qual é o maior? | $0 \to 10 \to 12 \to 13$ | 13 |

### Problema: o maior XOR com um número fixo

Dado $x$, qual é o maior $x \oplus y$, com $y$ um XOR de subconjunto? É o mesmo laço do máximo, começando de $x$ em vez de 0:

```cpp title="Maior XOR de x com um valor gerado pela base"
ll maximo_com(const BaseXor& b, ll x) {
    for (int i = BaseXor::B - 1; i >= 0; i--) x = max(x, x ^ b.base[i]);
    return x;
}
```

Trocando `max` por `min`, temos o menor XOR, usado no exemplo dos ciclos.

### Erros comuns

#### Escrever `1 << i` com `i` grande

Para bits a partir de 31, use `1LL << i`. O código evita o problema com `x >> i & 1`.

#### Esquecer o subconjunto vazio

O valor 0 conta como XOR do conjunto vazio. Se o problema exige um subconjunto não vazio, o 0 só é possível quando algum número não entrou na base.

#### Confundir com o par de maior XOR

Se só podem ser usados **dois** números, a base não serve. Use a [trie binária](../14-strings/trie.md).

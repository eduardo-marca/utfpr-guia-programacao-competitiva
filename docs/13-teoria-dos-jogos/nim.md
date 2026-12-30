# O jogo de Nim

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Encontrando a jogada vencedora

Se `X=0`, não há movimento vencedor. Se `X≠0`, encontre uma pilha `x_i` para a qual:

$$
y=x_i\oplus X<x_i
$$

e reduza essa pilha de `x_i` para `y`. O novo nim-sum será 0.

Exemplo: em `[3,4,5]`, temos $3\oplus4\oplus5=2$. A primeira pilha pode virar $3\oplus2=1$, produzindo `[1,4,5]`, cujo XOR é 0.

```cpp
struct NimMove {
    int heap;
    long long remaining;
};

optional<NimMove> winning_nim_move(const vector<long long>& heaps) {
    long long nim_sum = 0;
    for (long long heap : heaps) nim_sum ^= heap;
    if (nim_sum == 0) return nullopt;

    for (int i = 0; i < static_cast<int>(heaps.size()); i++) {
        long long target = heaps[i] ^ nim_sum;
        if (target < heaps[i]) return NimMove{i, target};
    }
    return nullopt; // Não ocorre quando nim_sum != 0.
}
```

# bitset e funções de bits

<!-- apostila:inicio -->

Um `bitset<N>` é um vetor de $N$ bits (com $N$ fixo em tempo de compilação) que suporta as operações bit a bit `&`, `|`, `^`, `~`, `<<` e `>>` sobre todos os bits de uma vez. Como o processador opera sobre 64 bits por instrução, essas operações custam $\bigO{N/64}$, o que permite acelerar alguns algoritmos por um fator de 64 ([Seção 16.4](../16-topicos-adicionais/bitset.md)). `count()` devolve o número de bits ligados.

O GCC também oferece funções nativas sobre inteiros:

| **Função** | **Resultado** |
|---|---|
| `__builtin_popcount(x)` | quantidade de bits 1 |
| `__builtin_ctz(x)` | quantidade de zeros à direita (*indefinido para* $x = 0$) |
| `__builtin_clz(x)` | quantidade de zeros à esquerda (*indefinido para* $x = 0$) |
| `__lg(x)` | posição do bit 1 mais significativo, isto é, $\floor{\log_2 x}$ |

As versões para `long long` têm o sufixo `ll`: `__builtin_popcountll`, `__builtin_ctzll` e `__builtin_clzll`.

<a id="cod-bits-stl" class="ancora"></a>

```cpp title="Código 2.9 · bitset e funções de bits"
--8<-- "02-cpp-e-stl/bits-stl.cpp"
```

As técnicas que usam inteiros como conjuntos de bits (máscaras) são apresentadas na [Seção 3.8](../03-tecnicas-fundamentais/bits.md).

<!-- apostila:fim -->

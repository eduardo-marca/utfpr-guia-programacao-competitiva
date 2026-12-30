# Coeficientes binomiais

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Teorema binomial e multinomiais

O teorema binomial é:

$$
(a+b)^n = \sum_{k=0}^{n}\binom{n}{k}a^{n-k}b^k
$$

O coeficiente escolhe quais `k` dos `n` fatores contribuem com `b`. É também a razão para $\binom{n}{k}$ contar strings binárias de tamanho `n` com exatamente `k` uns.

Para mais de dois tipos, usamos o coeficiente multinomial:

$$
\binom{n}{c_1,c_2,\ldots,c_m}=\frac{n!}{c_1!c_2!\cdots c_m!}
$$

Ele conta strings com quantidades fixas de cada símbolo. Por exemplo, é a fórmula dos anagramas de `MISSISSIPPI` estudada no capítulo anterior.

Para sequências de parênteses, triangulações e outras estruturas recursivas, prossiga para [Números de Catalan](sequencias.md).

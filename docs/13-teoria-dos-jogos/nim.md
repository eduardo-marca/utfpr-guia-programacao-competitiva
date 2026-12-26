# O jogo de Nim

<!-- apostila:inicio -->

**O jogo.** Há $n$ pilhas com $a_1, \ldots, a_n$ pedras. Na sua vez, o jogador escolhe uma pilha e retira dela quantas pedras quiser (pelo menos uma). Quem não puder jogar (todas as pilhas vazias) perde.

!!! teorema "Teorema 13.3 (Bouton)"

    Uma posição de Nim é P se e somente se $a_1 \oplus a_2 \oplus \cdots \oplus a_n = 0$, em que $\oplus$ é o XOR bit a bit.

??? prova "Demonstração"

    Seja $x$ o XOR das pilhas. Basta mostrar três fatos:

    1.  A posição final (todas vazias) tem $x = 0$.

    2.  De $x = 0$, toda jogada leva a $x \ne 0$: a jogada troca $a_i$ por $a_i' \ne a_i$, e o novo XOR é $x \oplus a_i \oplus a_i' = a_i \oplus a_i' \ne 0$.

    3.  De $x \ne 0$, existe jogada para $x = 0$: seja $b$ o bit mais alto de $x$. Alguma pilha $a_i$ tem o bit $b$ ligado; então $a_i \oplus x < a_i$ (o bit $b$ desliga e os bits mais altos não mudam). Trocar $a_i$ por $a_i \oplus x$ é uma jogada válida e deixa o XOR em $x \oplus a_i \oplus (a_i \oplus x) = 0$.

    Pelos fatos 2 e 3, as posições com $x = 0$ satisfazem a definição de posição P, e as com $x \ne 0$, a de posição N.

<a id="cod-nim" class="ancora"></a>

```cpp title="Código 13.2 · Nim: vencedor e jogada vencedora"
--8<-- "13-teoria-dos-jogos/nim.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{1}$

</div>

!!! exemplo "Exemplo: Pilhas $3, 4, 5$"

    $3 \oplus 4 \oplus 5 = 011 \oplus 100 \oplus 101 = 010 = 2 \ne 0$: o primeiro jogador vence. O bit mais alto de $x = 2$ está ligado só em $3$; a jogada é trocar $3$ por $3 \oplus 2 = 1$, deixando $1 \oplus 4 \oplus 5 = 0$.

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

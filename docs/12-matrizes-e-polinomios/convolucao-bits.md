# Convoluções XOR, AND e OR

<!-- apostila:inicio -->

**Problema.** De quantas formas se escolhe um número de cada uma de duas listas de modo que o XOR deles seja $k$, para *todo* $k$? Se $a_i$ e $b_j$ contam as ocorrências de cada valor, queremos

$$
c_k = \sum_{i \oplus j = k} a_i b_j.
$$

É o produto de polinômios com $\oplus$ no lugar da soma dos índices. Testar todos os pares custa $\bigO{n^2}$, em que $n$ é uma potência de $2$.

!!! ideia "Ideia principal"

    Como na FFT, procure uma transformada $T$ com $T(c) = T(a) \cdot T(b)$, ponto a ponto. Aqui os bits são independentes: basta achar $T$ para *um* bit ($n = 2$) e aplicá-la a um bit de cada vez.

**Um bit, com XOR.** Temos $c_0 = a_0 b_0 + a_1 b_1$ e $c_1 = a_0 b_1 + a_1 b_0$. Então

$$
c_0 + c_1 = (a_0 + a_1)(b_0 + b_1), \qquad
c_0 - c_1 = (a_0 - a_1)(b_0 - b_1).
$$

A transformada é $(u, v) \mapsto (u + v, u - v)$. Aplicada duas vezes, ela multiplica tudo por $2$: a volta é a própria ida, com divisão por $n$ no fim. É a **transformada de Walsh-Hadamard**.

**Um bit, com OR e com AND.** Com OR, $c_0 = a_0 b_0$ e $c_0 + c_1 = (a_0 + a_1)(b_0 + b_1)$, e a transformada é $(u, v) \mapsto (u, u + v)$. Com vários bits, é a soma sobre submáscaras ([Seção 6.9](../06-programacao-dinamica/sos.md)). Com AND os papéis se invertem, e ela é a soma sobre supermáscaras. A volta troca a soma por subtração.

| **Operação** | **Ida** | **Volta** | **O que calcula** |
|---|---|---|---|
| XOR | $(u + v,\ u - v)$ | a ida, e divide por $n$ | $\sum_i (-1)^{\vert i \& m\vert } a_i$ |
| OR | $(u,\ u + v)$ | $(u,\ v - u)$ | soma das submáscaras |
| AND | $(u + v,\ v)$ | $(u - v,\ v)$ | soma das supermáscaras |

Na última coluna, $m$ é a posição e $|i \& m|$ é o número de bits comuns.

<a id="cod-convolucao-bits" class="ancora"></a>

```cpp title="Código 12.11 · Convoluções XOR, AND e OR"
--8<-- "12-matrizes-e-polinomios/convolucao-bits.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: $a = (1, 2, 0, 1)$ com ele mesmo, por XOR"

    O primeiro bit leva $a$ a $(3, -1, 1, -1)$, e o segundo, a $(4, -2, 2, 0)$. Ponto a ponto, os quadrados são $(16, 4, 4, 0)$. A mesma transformada dá $(24, 16, 16, 8)$ e, dividindo por $4$, $c = (6, 4, 4, 2)$. Confira: $c_0 = 1 + 4 + 0 + 1 = 6$.

!!! dica "Dica"

    -   **Muitas convoluções seguidas:** transforme uma vez, eleve cada posição à potência $k$ e volte. Isso conta sequências de $k$ números com cada XOR, como as posições de Nim ([Capítulo 13](../13-teoria-dos-jogos/index.md)) com $k$ pilhas.

    -   Uma soma de potências também é feita ponto a ponto, porque a transformada é linear.

    -   Sem módulo, a volta do XOR divide por $n$ exatamente: guarde em `ll` e confira se os valores, multiplicados por $n$, cabem.

!!! cuidado "Cuidado"

    Complete os vetores com zeros até uma potência de $2$ maior que o maior *índice*. Aqui o resultado nunca passa desse tamanho, ao contrário do produto de polinômios, que precisa do dobro.

<!-- apostila:fim -->

# DP com probabilidade e valor esperado

<!-- apostila:inicio -->

Dois tipos de DP aparecem com frequência em problemas de probabilidade:

-   **Para frente (distribuições):** $p[\text{estado}]$ é a probabilidade de chegar a um estado; cada transição distribui essa probabilidade entre os sucessores, multiplicada pela probabilidade da transição.

-   **Para trás (esperanças):** $E[\text{estado}]$ é o valor esperado de algo (passos, custo) *daqui até o fim*; ele é a média ponderada das esperanças dos sucessores, mais o custo do passo.

!!! exemplo "Exemplo: Soma de dados"

    Seja $p_k[s]$ a probabilidade de $k$ dados somarem $s$. Então $p_0[0] = 1$ e $p_k[s] = \frac16 \sum_{f=1}^{6} p_{k-1}[s - f]$. Com dois dados, $p_2[7] = 6/36$. Isso resolve CSES *Dice Probability* somando $p_n[s]$ para $s \in [a, b]$.

**Esperança com laços.** Às vezes um estado pode levar a ele mesmo. No problema do colecionador de figurinhas, cada sorteio dá um dos $n$ tipos, uniformemente; com $i$ tipos já vistos,

$$
E[i] = 1 + \tfrac{i}{n} E[i] + \tfrac{n-i}{n} E[i+1]
\quad\Longrightarrow\quad
E[i] = \tfrac{n}{n-i} + E[i+1],
$$

isolando $E[i]$. Logo $E[0] = n\left(\frac11 + \frac12 + \cdots + \frac1n\right) \approx n \ln n$; para um dado ($n = 6$), $14{,}7$ lançamentos.

**Respostas módulo primo.** Quando o enunciado pede a esperança como $p/q$ módulo um primo $P$, fazemos as mesmas contas trocando cada divisão por multiplicação pelo inverso modular ([Código 10.3](../10-teoria-dos-numeros/modular.md#cod-inverso)) ou usando a `struct Mint` ([Código 10.4](../10-teoria-dos-numeros/modular.md#cod-mint)).

<a id="cod-probabilidade" class="ancora"></a>

```cpp title="Código 6.18 · DP com probabilidade e esperança"
--8<-- "06-programacao-dinamica/probabilidade.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2} \text{ (soma de dados)},\ \bigO{n} \text{ (colecionador)}$

**Memória:** $\bigO{n}$

</div>

!!! cuidado "Cuidado"

    -   Com `double`, probabilidades muito pequenas podem virar 0; se o enunciado pedir o logaritmo ou uma razão, trabalhe com logaritmos.

    -   A esperança de uma soma é a soma das esperanças, *mesmo sem independência* (linearidade, [Seção 11.7](../11-combinatoria-e-probabilidade/probabilidade.md)). Muitas vezes isso dispensa a DP: some a contribuição esperada de cada elemento.

    -   Ao imprimir, use `fixed << setprecision(6)` (ou o que o enunciado pedir).

<!-- apostila:fim -->

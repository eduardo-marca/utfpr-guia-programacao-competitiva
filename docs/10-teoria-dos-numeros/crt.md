# Teorema chinês do resto

<!-- apostila:inicio -->

**Problema.** Encontrar $x$ que deixa resto $a_1$ na divisão por $m_1$, resto $a_2$ por $m_2$, e assim por diante. Por exemplo, $x \equiv 2 \Mod{3}$ e $x \equiv 3 \Mod{5}$ têm a solução $x = 8$, e todas as soluções são $8 + 15k$.

!!! teorema "Teorema 10.7 (Teorema chinês do resto)"

    Se $m_1, \ldots, m_k$ são dois a dois coprimos e $M = m_1 \cdots m_k$, o sistema $x \equiv a_i \Mod{m_i}$ tem exatamente uma solução com $0 \le x < M$.

O teorema diz que trabalhar módulo $M$ é o mesmo que trabalhar separadamente com as $k$ coordenadas $(x \bmod m_1, \ldots, x \bmod m_k)$. Isso é usado em duas direções: *juntar* respostas calculadas módulo primos diferentes, e *separar* um módulo composto em potências de primos, onde o problema é mais fácil.

**Juntando duas congruências.** Com módulos quaisquer, seja $g = \mdc(m_1, m_2)$. Queremos $x = a_1 + m_1 k$ com $m_1 k \equiv a_2 - a_1 \Mod{m_2}$. Essa é uma equação diofantina linear ([Seção 10.2](euclides-estendido.md)):

-   se $g \nmid a_2 - a_1$, não há solução;

-   senão, com $m_1 p + m_2 q = g$ (Euclides estendido), $k \equiv p \cdot \frac{a_2 - a_1}{g} \Mod{\frac{m_2}{g}}$, e a solução é única módulo $\text{mmc}(m_1, m_2)$.

Para várias congruências, junte-as uma a uma, começando de $x \equiv 0 \Mod{1}$.

<a id="cod-crt" class="ancora"></a>

```cpp title="Código 10.9 · Teorema chinês do resto (módulos quaisquer)"
--8<-- "10-teoria-dos-numeros/crt.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{k \log M}$

**Memória:** $\bigO{1}$

</div>

!!! cuidado "Cuidado"

    O produto $m_1 \cdot k$ chega a $\text{mmc}(m_1, m_2)$, que pode passar de $10^{18}$ no meio da conta: o código usa `__int128` nas multiplicações. O resultado final, no entanto, precisa caber em `long long`; se o mmc for maior, o problema certamente pede a resposta módulo outro número.

<!-- apostila:fim -->

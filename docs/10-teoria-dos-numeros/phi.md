# Função phi de Euler

<!-- apostila:inicio -->

!!! definicao "Definição 10.4"

    A **função phi de Euler** $\varphi(n)$ conta os inteiros $1 \le k \le n$ com $\mdc(k, n) = 1$. Por exemplo, $\varphi(12) = 4$ (são 1, 5, 7 e 11) e $\varphi(p) = p - 1$ para $p$ primo.

!!! teorema "Teorema 10.5"

    Se $p_1, \ldots, p_k$ são os primos distintos que dividem $n$, então

    $$
    \varphi(n) = n \prod_{i=1}^{k} \left(1 - \frac{1}{p_i}\right).
    $$

??? prova "Ideia da prova"

    Para uma potência de primo, os números em $[1, p^e]$ que *não* são coprimos com $p^e$ são os múltiplos de $p$, que são $p^{e-1}$; logo $\varphi(p^e) = p^e - p^{e-1} = p^e(1 - 1/p)$. Além disso, $\varphi(ab) = \varphi(a)\varphi(b)$ quando $\mdc(a, b) = 1$: pelo teorema chinês do resto ([Seção 10.7](crt.md)), cada $x \bmod ab$ corresponde a um par $(x \bmod a, x \bmod b)$, e $x$ é coprimo com $ab$ se e somente se as duas coordenadas são coprimas com $a$ e $b$. Multiplicando sobre as potências de primos de $n$, sai a fórmula.

Para um único $n$, fatoramos por divisão até a raiz ([Seção 10.5](fatoracao.md)) e aplicamos $r \gets r - r/p$ para cada primo $p$, o que evita frações. Para todos os valores até $N$, um crivo faz a mesma conta: quando $p$ ainda tem $f[p] = p$, ele é primo, e aplicamos $f[k] \gets f[k] - f[k]/p$ em todos os seus múltiplos.

<a id="cod-phi" class="ancora"></a>

```cpp title="Código 10.8 · Função phi de Euler e redução de expoentes"
--8<-- "10-teoria-dos-numeros/phi.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt n} \text{ para um } n;\ \bigO{N \log \log N} \text{ para o crivo}$

**Memória:** $\bigO{N}$

</div>

!!! exemplo "Exemplo: Contagem por MDC"

    Quantos $1 \le k \le n$ têm $\mdc(k, n) = d$? Escrevendo $k = d k'$, a condição vira $\mdc(k', n/d) = 1$ com $k' \le n/d$: são $\varphi(n/d)$ valores. Somando sobre todos os divisores, obtemos a identidade $\sum_{d \mid n} \varphi(d) = n$. Esse raciocínio resolve CF *Same GCDs*.

## Teorema de Euler e redução de expoentes

!!! teorema "Teorema 10.6 (Euler)"

    Se $\mdc(a, m) = 1$, então $a^{\varphi(m)} \equiv 1 \Mod{m}$.

??? prova "Demonstração"

    É a prova do pequeno teorema de Fermat ([Seção 10.3](modular.md)), trocando $1, \ldots, p-1$ pelos $\varphi(m)$ números $r_1, \ldots, r_{\varphi(m)}$ coprimos com $m$: multiplicados por $a$, eles continuam distintos e coprimos com $m$, então são uma permutação dos mesmos valores. Logo $a^{\varphi(m)} \prod r_i \equiv \prod r_i$, e o produto pode ser cancelado por ser coprimo com $m$.

Fermat é o caso $m = p$. A consequência prática é a **redução de expoentes**: se $\mdc(a, m) = 1$, então $a^e \equiv a^{e \bmod \varphi(m)} \Mod{m}$. Isso permite calcular $a^{b^c} \bmod m$ (CSES *Exponentiation II*, com $m$ primo): reduza $b^c$ módulo $\varphi(m) = m - 1$ primeiro.

**Sem a hipótese de coprimos.** Quando $\mdc(a, m) \ne 1$, vale o *teorema de Euler generalizado*:

$$
a^e \equiv a^{\varphi(m) + (e \bmod \varphi(m))} \Mod{m}
\qquad \text{para } e \ge \log_2 m.
$$

A condição sobre $e$ é necessária (para $e$ pequeno, use $e$ direto). Como $\varphi(m) \ge \log_2 m$ sempre que $m > 2$, basta usar a forma reduzida quando $e \ge \varphi(m)$, que é o que a função `pot_expoente_grande` faz enquanto lê o expoente, dígito a dígito. Aplicada repetidamente ($m$, $\varphi(m)$, $\varphi(\varphi(m))$, …, que chega a 1 em $\bigO{\log m}$ passos), ela calcula torres de potências como $a_1^{a_2^{a_3^{\cdots}}} \bmod m$ (CF *Power Tower*).

!!! cuidado "Cuidado"

    A redução é módulo $\varphi(m)$, *não* módulo $m$: calcular $b^c \bmod m$ e usar como expoente é um erro comum. Com $m$ primo, reduza módulo $m - 1$, e lembre que $a \equiv 0$ é um caso à parte.

<!-- apostila:fim -->

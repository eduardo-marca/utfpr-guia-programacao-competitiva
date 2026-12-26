# Funções multiplicativas e inversão de Möbius

<!-- apostila:inicio -->

!!! definicao "Definição 10.11"

    Uma função $f$ dos inteiros positivos é **multiplicativa** se $f(1) = 1$ e $f(ab) = f(a) f(b)$ sempre que $\mdc(a, b) = 1$.

Uma função multiplicativa fica determinada pelos valores nas potências de primos: $f(p_1^{e_1} \cdots p_k^{e_k}) = f(p_1^{e_1}) \cdots f(p_k^{e_k})$. São exemplos $\varphi$ ([Seção 10.6](phi.md)), o número de divisores $d(n)$ e a soma dos divisores $\sigma(n)$ ([Seção 10.5](fatoracao.md)). Por isso todas podem ser calculadas para $1..n$ num crivo linear, que visita cada número a partir do seu menor fator primo.

!!! definicao "Definição 10.12"

    A **função de Möbius** é $\mu(1) = 1$, $\mu(n) = 0$ se $n$ tem um fator primo repetido e $\mu(n) = (-1)^k$ se $n$ é produto de $k$ primos distintos.

Sua propriedade fundamental é

$$
\sum_{d \mid n} \mu(d) = [n = 1],
$$

pois, se $n > 1$ tem $k \ge 1$ primos distintos, os divisores sem quadrados se agrupam pelo número $i$ de primos, e $\sum_i \binom{k}{i} (-1)^i = 0$. É a inclusão-exclusão ([Seção 11.4](../11-combinatoria-e-probabilidade/inclusao-exclusao.md)) sobre os primos de $n$.

!!! teorema "Teorema 10.13 (Inversão de Möbius)"

    Se $g(n) = \sum_{d \mid n} f(d)$ para todo $n$, então $f(n) = \sum_{d \mid n} \mu(d)\, g(n/d)$.

**Como usar.** O truque mais comum é trocar a condição $[\mdc(x, y) = 1]$ por $\sum_{d \mid \mdc(x, y)} \mu(d)$ e inverter a ordem das somas. Por exemplo, o número de pares $1 \le x, y \le n$ com $\mdc(x, y) = 1$ é

$$
\sum_{x, y \le n} \sum_{d \mid x,\, d \mid y} \mu(d)
= \sum_{d = 1}^{n} \mu(d) \left\lfloor \frac{n}{d} \right\rfloor^2,
$$

pois há $\floor{n/d}$ múltiplos de $d$ até $n$. Do mesmo jeito, contar pares coprimos num vetor (Counting Coprime Pairs, CSES) é somar $\mu(d) \binom{c_d}{2}$, em que $c_d$ é quantos elementos são múltiplos de $d$.

**Somas com $\floor{n/i}$.** Somas como a acima têm um fator $\floor{n/i}$ que assume poucos valores: para $i \le \sqrt n$ há no máximo $\sqrt n$ valores de $i$, e para $i > \sqrt n$ o quociente é menor que $\sqrt n$. Os $i$ com o mesmo quociente $q = \floor{n/l}$ formam um bloco contínuo $[l, r]$, com $r = \floor{n/q}$. Percorrendo os $\bigO{\sqrt n}$ blocos e usando somas de prefixo do outro fator (como $\mu$), a soma custa $\bigO{\sqrt n}$. O mesmo vale para $\sum_{i \le n} d(i) = \sum_{d \le n} \floor{n/d}$ (cada $d$ divide $\floor{n/d}$ números até $n$).

<a id="cod-mobius" class="ancora"></a>

```cpp title="Código 10.14 · Função de Möbius e blocos de ⌊n/i⌋"
--8<-- "10-teoria-dos-numeros/mobius.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ (crivo)},\ \bigO{\sqrt n} \text{ por soma}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Sum of Divisors, CSES"

    Calcular $\sum_{i \le n} \sigma(i)$ para $n \le 10^{12}$. Trocando a ordem, cada $d$ contribui $d \cdot \floor{n/d}$. Num bloco $[l, r]$ com quociente $q$, a contribuição é $q \cdot (l + \cdots + r)$, uma progressão aritmética: $\bigO{\sqrt n}$ no total (com as contas módulo $10^9+7$).

!!! cuidado "Cuidado"

    No laço dos blocos, $r = n / (n / l)$ usa a divisão inteira duas vezes; com $n$ até $10^{12}$, use `long long` em $l$ e $r$. Ao multiplicar o tamanho do bloco pelo quociente e por somas de prefixo, os produtos passam de $10^{18}$: reduza módulo o primo do problema.

<!-- apostila:fim -->

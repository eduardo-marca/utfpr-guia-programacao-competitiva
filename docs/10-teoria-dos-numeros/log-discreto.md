# Logaritmo discreto e raízes primitivas

<!-- apostila:inicio -->

## Ordem multiplicativa e raízes primitivas

!!! definicao "Definição 10.9"

    Se $\mdc(a, m) = 1$, a **ordem** de $a$ módulo $m$ é o menor $t > 0$ com $a^t \equiv 1 \Mod{m}$. Uma **raiz primitiva** módulo $m$ é um $g$ de ordem $\varphi(m)$: suas potências $g^0, g^1, \ldots, g^{\varphi(m)-1}$ passam por todos os coprimos com $m$.

Pelo teorema de Euler, $a^{\varphi(m)} \equiv 1$, e as potências de $a$ se repetem com período igual à ordem; logo a ordem *divide* $\varphi(m)$. Isso dá um algoritmo: comece com $t = \varphi(m)$ e, para cada primo $q$ que divide $t$, divida $t$ por $q$ enquanto $a^{t/q} \equiv 1$. Pela mesma razão, $g$ é raiz primitiva se e só se $g^{\varphi(m)/q} \not\equiv 1$ para todo primo $q \mid \varphi(m)$.

!!! teorema "Teorema 10.10"

    Existe raiz primitiva módulo $m$ se e somente se $m$ é $1$, $2$, $4$, $p^k$ ou $2p^k$, com $p$ primo ímpar. Em particular, todo primo tem raiz primitiva.

Não há fórmula para uma raiz primitiva, mas a menor é sempre pequena na prática (para os primos até $10^9$, poucas dezenas), então testamos $g = 1, 2, 3, \ldots$ Para $998244353$, a raiz usual é $3$, o que será usado na NTT ([Seção 12.7](../12-matrizes-e-polinomios/ntt.md)).

## Logaritmo discreto (baby-step giant-step)

**Problema.** Achar o menor $x \ge 0$ com $a^x \equiv b \Mod{m}$. Testar $x = 0, 1, 2, \ldots$ custa $\bigO{m}$.

!!! ideia "Ideia principal"

    Com $n = \lceil \sqrt m \rceil$, escreva $x = i n + j$ com $0 \le j < n$. A equação vira $a^j \equiv b \cdot (a^{-n})^i$. Guarde numa tabela de hash os $n$ valores $a^j$ (*passos de bebê*) e percorra $i = 0, 1, \ldots, n$ calculando $b \cdot (a^{-n})^i$ (*passos de gigante*) até achar um valor da tabela.

Se existe solução, existe uma menor que $\varphi(m) < m \le n^2$, então os $n + 1$ passos de gigante bastam. Para obter o *menor* $x$, percorremos $i$ em ordem crescente e guardamos, para cada valor, o menor $j$. O custo é $\bigO{\sqrt m}$ operações com a tabela de hash.

Isso exige $\mdc(a, m) = 1$ (para existir $a^{-n}$). Se $g = \mdc(a, m) > 1$, para $x \ge 1$ a equação implica $g \mid b$ (senão, só $x = 0$ pode servir, se $b \equiv 1$), e dividindo tudo por $g$ obtemos $\frac{a}{g} a^{x-1} \equiv \frac{b}{g} \Mod{\frac{m}{g}}$: uma equação do mesmo tipo com um coeficiente na frente e módulo menor. Repetimos até $a$ e o módulo ficarem coprimos (no máximo $\log_2 m$ vezes), testando em cada etapa se o $x$ atual já resolve.

<a id="cod-log-discreto" class="ancora"></a>

```cpp title="Código 10.12 · Logaritmo discreto (baby-step giant-step)"
--8<-- "10-teoria-dos-numeros/log-discreto.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt m}$

**Memória:** $\bigO{\sqrt m}$

</div>

**Raiz $k$-ésima discreta.** Para resolver $x^k \equiv a \Mod{p}$ com $p$ primo, escreva $x = g^y$ com $g$ raiz primitiva: a equação vira $(g^k)^y \equiv a$, um logaritmo discreto. Todas as raízes são obtidas somando múltiplos de $\frac{p-1}{\mdc(k, p-1)}$ a $y$.

<a id="cod-raiz-primitiva" class="ancora"></a>

```cpp title="Código 10.13 · Ordem multiplicativa, raiz primitiva e raiz k-ésima"
--8<-- "10-teoria-dos-numeros/raiz-primitiva.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt m} \text{ (fatoração de } \varphi(m) \text{)}$

**Memória:** $\bigO{\sqrt m}$

</div>

!!! cuidado "Cuidado"

    Com $m$ até $10^9$, os produtos cabem em `long long`. Para módulos até $10^{18}$, troque as multiplicações por `__int128` e a fatoração de $\varphi(m)$ pelo rho de Pollard.

<!-- apostila:fim -->

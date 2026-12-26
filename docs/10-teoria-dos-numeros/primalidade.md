# Primalidade e fatoração rápida

<!-- apostila:inicio -->

**Problema.** Decidir se $n \le 10^{18}$ é primo. A divisão até a raiz faz $10^9$ divisões, lento demais com muitos números.

**Teste de Fermat.** Pelo pequeno teorema de Fermat, se $a^{n-1} \not\equiv 1 \Mod{n}$ para algum $a$, então $n$ é composto; $a$ é uma *testemunha*. O contrário não vale: há compostos, os **números de Carmichael** (o menor é $561 = 3 \cdot 11 \cdot 17$), com $a^{n-1} \equiv 1$ para todo $a$ coprimo com $n$.

**Miller-Rabin.** Escreva $n - 1 = d \cdot 2^s$ com $d$ ímpar. Se $n$ é primo, as únicas raízes quadradas de 1 módulo $n$ são $\pm 1$. Então, na sequência

$$
a^d,\ a^{2d},\ a^{4d},\ \ldots,\ a^{2^s d} = a^{n-1} \pmod{n},
$$

cada termo é o quadrado do anterior, e o último é 1: ou a sequência já começa em 1, ou o termo antes do primeiro 1 é $-1$. Se isso falha para algum $a$, $n$ é composto. Ao contrário do teste de Fermat, para todo composto ímpar pelo menos $3/4$ das bases são testemunhas.

!!! teorema "Teorema 10.8"

    Para $n < 2^{64}$, testar as bases $2$, $325$, $9375$, $28178$, $450775$, $9780504$ e $1795265022$ decide a primalidade sem erro.

Esse conjunto de bases foi encontrado por busca computacional (J. Sinclair). Outra opção usual e determinística para 64 bits são os 12 primeiros primos como bases. Bases que são múltiplas de $n$ são puladas; por isso o código trata os primos pequenos antes.

<a id="cod-miller-rabin" class="ancora"></a>

```cpp title="Código 10.10 · Teste de primalidade de Miller-Rabin (64 bits)"
--8<-- "10-teoria-dos-numeros/miller-rabin.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{k \log n} \text{ multiplicações de 128 bits}, \text{com } k = 7$

**Memória:** $\bigO{1}$

</div>

!!! cuidado "Cuidado"

    Com $n$ até $10^{18}$, $a \cdot b \bmod n$ estoura `long long`. Use `__uint128_t` (como no código) ou a multiplicação lenta por somas, que custa um fator $\log$ a mais.

## Rho de Pollard

**Problema.** Fatorar $n \le 10^{18}$. A divisão até a raiz ([Código 10.7](fatoracao.md#cod-fatoracao)) faz até $10^9$ divisões.

!!! ideia "Ideia principal"

    Seja $p$ o menor fator primo de $n$ (desconhecido). Gere uma sequência pseudoaleatória $x_{i+1} = x_i^2 + c \bmod n$. Olhada módulo $p$, ela só tem $p$ valores possíveis, então se repete depois de cerca de $\sqrt p$ termos (paradoxo do aniversário). Quando $x_i \equiv x_j \Mod{p}$ com $x_i \neq x_j$, o número $\mdc(|x_i - x_j|, n)$ é um divisor não trivial de $n$, achado sem conhecer $p$.

Como a sequência módulo $p$ é determinada pelo termo anterior, ao se repetir ela entra num ciclo (o desenho de um $\rho$, daí o nome). Para detectar o ciclo sem guardar os termos, usamos o algoritmo de Floyd: uma *tartaruga* $x$ anda um passo por vez e uma *lebre* $y$ anda dois; dentro do ciclo, a distância entre elas diminui um a cada passo, e elas se encontram (módulo $p$) depois de $\bigO{\sqrt p}$ passos. Como $p \le \sqrt n$, o custo esperado é $\bigO{n^{1/4}}$ passos, cerca de $3 \cdot 10^4$ para $n = 10^{18}$.

Dois detalhes deixam o código rápido e robusto: o mdc, mais caro que uma multiplicação, é calculado só a cada 40 passos sobre o *produto* das diferenças (se algum fator compartilha $p$ com $n$, o produto também compartilha); e, se a sequência fechar o ciclo módulo $n$ sem achar nada ($x = y$), trocamos a constante $c$. Para fatorar por completo, testamos a primalidade com Miller-Rabin e aplicamos o rho recursivamente aos dois divisores encontrados.

<a id="cod-pollard" class="ancora"></a>

```cpp title="Código 10.11 · Fatoração com o rho de Pollard"
--8<-- "10-teoria-dos-numeros/pollard.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^{1/4} \log n} \text{ esperado por fator}$

**Memória:** $\bigO{\log n}$

</div>

!!! dica "Dica"

    Para muitos números até $10^7$, o crivo linear com o menor fator primo ([Código 10.5](crivo.md#cod-crivo)) é mais simples e mais rápido. O rho vale a pena quando os números passam de $10^{12}$ ou são poucos e grandes.

<!-- apostila:fim -->

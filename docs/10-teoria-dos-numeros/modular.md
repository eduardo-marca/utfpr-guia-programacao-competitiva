# Aritmética modular

<!-- apostila:inicio -->

Escrevemos $a \equiv b \Mod{m}$ quando $m \mid a - b$, isto é, quando $a$ e $b$ deixam o mesmo resto na divisão por $m$. Congruências podem ser somadas, subtraídas e multiplicadas:

$$
\begin{aligned}
(a + b) \bmod m &= \big((a \bmod m) + (b \bmod m)\big) \bmod m, \\
(a \cdot b) \bmod m &= \big((a \bmod m) \cdot (b \bmod m)\big) \bmod m,
\end{aligned}
$$

o que permite reduzir a cada operação e manter os números pequenos. Os módulos mais comuns em problemas são $10^9 + 7$ e $998\,244\,353$, ambos primos e menores que $2^{30}$: o produto de dois restos cabe em `long long`.

!!! cuidado "Cuidado"

    -   Em C++, o resto de um negativo é negativo: `-7 % 3 == -1`. Depois de uma subtração, use `((x % m) + m) % m`.

    -   Reduza *antes* de multiplicar: `a * b % m` com $a, b < m \approx 10^9$ cabe em `long long`; com $m \approx 10^{18}$, use `__int128`.

    -   A divisão *não* pode ser feita com `/`: $(a / b) \bmod m \ne (a \bmod m) / (b \bmod m)$. É preciso o inverso modular.

**Exponenciação rápida.** Para $a^e \bmod m$ com $e$ grande, usamos a exponenciação rápida do [Código 4.8](../04-paradigmas/divisao-conquista.md#cod-exponenciacao): $\bigO{\log e}$ multiplicações.

## Inverso modular

O **inverso** de $a$ módulo $m$ é um $x$ com $ax \equiv 1 \Mod{m}$; dividir por $a$ é multiplicar por $x$. Ele existe se e somente se $\mdc(a, m) = 1$, e há duas formas de calculá-lo:

-   **Euclides estendido**: de $ax + my = 1$ vem $ax \equiv 1 \Mod{m}$. Funciona para qualquer $m$, desde que $\mdc(a, m) = 1$.

-   **Pequeno teorema de Fermat**: se $m = p$ é primo, $a^{-1} \equiv a^{p-2} \Mod{p}$, calculado com exponenciação rápida.

!!! teorema "Teorema 10.2 (Pequeno teorema de Fermat)"

    Se $p$ é primo e $p \nmid a$, então $a^{p-1} \equiv 1 \Mod{p}$.

??? prova "Demonstração"

    Os números $a, 2a, \ldots, (p-1)a$ são distintos módulo $p$ (se $ia \equiv ja$, então $p \mid (i - j)a$ e, como $p \nmid a$, $p \mid i - j$, logo $i = j$) e nenhum é $0$. Então são uma permutação de $1, 2, \ldots, p - 1$ módulo $p$, e multiplicando todos: $a^{p-1} (p-1)! \equiv (p-1)! \Mod{p}$. Como $(p-1)!$ não é múltiplo de $p$, pode ser cancelado.

Multiplicando $a^{p-1} \equiv 1$ por $a^{-1}$, obtemos $a^{p-2} \equiv a^{-1}$. O teorema também reduz expoentes: $a^e \equiv a^{e \bmod (p-1)} \Mod{p}$ quando $p \nmid a$ (CSES *Exponentiation II*).

**Inversos de $1$ a $n$ em $\bigO{n}$.** Escrevendo $p = \floor{p / i} \cdot i + (p \bmod i)$ e reduzindo módulo $p$: $\floor{p/i} \cdot i \equiv -(p \bmod i)$; multiplicando por $i^{-1} \cdot (p \bmod i)^{-1}$ obtemos $i^{-1} \equiv -\floor{p/i} \cdot (p \bmod i)^{-1}$, e como $p \bmod i < i$, os inversos saem em ordem crescente.

<a id="cod-inverso" class="ancora"></a>

```cpp title="Código 10.3 · Inverso modular por Euclides estendido e inversos de 1..n"
--8<-- "10-teoria-dos-numeros/inverso.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log m} \text{ por inverso; } \bigO{n} \text{ para } 1..n$

**Memória:** $\bigO{n}$

</div>

## Inteiro modular

Em problemas com muitas contas módulo um primo, é cômodo ter um tipo que reduz automaticamente a cada operação. O [Código 10.4](#cod-mint) define `Mint`, com as quatro operações, exponenciação e impressão. Basta trocar `ll` por `Mint` nas variáveis que guardam respostas.

<a id="cod-mint" class="ancora"></a>

```cpp title="Código 10.4 · Inteiro modular (Mint)"
--8<-- "10-teoria-dos-numeros/mint.cpp"
```

```cpp title="Exemplo de uso do Mint"
Mint a = 3, b = 5;
Mint c = (a + b) * a / b;     // 8 * 3 / 5, com o inverso de 5
cout << c << ' ' << Mint(2).pow(100) << '\n';
```

!!! dica "Dica"

    Cada divisão do `Mint` custa uma exponenciação ($\bigO{\log MOD}$). Num laço quente, pré-calcule os inversos necessários (como os fatoriais inversos do [Capítulo 11](../11-combinatoria-e-probabilidade/index.md)).

<!-- apostila:fim -->

## Exemplos e detalhes

### Armadilhas com inversos

- `inverse(0)` não existe em nenhum módulo maior que 1.
- Se `gcd(a,m)>1`, não tente "dividir" uma congruência por `a`; primeiro reduza pelo MDC, como em [Equações Inteiras](euclides-estendido.md).
- Sob módulo primo `p`, `fact[n]` não tem inverso quando `n ≥ p`, pois contém um fator `p`.
- Um resultado modular deve ser normalizado após subtrações.

Sistemas com várias divisões ou condições de restos levam naturalmente ao [Teorema Chinês do Resto](crt.md).

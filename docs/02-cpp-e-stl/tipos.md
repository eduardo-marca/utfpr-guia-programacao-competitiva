# Tipos numéricos, overflow e precisão

<!-- apostila:inicio -->

| **Tipo** | **Bits** | **Faixa (aproximada)** | **Observação** |
|---|---|---|---|
| `int` | 32 | $\pm 2{,}1 \cdot 10^{9}$ | $2^{31}-1 = 2\,147\,483\,647$ |
| `unsigned` | 32 | $0$ a $4{,}2 \cdot 10^{9}$ | aritmética módulo $2^{32}$ |
| `long long` | 64 | $\pm 9{,}2 \cdot 10^{18}$ | $2^{63}-1$ |
| `unsigned long long` | 64 | $0$ a $1{,}8 \cdot 10^{19}$ | aritmética módulo $2^{64}$ |
| `__int128` | 128 | $\pm 1{,}7 \cdot 10^{38}$ | só no GCC |
| `double` | 64 | até $10^{308}$, 15–16 dígitos | ponto flutuante |
| `long double` | 80 | 18–19 dígitos significativos | no GCC em x86 |

**Overflow.** Quando um resultado não cabe no tipo, ocorre **overflow**: com tipos com sinal, o comportamento é indefinido e, na prática, o valor “dá a volta” e fica sem sentido. É uma das causas mais comuns de **WA**.

-   Se os valores chegam a $10^9$, qualquer soma de dois deles ou produto já não cabe em `int`: use `long long`.

-   A conta é feita no tipo dos operandos, *não* no tipo da variável que recebe o resultado. Em `long long x = a * b;` com `a` e `b` do tipo `int`, o produto é calculado em `int` e estoura antes de ser convertido. Escreva `1LL * a * b` ou declare `a` e `b` como `long long`.

-   Constantes também têm tipo: `1 << 40` estoura; o correto é `1LL << 40`.

-   Na dúvida, use `long long` em tudo: o custo é pequeno.

Para produtos de dois números de até $10^{18}$ (por exemplo, em aritmética modular com módulo grande), o resultado intermediário precisa de 128 bits. O GCC oferece o tipo `__int128`, mas `cin` e `cout` não sabem lê-lo nem imprimi-lo:

<a id="cod-int128" class="ancora"></a>

```cpp title="Código 2.2 · Conversão entre __int128 e string"
--8<-- "02-cpp-e-stl/int128.cpp"
```

**Divisão e resto de negativos.** Em C++, a divisão inteira arredonda *em direção a zero* e o resto tem o sinal do dividendo: `-7 / 2 == -3` e `-7 % 2 == -1`. Em matemática, porém, $\floor{-7/2} = -4$ e $-7 \bmod 2 = 1$. Isso causa erros em aritmética modular com valores negativos e em coordenadas negativas. As funções abaixo dão o resultado matemático:

<a id="cod-divisao" class="ancora"></a>

```cpp title="Código 2.3 · Piso, teto e resto não negativo"
--8<-- "02-cpp-e-stl/divisao.cpp"
```

!!! dica "Dica"

    Para números positivos, o teto de $a/b$ é `(a + b - 1) / b`. Essa fórmula aparece o tempo todo (“quantos grupos de $b$ são necessários para $a$ itens?”), mas só vale para $a \ge 0$ e $b > 0$.

**Ponto flutuante.** Números como $0{,}1$ não têm representação exata em binário, então `0.1 + 0.2 == 0.3` é `false`. Nunca compare reais com `==`; use uma tolerância `EPS`:

```cpp
const double EPS = 1e-9;
bool iguais(double a, double b) { return fabs(a - b) < EPS; }
bool menor(double a, double b) { return a < b - EPS; }
```

Prefira inteiros sempre que possível (por exemplo, compare $a/b < c/d$ como $a \cdot d < c \cdot b$ para $b, d > 0$) e, quando precisar de reais, use `long double` se a precisão de `double` não for suficiente. O [Capítulo 15](../15-geometria/index.md) discute precisão em detalhes.

<!-- apostila:fim -->

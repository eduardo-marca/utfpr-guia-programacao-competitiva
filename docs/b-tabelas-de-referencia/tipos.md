# Limites dos tipos numéricos

<!-- apostila:inicio -->

<a id="tab-tipos" class="ancora"></a>**Tabela B.2.** Valores máximos e precisão dos tipos numéricos (GCC, x86-64). Os tipos com sinal vão de $-2^{k-1}$ a $2^{k-1}-1$.
{ .legenda }

| **Tipo** | **Máximo** | **Aproximação** |
|---|---|---|
| `int` | $2^{31}-1 = 2\,147\,483\,647$ | $2{,}1 \cdot 10^{9}$ |
| `unsigned` | $2^{32}-1 = 4\,294\,967\,295$ | $4{,}2 \cdot 10^{9}$ |
| `long long` | $2^{63}-1 = 9\,223\,372\,036\,854\,775\,807$ | $9{,}2 \cdot 10^{18}$ |
| `unsigned long long` | $2^{64}-1 = 18\,446\,744\,073\,709\,551\,615$ | $1{,}8 \cdot 10^{19}$ |
| `__int128` | $2^{127}-1$ | $1{,}7 \cdot 10^{38}$ |
| `float` | 6–7 dígitos significativos | $3{,}4 \cdot 10^{38}$ |
| `double` | 15–16 dígitos; inteiros exatos até $2^{53}$ | $1{,}8 \cdot 10^{308}$ |
| `long double` | 18–19 dígitos; inteiros exatos até $2^{64}$ | $1{,}2 \cdot 10^{4932}$ |

**Valores de “infinito”.**

-   `const int INF = 1e9;`: a soma de dois `INF` ainda cabe em `int`.

-   `const ll INF = 1e18;`: a soma de dois `INF` ainda cabe em `long long`; o produto, não.

-   `memset(d, 0x3f, sizeof d)` preenche cada `int` com `0x3f3f3f3f` $\approx 1{,}06 \cdot 10^9$, que funciona como infinito e cuja soma com ele mesmo não estoura.

-   `INT_MAX`, `LLONG_MAX` e `numeric_limits<T>::max()` dão os máximos exatos, mas *qualquer* soma com eles estoura.

Detalhes sobre overflow, divisão de negativos e precisão de ponto flutuante estão na [Seção 2.2](../02-cpp-e-stl/tipos.md).

<!-- apostila:fim -->

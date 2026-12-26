# Números úteis

<!-- apostila:inicio -->

**Primos.** Primos para módulos, hashing e NTT ([Seção 12.7](../12-matrizes-e-polinomios/ntt.md)); a raiz primitiva é a usada pela NTT e pelo logaritmo discreto.

<a id="tab-primos" class="ancora"></a>**Tabela B.3.** Primos úteis.
{ .legenda }

| **Primo** | **Forma** | **Uso** |
|---|---|---|
| $10^9 + 7$, $10^9 + 9$ | raiz primitiva 5 e 13 | módulo usual; hash duplo |
| $998\,244\,353$ | $119 \cdot 2^{23} + 1$, raiz 3 | NTT até $2^{23}$ |
| $167\,772\,161$ | $5 \cdot 2^{25} + 1$, raiz 3 | NTT (Garner) |
| $469\,762\,049$ | $7 \cdot 2^{26} + 1$, raiz 3 | NTT (Garner) |
| $754\,974\,721$ | $45 \cdot 2^{24} + 1$, raiz 11 | NTT |
| $2^{61} - 1$ | primo de Mersenne | hash de strings |
| $10^{18} + 3$, $10^{18} + 9$ |  | módulo de 64 bits |

**Primos perto de $10^k$, quantidade de primos e divisores.** A [Tabela B.4](#tab-primos-potencias) dá o primo mais próximo de $10^k$ de cada lado, a quantidade $\pi(10^k)$ de primos até $10^k$ (útil para dimensionar o vetor de primos de um crivo) e o maior número de divisores de um inteiro $\le 10^k$. Este último limita, por exemplo, quantas vezes um laço sobre os divisores de $n$ roda: para $n \le 10^9$, no máximo 1344 vezes, e não $\sqrt{n}$.

<a id="tab-primos-potencias" class="ancora"></a>**Tabela B.4.** Primos perto de $10^k$, $\pi(10^k)$ e o maior número de divisores de um inteiro até $10^k$.
{ .legenda }

| $k$ | **primo $< 10^k$** | **primo $> 10^k$** | $\pi(10^k)$ | **máx. divisores** | **atingido em** |
|---|---|---|---|---|---|
| 3 | $10^k - 3$ | $10^k + 9$ | 168 | 32 | 840 |
| 4 | $10^k - 27$ | $10^k + 7$ | 1 229 | 64 | 7 560 |
| 5 | $10^k - 9$ | $10^k + 3$ | 9 592 | 128 | 83 160 |
| 6 | $10^k - 17$ | $10^k + 3$ | 78 498 | 240 | 720 720 |
| 7 | $10^k - 9$ | $10^k + 19$ | 664 579 | 448 | 8 648 640 |
| 8 | $10^k - 11$ | $10^k + 7$ | 5 761 455 | 768 | 73 513 440 |
| 9 | $10^k - 63$ | $10^k + 7$ | 50 847 534 | 1 344 | 735 134 400 |
| 12 | $10^k - 11$ | $10^k + 39$ |  | 6 720 | 963 761 198 400 |
| 15 | $10^k - 11$ | $10^k + 37$ |  | 26 880 | 866 421 317 361 600 |
| 18 | $10^k - 11$ | $10^k + 3$ |  | 103 680 | 897 612 484 786 617 600 |

**Crescimento de sequências.** Até onde cada sequência cabe em cada tipo, para decidir entre calcular exatamente e calcular módulo um primo ([Capítulo 11](../11-combinatoria-e-probabilidade/index.md)).

<a id="tab-crescimento" class="ancora"></a>**Tabela B.5.** Maior índice cujo valor cabe em `int` e em `long long`, primeiros valores e potências de 2.
{ .legenda }

| **Sequência** | **cabe em `int` até** | **cabe em `long long` até** |
|---|---|---|
| fatorial $n!$ | $12! = 479\,001\,600$ | $20! \approx 2{,}4 \cdot 10^{18}$ |
| Catalan $C_n$ | $C_{19} \approx 1{,}8 \cdot 10^{9}$ | $C_{35} \approx 3{,}1 \cdot 10^{18}$ |
| Fibonacci $F_n$ ($F_1 = 1$) | $F_{46} \approx 1{,}8 \cdot 10^{9}$ | $F_{92} \approx 7{,}5 \cdot 10^{18}$ |
| binomial central $\binom{n}{\lfloor n/2 \rfloor}$ | $n = 33$ | $n = 66$ |
| Bell $B_n$ | $B_{15} \approx 1{,}4 \cdot 10^{9}$ | $B_{25} \approx 4{,}6 \cdot 10^{18}$ |
| partições $p(n)$ | $n = 121$ | $n = 405$ |

$C_0, C_1, \ldots = 1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796$; $B_0, B_1, \ldots = 1, 1, 2, 5, 15, 52, 203, 877, 4140$; $p(10) = 42$, $p(20) = 627$, $p(50) = 204\,226$.

$2^{10} = 1024 \approx 10^3$, $2^{20} \approx 1{,}05 \cdot 10^6$, $2^{30} \approx 1{,}07 \cdot 10^9$, $2^{40} \approx 1{,}1 \cdot 10^{12}$, $2^{60} \approx 1{,}15 \cdot 10^{18}$; $\log_2 10^5 \approx 17$, $\log_2 10^6 \approx 20$, $\log_2 10^9 \approx 30$, $\log_2 10^{18} \approx 60$.

<!-- apostila:fim -->

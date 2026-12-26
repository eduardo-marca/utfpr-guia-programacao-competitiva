# Fatoração e divisores

<!-- apostila:inicio -->

!!! teorema "Teorema 10.3 (Teorema fundamental da aritmética)"

    Todo inteiro $n \ge 2$ se escreve de forma única (a menos da ordem) como $n = p_1^{e_1} p_2^{e_2} \cdots p_k^{e_k}$, com $p_i$ primos distintos e $e_i \ge 1$.

**Divisão até $\sqrt n$.** Se $n$ é composto, tem um fator $\le \sqrt n$. Tentamos dividir por $d = 2, 3, 4, \ldots$ enquanto $d^2 \le n$, removendo cada fator encontrado tantas vezes quantas forem possíveis (assim, todo $d$ que divide $n$ nesse momento é primo). Se no fim sobrar $n > 1$, ele é um primo maior que a raiz original. Para $n \le 10^{12}$, são até $10^6$ divisões.

**Com o menor fator primo.** Para fatorar *muitos* números até $10^7$, pré-calcule $\mathit{spf}$ com o crivo linear ([Código 10.5](crivo.md#cod-crivo)) e divida repetidamente por $\mathit{spf}[x]$: cada passo pelo menos divide $x$ por 2, então são $\bigO{\log x}$ passos.

**Número e soma de divisores.** Todo divisor de $n = \prod p_i^{e_i}$ é da forma $\prod p_i^{f_i}$ com $0 \le f_i \le e_i$. Logo

$$
d(n) = \prod_i (e_i + 1), \qquad
\sigma(n) = \prod_i \big(1 + p_i + p_i^2 + \cdots + p_i^{e_i}\big)
= \prod_i \frac{p_i^{e_i + 1} - 1}{p_i - 1}.
$$

Por exemplo, $360 = 2^3 \cdot 3^2 \cdot 5$ tem $4 \cdot 3 \cdot 2 = 24$ divisores, e a soma deles é $15 \cdot 13 \cdot 6 = 1170$.

**Enumerar divisores.** Os divisores vêm em pares $(d, n/d)$ com $d \le \sqrt n$: percorra $d$ até a raiz e guarde os dois. Para listá-los em ordem, junte os pequenos com os grandes invertidos.

<a id="cod-fatoracao" class="ancora"></a>

```cpp title="Código 10.7 · Fatoração, número e soma de divisores, lista de divisores"
--8<-- "10-teoria-dos-numeros/fatoracao.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt n} \text{ (ou } \bigO{\log n} \text{ com } \mathit{spf}\text{)}$

**Memória:** $\bigO{\log n}$

</div>

!!! dica "Dica"

    O número de divisores cresce devagar: nenhum $n \le 10^9$ tem mais de $1344$ divisores, e nenhum $n \le 10^{18}$ tem mais de $103\,680$. Isso justifica algoritmos que percorrem todos os divisores de $n$. Para contar os divisores de todos os números até $n$ de uma vez, use a ideia do crivo: para cada $d$, some 1 em todos os múltiplos de $d$ ($\bigO{n \log n}$, pois $\sum n/d = \bigO{n \log n}$).

!!! cuidado "Cuidado"

    Na divisão até a raiz, use `d * d <= n` com `ll`, e não `d <= sqrt(n)` (erros de ponto flutuante). Para $n$ até $10^{18}$, a divisão até a raiz é lenta demais: é preciso o rho de Pollard ([Seção 10.8](primalidade.md)).

<!-- apostila:fim -->

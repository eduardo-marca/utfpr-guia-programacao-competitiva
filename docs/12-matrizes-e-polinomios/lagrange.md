# Interpolação de Lagrange

<!-- apostila:inicio -->

**Problema.** Calcule $1^k + 2^k + \cdots + n^k$ módulo $10^9 + 7$, com $n \le 10^9$ e $k \le 10^6$ (CF *The Sum of the k-th Powers*). Somar termo a termo custa $\bigO{n \log k}$.

!!! ideia "Ideia principal"

    Um polinômio de grau $d$ fica determinado por $d + 1$ pontos. Se sabemos que a resposta é um polinômio em $n$, calculamos alguns valores pequenos (por força bruta ou DP) e *avaliamos* o polinômio no $n$ pedido sem descobrir os seus coeficientes.

Dados $n$ pontos $(x_i, y_i)$ com os $x_i$ distintos, o único polinômio de grau menor que $n$ que passa por eles é

$$
P(X) = \sum_{i=0}^{n-1} y_i \prod_{j \ne i} \frac{X - x_j}{x_i - x_j}.
$$

!!! teorema "Lema 12.3"

    O polinômio acima passa pelos $n$ pontos e é o único de grau menor que $n$ com essa propriedade.

??? prova "Demonstração"

    O produto que multiplica $y_i$ vale 1 em $X = x_i$ e 0 em qualquer outro $x_j$, então $P(x_i) = y_i$. Se dois polinômios de grau menor que $n$ passam pelos mesmos $n$ pontos, a diferença tem grau menor que $n$ e $n$ raízes, logo é nula. Tudo vale módulo um primo, pois lá todo valor não nulo tem inverso.

Avaliar a fórmula custa $\bigO{n^2}$. Quando os pontos são $0, 1, \ldots, n - 1$, ela fica linear: o numerador de $y_i$ é o produto de um prefixo e de um sufixo de $(X - 0), (X - 1), \ldots$, e o denominador é $\prod_{j \ne i}(i - j) = i!\,(n - 1 - i)!\,(-1)^{n-1-i}$, com os inversos dos fatoriais calculados de uma vez.

<a id="cod-lagrange" class="ancora"></a>

```cpp title="Código 12.6 · Interpolação de Lagrange"
--8<-- "12-matrizes-e-polinomios/lagrange.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2} \text{ (geral)}, \bigO{n} \text{ (pontos consecutivos)}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Soma das potências"

    $S(n) = 1^k + \cdots + n^k$ é um polinômio de grau $k + 1$ em $n$: a diferença $S(n) - S(n-1) = n^k$ tem grau $k$, e cada “integração” discreta sobe o grau em um. Calcule $S(0), S(1), \ldots, S(k + 1)$ (são $k + 2$ pontos, com $\bigO{k \log k}$ potências) e chame `lagrange_consec` em $X = n$. Para $k = 1$, os pontos $(0, 0)$, $(1, 1)$ e $(2, 3)$ dão $S(n) = n(n+1)/2$.

!!! dica "Dica"

    Desconfie de polinômios escondidos: o número de pontos inteiros num triângulo que cresce, uma DP cujo parâmetro grande só entra como “quantidade de cópias”, somas de binomiais com $n$ fixo. Calcule os primeiros valores, confira o grau pelas diferenças finitas (as diferenças de ordem $d + 1$ são todas zero) e interpole.

!!! cuidado "Cuidado"

    É preciso ter $n \le p$ e os $x_i$ distintos *módulo* $p$. O ponto $X$ pode ser enorme: só $X \bmod p$ importa. Se o problema pedir os *coeficientes* do polinômio, resolva o sistema de Vandermonde com a eliminação gaussiana ([Código 12.3](gauss.md#cod-gauss-mod)), em $\bigO{n^3}$.

<!-- apostila:fim -->

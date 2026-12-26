# Matrizes e exponenciação de matrizes

<!-- apostila:inicio -->

**Problema.** Calcular o $n$-ésimo número de Fibonacci módulo $10^9 + 7$ com $n$ até $10^{18}$ (CSES *Fibonacci Numbers*). Iterar a recorrência $n$ vezes é impossível.

!!! ideia "Ideia principal"

    Um passo da recorrência é uma transformação *linear* do vetor de estado. Escreva-a como uma matriz $T$; $n$ passos são $T^n$, e a potência sai com exponenciação rápida em $\bigO{\log n}$ produtos de matrizes.

Para Fibonacci, o estado é $(F_{i}, F_{i-1})$:

$$
\begin{pmatrix} F_{i+1} \\ F_{i} \end{pmatrix} =
\begin{pmatrix} 1 & 1 \\ 1 & 0 \end{pmatrix}
\begin{pmatrix} F_{i} \\ F_{i-1} \end{pmatrix}
\quad\Longrightarrow\quad
\begin{pmatrix} F_{n+1} \\ F_{n} \end{pmatrix} =
\begin{pmatrix} 1 & 1 \\ 1 & 0 \end{pmatrix}^{n}
\begin{pmatrix} 1 \\ 0 \end{pmatrix}.
$$

Em geral, para $f(n) = c_1 f(n-1) + \cdots + c_k f(n-k)$, a **matriz companheira** $k \times k$ tem os coeficientes na primeira linha e uns na subdiagonal (que “empurram” o estado). O produto de matrizes $k \times k$ custa $\bigO{k^3}$, então o total é $\bigO{k^3 \log n}$.

O produto é *associativo*, e é isso que permite a exponenciação rápida ([Seção 4.5](../04-paradigmas/divisao-conquista.md)): $T^{2m} = (T^m)^2$. Ele *não* é comutativo: a ordem dos fatores importa.

**Contagem de caminhos.** Se $A$ é a matriz de adjacência de um grafo, $(A^k)[u][v]$ é o número de passeios de $u$ a $v$ com exatamente $k$ arestas (CSES *Graph Paths I*): por indução, um passeio de tamanho $k$ é um passeio de tamanho $k - 1$ até algum $w$ seguido da aresta $w \to v$, que é exatamente a definição do produto. Trocando $(+, \times)$ por $(\min, +)$, a mesma potência dá o *menor peso* de um passeio com exatamente $k$ arestas (CSES *Graph Paths II*); a associatividade continua valendo.

<a id="cod-matriz" class="ancora"></a>

```cpp title="Código 12.1 · Matrizes: produto, potência, recorrência linear e produto (min, +)"
--8<-- "12-matrizes-e-polinomios/matriz.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{k^3 \log n}$

**Memória:** $\bigO{k^2}$

</div>

!!! exemplo "Exemplo: Throwing Dice, CSES"

    O número de formas de obter soma $n$ lançando dados é $f(n) = f(n-1) + \cdots + f(n-6)$, com $f(0) = 1$ e $f(i) = 0$ para $i < 0$. Com os valores iniciais $f(0..5)$ calculados à mão (ou pela própria DP), `recorrencia({1,1,1,1,1,1}, f0, n)` responde para $n$ até $10^{18}$.

!!! dica "Dica"

    -   Termos constantes ($f(n) = f(n-1) + 5$) entram como uma coordenada extra do estado que vale sempre 1.

    -   Com muitas consultas de $T^{n}$ para o mesmo $T$, pré-calcule $T^{2^j}$ e multiplique o *vetor* (em vez da matriz) por elas: $\bigO{k^2 \log n}$ por consulta.

    -   O laço na ordem $i$-$l$-$j$ acessa a memória em sequência e é várias vezes mais rápido que a ordem $i$-$j$-$l$.

<!-- apostila:fim -->

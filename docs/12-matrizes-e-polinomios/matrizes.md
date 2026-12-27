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

## Recorrências pelo polinômio característico { #recorrencia }

**Problema.** Para $f(n) = c_1 f(n-1) + \cdots + c_k f(n-k)$, a matriz companheira custa $\bigO{k^3 \log n}$. Com $k = 1000$, isso é inviável. Mas a matriz é quase toda de zeros, e dá para aproveitar.

!!! ideia "Ideia principal"

    Trate $f(i)$ como se fosse a potência $x^i$. A recorrência vira a regra $x^k = c_1 x^{k-1} + \cdots + c_k$, que baixa o grau de qualquer polinômio. Calcule $x^n$ com exponenciação rápida, reduzindo sempre, até sobrar $r_0 + r_1 x + \cdots + r_{k-1} x^{k-1}$. Então $f(n) = r_0 f(0) + \cdots + r_{k-1} f(k-1)$.

**Por que funciona.** Troque, num polinômio, cada $x^i$ por $f(i)$. Usar a regra em $x^{i}$, com $i \ge k$, não muda o valor obtido, porque $f(i) = c_1 f(i-1) + \cdots + c_k f(i-k)$ é a própria recorrência. O polinômio $x^n$ tem valor $f(n)$, e o seu resto reduzido também. A regra é o mesmo que tomar o resto da divisão por $x^k - c_1 x^{k-1} - \cdots - c_k$, o **polinômio característico**.

**Passos.** Leia os bits de $n$ do mais alto ao mais baixo: eleve o resto atual ao quadrado e, se o bit for 1, multiplique por $x$. O quadrado tem grau até $2k - 2$, e reduzi-lo, do maior grau para o menor, custa $\bigO{k^2}$, assim como multiplicar.

<a id="cod-recorrencia" class="ancora"></a>

```cpp title="Código 12.2 · Recorrência linear pelo polinômio característico"
--8<-- "12-matrizes-e-polinomios/recorrencia.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{k^2 \log n}$

**Memória:** $\bigO{k}$

</div>

!!! exemplo "Exemplo: Fibonacci"

    A regra é $x^2 = x + 1$. Então $x^4 = (x + 1)^2 = x^2 + 2x + 1 = 3x + 2$ e $x^5 = 3x^2 + 2x = 5x + 3$. Logo $f(5) = 5 f(1) + 3 f(0) = 5$.

!!! dica "Dica"

    -   O código só soma e multiplica: não há divisão nem inverso. Por isso funciona com módulo que não é primo, como $10^9$, e com coeficientes que não são números. No K da primeira fase de 2022 (*Kalel, o Sapo Saltador*), eles são polinômios na energia gasta.

    -   Também não há subtração, então vale trocar $(+, \times)$ por $(\max, +)$: o mesmo código dá $f(n) = \max_j \big(f(n - j) + c_j\big)$ para $n$ enorme.

    -   Para $k$ da ordem de $10^5$, a multiplicação e a redução são feitas com NTT ([Seção 12.7](ntt.md)), em $\bigO{k \log k \log n}$.

!!! cuidado "Cuidado"

    Com $k = 1$, o polinômio reduzido é só uma constante, e multiplicar por $x$ é multiplicar por $c_1$. É um bom teste para a sua implementação. Se a matriz não é a de uma recorrência, como na contagem de passeios num grafo, continue com a potência de matrizes.

<!-- apostila:fim -->

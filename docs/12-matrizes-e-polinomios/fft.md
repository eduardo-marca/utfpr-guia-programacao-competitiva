# Transformada rápida de Fourier (FFT)

<!-- apostila:inicio -->

**Problema.** Multiplicar dois polinômios de grau $n$, isto é, calcular a **convolução**

$$
c_k = \sum_{i + j = k} a_i b_j \qquad (0 \le k \le 2n).
$$

O algoritmo ingênuo custa $\bigO{n^2}$. Convoluções aparecem em contagens: se $a_i$ e $b_j$ contam objetos de “tamanho” $i$ e $j$, então $c_k$ conta os pares de tamanho total $k$ (Apples and Bananas, CSES: quantos pares de pesos somam cada valor).

!!! ideia "Ideia principal"

    Um polinômio de grau $< n$ também é determinado pelos seus valores em $n$ pontos, e nessa representação a multiplicação é ponto a ponto: $\bigO{n}$. Escolhendo como pontos as *raízes $n$-ésimas da unidade*, passar de coeficientes para valores (e voltar) custa só $\bigO{n \log n}$, por divisão e conquista.

**A transformada.** Seja $n$ uma potência de 2 e $\omega = e^{2\pi i/n}$ (os complexos $\omega^0, \ldots, \omega^{n-1}$ são as $n$ raízes de $x^n = 1$). A *transformada discreta de Fourier* de $a$ é o vetor dos valores $A(\omega^k)$. Separando os coeficientes de índice par e ímpar,

$$
A(x) = A_0(x^2) + x\,A_1(x^2),
$$

e os quadrados das $n$ raízes são as $n/2$ raízes de ordem $n/2$, cada uma repetida duas vezes ($\omega^{k + n/2} = -\omega^k$). Então

$$
A(\omega^k) = A_0(\omega^{2k}) + \omega^k A_1(\omega^{2k}), \qquad
A(\omega^{k+n/2}) = A_0(\omega^{2k}) - \omega^k A_1(\omega^{2k}),
$$

e duas transformadas de tamanho $n/2$ dão a de tamanho $n$ com $n$ operações (as *borboletas*): $T(n) = 2T(n/2) + \bigO{n} = \bigO{n \log n}$, como no merge sort.

**A inversa.** Voltar dos valores para os coeficientes é a mesma transformada usando $\omega^{-1}$ no lugar de $\omega$ e dividindo tudo por $n$ (a matriz da transformada, com entradas $\omega^{jk}$, tem inversa $\frac1n \omega^{-jk}$).

**Versão iterativa.** Em vez da recursão, o código primeiro reordena o vetor pela *inversão dos bits* dos índices (a ordem em que as folhas da recursão aparecem) e depois combina blocos de tamanho $2, 4, 8, \ldots$, no próprio vetor. As raízes são calculadas diretamente com `cosl` e `sinl`, e não por multiplicações sucessivas, o que acumularia erro.

<a id="cod-fft" class="ancora"></a>

```cpp title="Código 12.8 · FFT com complexos e multiplicação de polinômios"
--8<-- "12-matrizes-e-polinomios/fft.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

!!! cuidado "Cuidado"

    -   A FFT com `double` tem erro de arredondamento: o resultado é exato (com `llround`) enquanto os coeficientes ficam abaixo de $10^{15}$, aproximadamente. Para produtos maiores ou módulo um primo, use a NTT.

    -   O tamanho é a menor potência de 2 $\ge$ `sz(a) + sz(b) - 1`: menor que isso, a convolução “dá a volta” (é cíclica).

**Aplicações.**

-   **Somas de pares:** com $a_x$ = número de elementos iguais a $x$, o quadrado do polinômio conta, para cada $s$, os pares com soma $s$.

-   **Correlação e casamento de padrões:** invertendo um dos vetores, a convolução calcula $\sum_i a_{i+k} b_i$ para todo deslocamento $k$ ao mesmo tempo (é o que pede Signal Processing, CSES). Para contar posições em que um padrão casa com um texto, faça uma convolução por letra (com indicadores “o texto tem a letra $\sigma$” e “o padrão tem $\sigma$”) e some; com curingas (`?`), use $\sum_i p_i t_{i+k} (p_i - t_{i+k})^2$, que se escreve com três convoluções e é zero exatamente nos casamentos.

-   **Inteiros grandes:** um número é um polinômio em $x = 10$; multiplique e propague os “vai um”.

<!-- apostila:fim -->

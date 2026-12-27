# Transformada numérica (NTT)

<!-- apostila:inicio -->

A FFT só usa duas propriedades de $\omega$: $\omega^n = 1$ e $\omega^{n/2} = -1$. Módulo um primo $p$, se $n$ divide $p - 1$, existe um elemento com essas propriedades: $g^{(p-1)/n}$, em que $g$ é uma raiz primitiva módulo $p$ ([Seção 10.9](../10-teoria-dos-numeros/log-discreto.md)). Trocando os complexos por inteiros módulo $p$, obtemos a **transformada numérica**: a mesma FFT, sem erro de arredondamento, que calcula a convolução módulo $p$.

Para tamanhos até $2^{k}$, o primo precisa ter a forma $c \cdot 2^k + 1$. O mais usado é $998244353 = 119 \cdot 2^{23} + 1$, com raiz primitiva $3$, que aceita resultados com até $2^{23} \approx 8 \cdot 10^6$ coeficientes; por isso tantos problemas pedem a resposta módulo $998244353$.

<a id="cod-ntt" class="ancora"></a>

```cpp title="Código 12.9 · NTT e multiplicação módulo 998244353"
--8<-- "12-matrizes-e-polinomios/ntt.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

**Módulo qualquer.** Se o problema pede o produto módulo $10^9 + 7$ (que não tem a forma $c \cdot 2^k + 1$ útil), calculamos a convolução *exata* e reduzimos no fim. Com coeficientes menores que $m \approx 10^9$ e $n \le 10^6$, cada coeficiente exato é menor que $n m^2 \approx 10^{24}$. Fazendo a NTT com três primos diferentes, cujo produto passa de $7 \cdot 10^{25}$, o teorema chinês do resto ([Seção 10.7](../10-teoria-dos-numeros/crt.md)) reconstrói o valor exato; a forma de Garner faz isso sem números maiores que $10^{18}$, e reduz módulo $m$ ao mesmo tempo.

<a id="cod-multiplica-mod" class="ancora"></a>

```cpp title="Código 12.10 · Multiplicação de polinômios com módulo qualquer (três NTTs)"
--8<-- "12-matrizes-e-polinomios/multiplica-mod.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n} \text{ (9 NTTs)}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Ordem de preferência na prova: NTT se o módulo for 998244353 (ou outro primo NTT); FFT com `double` se não houver módulo e o resultado for menor que $10^{15}$; três NTTs com CRT nos demais casos.

<!-- apostila:fim -->

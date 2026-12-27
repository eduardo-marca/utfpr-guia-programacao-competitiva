# Par de pontos mais próximo

<!-- apostila:inicio -->

**Problema.** Dados $n$ pontos, qual a menor distância entre dois deles (CSES *Minimum Euclidean Distance*, com $n = 2 \cdot 10^5$)?

!!! ideia "Ideia principal"

    Varra os pontos em ordem de $x$, mantendo a menor distância $d$ já encontrada. Ao chegar a um ponto $p$, só importam os pontos com $x \ge p.x - d$ (a *faixa*) e, entre eles, os com $y$ em $[p.y - d, p.y + d]$.

Os pontos da faixa ficam num `set` ordenado por $y$. Quando o $x$ de um ponto fica a mais de $d$ do atual, ele sai do conjunto (cada ponto entra e sai uma vez). Para $p$, percorremos o conjunto de $p.y - d$ até $p.y + d$.

!!! teorema "Lema 15.2"

    Nesse retângulo $d \times 2d$ há no máximo 8 pontos do conjunto.

??? prova "Demonstração"

    Divida o retângulo em 8 quadrados $\frac d2 \times \frac d2$. Dois pontos no mesmo quadrado estariam a distância no máximo $\frac{d}{\sqrt 2} < d$, mas todos os pontos já processados estão a distância pelo menos $d$ uns dos outros.

Então cada ponto examina $\bigO{1}$ candidatos, e o total é $\bigO{n \log n}$. Com coordenadas inteiras, tudo é feito com a distância ao quadrado; o $d$ usado para a faixa é arredondado para cima.

<a id="cod-par-proximo" class="ancora"></a>

```cpp title="Código 15.10 · Par de pontos mais próximo"
--8<-- "15-geometria/par-proximo.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

!!! nota "Observação"

    Há também uma solução por divisão e conquista ([Seção 4.5](../04-paradigmas/divisao-conquista.md)): separe pela mediana de $x$, resolva cada metade e combine olhando só a faixa central, ordenada por $y$. A complexidade é a mesma, e a varredura é mais curta de escrever.

<!-- apostila:fim -->

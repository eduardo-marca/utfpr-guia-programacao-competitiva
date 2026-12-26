# Euclides estendido e equações diofantinas

<!-- apostila:inicio -->

!!! teorema "Teorema 10.1 (Identidade de Bézout)"

    Para inteiros $a, b$ não ambos nulos, existem inteiros $x, y$ com $ax + by = \mdc(a, b)$. Além disso, $\mdc(a, b)$ é o menor positivo que pode ser escrito na forma $ax + by$.

O **algoritmo de Euclides estendido** encontra $x$ e $y$ junto com o MDC. Se $b = 0$, então $a \cdot 1 + 0 \cdot 0 = a$. Senão, a recursão devolve $x_1, y_1$ com $b x_1 + (a \bmod b) y_1 = g$. Como $a \bmod b = a - \floor{a/b} \cdot b$,

$$
b x_1 + \big(a - \floor{a/b}\, b\big) y_1 = g
\quad\Longrightarrow\quad
a \cdot y_1 + b \cdot \big(x_1 - \floor{a/b}\, y_1\big) = g,
$$

ou seja, $x = y_1$ e $y = x_1 - \floor{a/b}\, y_1$.

**Equações diofantinas lineares.** A equação $ax + by = c$ tem solução inteira se e somente se $g = \mdc(a, b)$ divide $c$ (todo $ax + by$ é múltiplo de $g$; e multiplicando a solução de Bézout por $c/g$ obtemos uma solução). Dada uma solução $(x_0, y_0)$, todas as outras são

$$
x = x_0 + k \frac{b}{g}, \qquad y = y_0 - k \frac{a}{g}, \qquad k \in \mathbb{Z}.
$$

Para encontrar, por exemplo, a solução com o menor $x \ge 0$, ajuste $k$ com divisão ([Código 2.3](../02-cpp-e-stl/tipos.md#cod-divisao)).

<a id="cod-euclides-estendido" class="ancora"></a>

```cpp title="Código 10.2 · Euclides estendido e equação diofantina"
--8<-- "10-teoria-dos-numeros/euclides-estendido.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log \min(a, b)}$

**Memória:** $\bigO{\log \min(a, b)}$

</div>

!!! exemplo "Exemplo: $7x + 5y = 3$"

    O estendido dá $7 \cdot (-2) + 5 \cdot 3 = 1$. Multiplicando por 3: $x_0 = -6$, $y_0 = 9$. As soluções são $x = -6 + 5k$, $y = 9 - 7k$; a com menor $x \ge 0$ é $k = 2$: $(4, -5)$, e de fato $28 - 25 = 3$.

!!! cuidado "Cuidado"

    Os coeficientes de Bézout satisfazem $|x| \le b$ e $|y| \le a$, mas multiplicá-los por $c / g$ pode estourar `long long`. Use `__int128` ([Código 2.2](../02-cpp-e-stl/tipos.md#cod-int128)) nas contas intermediárias quando $a$, $b$ e $c$ forem grandes.

<!-- apostila:fim -->

## Exemplos e detalhes

### Um exemplo completo

Para `a=30` e `b=18`, o MDC é 6. Uma execução devolve `x=-1` e `y=2`:

$$
30(-1)+18(2)=6
$$

Os coeficientes não são únicos. Se `(x,y)` resolve a identidade e `g=gcd(a,b)`, então:

$$
\left(x+t\frac{b}{g},\;y-t\frac{a}{g}\right)
$$

também resolve para todo inteiro `t`. Essa é exatamente a forma das soluções de uma equação diofantina linear.

### Outras equações inteiras

Algumas famílias merecem ser reconhecidas, mesmo quando não há uma fórmula universal simples:

- $x^2+y^2=z^2$ possui a parametrização de triplas pitagóricas, apresentada em [Fibonacci e Resultados Clássicos](fibonacci.md).
- Uma congruência quadrática $x^2\equiv a\pmod m$ é um problema diferente da equação linear: não se pode "dividir por x" sem conhecer `gcd(x,m)`.
- Sistemas com várias congruências lineares são combinados pelo [Teorema Chinês do Resto](crt.md).

!!! cuidado "Dividir uma congruência não é sempre válido"
    De `ac ≡ bc (mod m)`, só é permitido cancelar `c` quando `gcd(c,m)=1`. Caso contrário, você pode perder ou criar soluções. Reduza pelo MDC, como na seção anterior.

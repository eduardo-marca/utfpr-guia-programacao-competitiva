# Euclides estendido e equações diofantinas

<!-- apostila:inicio -->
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

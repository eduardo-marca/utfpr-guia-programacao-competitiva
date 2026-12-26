# Probabilidade e valor esperado

<!-- apostila:inicio -->

Num experimento com resultados *equiprováveis*, a probabilidade de um evento é (casos favoráveis) / (casos possíveis), então probabilidade discreta é, em grande parte, contagem. O **valor esperado** de uma variável $X$ é a média ponderada $E[X] = \sum_x x \cdot P(X = x)$.

!!! teorema "Teorema 11.6 (Linearidade da esperança)"

    Para quaisquer variáveis $X$ e $Y$ (independentes ou não) e constantes $a$, $b$: $E[aX + bY] = a\,E[X] + b\,E[Y]$.

O “independentes ou não” é o que torna o teorema tão útil.

**Variáveis indicadoras.** Para contar o número esperado de “coisas” que acontecem, escreva a contagem como soma de indicadores $X = \sum_i I_i$, com $I_i = 1$ se a coisa $i$ acontece e 0 senão. Então $E[X] = \sum_i P(\text{coisa } i)$.

!!! exemplo "Exemplo: Pontos fixos"

    Numa permutação aleatória de $n$ elementos, o número esperado de pontos fixos é $\sum_i P(p_i = i) = n \cdot \frac1n = 1$, qualquer que seja $n$, embora os eventos $p_i = i$ não sejam independentes.

!!! exemplo "Exemplo: Inversion Probability, CSES"

    Cada $x_i$ é sorteado em $[1, r_i]$. O número esperado de inversões é a soma, sobre os pares $i < j$, de $P(x_i > x_j)$, que se calcula em $\bigO{1}$: para cada valor $a$ de $x_i$, há $\min(a - 1, r_j)$ valores menores para $x_j$.

**Esperança por “cauda”.** Para uma variável com valores inteiros não negativos, $E[X] = \sum_{x \ge 1} P(X \ge x)$. Para o máximo de $n$ sorteios em $1..k$ (CSES *Candy Lottery*), $P(\max \ge x) = 1 - \left(\frac{x-1}{k}\right)^n$, o que é bem mais fácil que calcular $P(\max = x)$ diretamente.

<a id="cod-esperanca" class="ancora"></a>

```cpp title="Código 11.8 · Esperança: máximo de sorteios e inversões esperadas"
--8<-- "11-combinatoria-e-probabilidade/esperanca.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{k \log n}; \bigO{n^2} \text{ para as inversões}$

**Memória:** $\bigO{1}$

</div>

**Probabilidades módulo primo.** Quando a resposta é um racional $p/q$ e o enunciado pede $p \cdot q^{-1} \bmod m$ (com $m$ primo, em geral $998244353$ ou $10^9 + 7$), faça todas as contas módulo $m$, trocando cada divisão pela multiplicação pelo inverso modular ([Código 10.3](../10-teoria-dos-numeros/modular.md#cod-inverso), [Código 10.4](../10-teoria-dos-numeros/modular.md#cod-mint)). Isso é válido porque as operações de corpo (soma, produto, inverso) se comportam igual nos racionais e módulo um primo. Para recorrências de esperança com estados, veja a DP com probabilidade ([Seção 6.8](../06-programacao-dinamica/probabilidade.md)).

!!! cuidado "Cuidado"

    -   Ao usar `long double`, imprima com casas suficientes (`fixed << setprecision(6)` ou o que o enunciado pedir) e cuidado ao arredondar “meio” (CSES pede arredondamento específico em alguns problemas).

    -   $E[XY] = E[X]E[Y]$ só vale com independência, e $E[\max(X, Y)] \ne \max(E[X], E[Y])$ em geral.

<!-- apostila:fim -->

---
title: "Line"
description: "Editorial em português de Line, do Codeforces."
problema: https://codeforces.com/problemset/problem/7/C
---

# Line

<!-- editorial:problema -->

## Enunciado resumido

Dados inteiros $A$, $B$ e $C$, encontre um ponto de coordenadas **inteiras** na reta $Ax + By + C = 0$, com $x$ e $y$ entre $-5 \cdot 10^{18}$ e $5 \cdot 10^{18}$. Se não existir, imprima $-1$. Qualquer ponto válido é aceito.

**Limites:** os três coeficientes estão entre $-2 \cdot 10^9$ e $2 \cdot 10^9$, e $A$ e $B$ não são os dois zero. Tempo de 1 segundo e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escreva a equação como $Ax + By = -C$. Quais valores o lado esquerdo consegue formar, com $x$ e $y$ inteiros?

??? dica "Dica 2"

    O lado esquerdo é sempre múltiplo de $\gcd(A, B)$. E todo múltiplo pode ser formado?

??? dica "Dica 3"

    O algoritmo de Euclides estendido encontra $x$ e $y$ com $Ax + By = \gcd(A, B)$. Falta só multiplicar.

## Solução

**Por que testar valores de $x$ falha.** Para cada $x$, daria para ver se $y$ é inteiro. O primeiro $x$ que serve pode estar perto de $|B|$, então seriam até $2 \cdot 10^9$ tentativas em 1 segundo.

**Quando existe solução.** Seja $g = \gcd(A, B)$. Como $g$ divide $A$ e $B$, ele divide $Ax + By$ para quaisquer $x$ e $y$. Se $g$ não divide $C$, não há solução.

**Quando $g$ divide $C$, sempre existe.** O algoritmo de Euclides estendido encontra $x_0$ e $y_0$ com

$$
A x_0 + B y_0 = g.
$$

Multiplicando tudo por $-C/g$, que é inteiro, o lado direito vira $-C$. O ponto procurado é

$$
x = x_0 \cdot \frac{-C}{g}, \qquad y = y_0 \cdot \frac{-C}{g}.
$$

**Como o estendido funciona.** Ele resolve primeiro o problema menor, para $b$ e $a \bmod b$, que tem o mesmo MDC. Se $b x_1 + (a \bmod b)\, y_1 = g$, trocamos $a \bmod b$ por $a - \lfloor a/b \rfloor b$ e reorganizamos:

$$
a\, y_1 + b\,(x_1 - \lfloor a/b \rfloor\, y_1) = g.
$$

**Sinais.** Para não depender do resto de números negativos, rodamos o algoritmo com $|A|$ e $|B|$. Se $A$ é negativo, trocamos o sinal de $x_0$, pois $|A| \cdot x_0 = A \cdot (-x_0)$. O mesmo vale para $B$.

**Cabe nos limites?** Os valores de $x_0$ e $y_0$ nunca passam de $\max(|A|, |B|)$ em módulo, e o fator não passa de $|C|$. O produto é no máximo $4 \cdot 10^{18}$, que cabe em `long long` e no intervalo pedido.

!!! exemplo "Exemplo: o caso oficial, $2x + 5y + 3 = 0$"

    - $\gcd(2, 5) = 1$, e $1$ divide $3$: existe solução.
    - O estendido dá $2 \cdot (-2) + 5 \cdot 1 = 1$.
    - O fator é $-3$, então $x = -2 \cdot (-3) = 6$ e $y = 1 \cdot (-3) = -3$.
    - Conferindo: $2 \cdot 6 + 5 \cdot (-3) + 3 = 12 - 15 + 3 = 0$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log \max(|A|, |B|)}$

**Memória:** $\bigO{\log \max(|A|, |B|)}$

</div>

A memória é a da recursão, com poucas dezenas de chamadas.

## Código

```cpp title="Line"
--8<-- "editoriais/problemas/cf-7c.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o sinal de menos: a equação é $Ax + By = -C$.

    -   Usar `int`. O produto passa muito de $2 \cdot 10^9$.

    -   Não tratar $A = 0$ ou $B = 0$. O algoritmo acima funciona nesses casos, mas uma divisão por $B$ feita à parte pode falhar.

    -   Testar a divisibilidade com `c % g == 1`. Com $C$ negativo, o resto em C++ é negativo; compare com zero.

**No guia:** [Seção 10.2](../../10-teoria-dos-numeros/euclides-estendido.md) (Euclides estendido e equações diofantinas).

**Testes:** o caso oficial, todos os coeficientes pequenos entre $-5$ e $5$ e 600 casos aleatórios com valores perto dos limites, conferindo a equação e o intervalo. Sem envio ao juiz.

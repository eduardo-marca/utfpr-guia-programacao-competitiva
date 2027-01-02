---
title: "Theatre Square"
description: "Editorial em português de Theatre Square, do Codeforces."
problema: https://codeforces.com/problemset/problem/1/A
---

# Theatre Square

<!-- editorial:problema -->

## Enunciado resumido

Uma praça retangular de $n \times m$ metros será coberta com pedras quadradas de $a \times a$ metros. As pedras não podem ser cortadas e ficam alinhadas com os lados da praça, mas podem passar da borda. Qual é o menor número de pedras?

**Limites:** $1 \le n, m, a \le 10^9$. Tempo de 1 segundo e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Olhe só um dos lados. Quantas pedras cobrem um lado de 6 metros se cada uma tem 4?

??? dica "Dica 2"

    Divida e arredonde para cima. Como fazer isso só com inteiros?

??? dica "Dica 3"

    Os dois lados são independentes. O que fazer com as duas quantidades?

## Solução

**Um lado de cada vez.** As pedras formam uma grade. Para cobrir um lado de $n$ metros, são necessárias $\lceil n / a \rceil$ pedras, a divisão arredondada **para cima**: um pedaço que sobra, por menor que seja, pede uma pedra inteira. O outro lado pede $\lceil m / a \rceil$. O total é o produto.

!!! exemplo "Exemplo: o caso oficial"

    <figure class="figura" markdown="span">
    ![Uma praça de 6 por 6 coberta por 4 pedras de 4 por 4, que passam da borda.](../../assets/figuras/editoriais/problemas/cf-1a.svg){ .diagrama }
    </figure>

    Com $n = m = 6$ e $a = 4$, $\lceil 6/4 \rceil = 2$ em cada lado, e $2 \cdot 2 = 4$ pedras.

**Arredondar para cima com inteiros.** Em C++, a divisão de inteiros positivos arredonda para baixo. Somar $a - 1$ antes corrige:

$$
\left\lceil \frac{n}{a} \right\rceil = \left\lfloor \frac{n + a - 1}{a} \right\rfloor.
$$

Se $n$ é múltiplo de $a$, os $a - 1$ a mais não chegam a completar outra pedra. Se não é, eles completam exatamente uma.

**Por que menos pedras não bastam.** Em um lado de $n$ metros cabem $\lceil n/a \rceil$ pontos separados por um pouco mais de $a$ metros. Marque a grade formada por esses pontos nos dois lados. Uma pedra não cobre dois pontos marcados, e há $\lceil n/a \rceil \cdot \lceil m/a \rceil$ deles.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Theatre Square"
--8<-- "editoriais/problemas/cf-1a.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int`. Com $n = m = 10^9$ e $a = 1$, são $10^{18}$ pedras, e o produto precisa de `long long`.

    -   Dividir a área total por $a^2$. No exemplo, $36/16$ daria 3.

    -   Usar `ceil` com `double`. Para números grandes, a precisão pode falhar.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/tipos.md) (tipos numéricos e *overflow*).

**Testes:** o caso oficial, todos os valores pequenos ($n, m \le 12$ e $a \le 13$) contra a contagem direta e o maior resultado, $10^{18}$. Sem envio ao juiz.

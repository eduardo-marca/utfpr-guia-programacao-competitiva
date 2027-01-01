---
title: "Convolution"
description: "Editorial em português de Convolution, do AtCoder Library Practice Contest, problema F."
problema: https://atcoder.jp/contests/practice2/tasks/practice2_f
---

# Convolution

<!-- editorial:problema -->

## Enunciado resumido

Dados dois vetores, $a$ com $N$ números e $b$ com $M$, calcule o vetor $c$ com $N + M - 1$ números em que $c_i$ é a soma de $a_j \cdot b_{i-j}$ para todo $j$ válido. Responda com o resto da divisão por 998244353.

**Limites:** $1 \le N, M \le 524288$, com valores de 0 a 998244352. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Imagine que $a$ e $b$ são os coeficientes de dois polinômios. O que é $c$?

??? dica "Dica 2"

    Multiplicar os valores de dois polinômios em um ponto é fácil. Com quantos pontos dá para recuperar o produto?

??? dica "Dica 3"

    O módulo não foi escolhido ao acaso: $998244353 = 119 \cdot 2^{23} + 1$.

## Solução

**Por que a conta direta falha.** São $N \cdot M \approx 2{,}7 \cdot 10^{11}$ multiplicações.

**É um produto de polinômios.** Se $a$ e $b$ são coeficientes, $c$ tem os coeficientes do produto: $c_i$ junta todos os pares de termos cujos expoentes somam $i$.

**Trocar coeficientes por valores.** Um polinômio de grau menor que $n$ fica definido pelos valores em $n$ pontos. E, em cada ponto, o valor do produto é o produto dos valores. Isso dá um plano:

1. calcule os valores de $a$ e de $b$ em $n \ge N + M - 1$ pontos;
2. multiplique ponto a ponto;
3. volte dos valores para os coeficientes.

**Pontos escolhidos.** Usando como pontos as potências de uma raiz da unidade $w$, com $w^n = 1$, os valores dos termos pares e dos ímpares se reaproveitam, e os passos 1 e 3 custam $\bigO{n \log n}$. É a ideia da FFT. Com números inteiros e este módulo, as raízes existem para qualquer $n$ potência de 2 até $2^{23}$, e a versão se chama **NTT**. Não há erro de arredondamento.

!!! exemplo "Exemplo: o primeiro caso oficial"

    Os vetores são $a = (1, 2, 3, 4)$ e $b = (5, 6, 7, 8, 9)$. O valor $c_2$ junta os pares de índices com soma 2:

    $$
    c_2 = a_0 b_2 + a_1 b_1 + a_2 b_0 = 7 + 12 + 15 = 34.
    $$

    O resultado tem $4 + 5 - 1 = 8$ números. A menor potência de 2 que serve é $n = 8$.

**Como usar o código.** A função `multiplica` é a parte que serve para outros problemas. `ntt(a, false)` faz a ida, e `ntt(a, true)`, a volta. A Seção 12.7 do guia explica a transformada por dentro.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

$n$ é a menor potência de 2 que é pelo menos $N + M - 1$: aqui, até $2^{20}$.

## Código

```cpp title="Convolution"
--8<-- "editoriais/problemas/practice2-f.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar um tamanho menor que $N + M - 1$. Os últimos coeficientes dão a volta e se somam aos primeiros.

    -   Esquecer de dividir por $n$ na volta.

    -   Usar outro módulo sem trocar a raiz primitiva. Com $10^9 + 7$, esta NTT não funciona.

    -   Usar FFT com `double` sem cuidado. Com valores desse tamanho, o erro passa de 0,5.

**No guia:** [Seção 12.7](../../12-matrizes-e-polinomios/ntt.md) (NTT) e [Seção 12.6](../../12-matrizes-e-polinomios/fft.md) (FFT).

**Testes:** os 2 casos oficiais, 600 pares de vetores aleatórios contra a conta direta e dois casos com $N = M = 524288$, um deles com resposta conhecida (0,27 s). Sem envio ao juiz.

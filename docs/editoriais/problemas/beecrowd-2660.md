---
title: "Cigarras Periódicas"
description: "Editorial em português de Cigarras Periódicas, da primeira fase da Maratona SBC de 2017."
problema: https://judge.beecrowd.com/pt/problems/view/2660
---

# Cigarras Periódicas

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ populações, e a população $i$ aparece a cada $C_i$ iterações. Todas aparecem juntas pela primeira vez depois de $T$ iterações. Escolha o período de uma população extra para que o novo $T$ seja o maior possível, sem passar de $L$. Se houver mais de um período que dê esse máximo, imprima o menor.

**Limites:** $2 \le N \le 10^4$ e $1 \le L \le 10^6$. As populações dadas coincidem em menos de $L$ iterações. Tempo de 1 segundo e memória de 1024 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Em que momento populações de períodos $C_1, C_2, \dots$ aparecem todas juntas?

??? dica "Dica 2"

    O encontro é no MMC. Que valores o MMC pode assumir quando entra mais um número?

??? dica "Dica 3"

    O período extra não pode passar de $L$. Quantos candidatos existem? Quanto custa testar cada um?

## Solução

**O encontro é o MMC.** Uma população de período $C$ aparece nas iterações múltiplas de $C$. Todas aparecem juntas nos múltiplos comuns, e o primeiro é o MMC. Seja $M$ o MMC dos períodos dados. Com a população extra de período $x$, o encontro passa a ser

$$
T(x) = \text{mmc}(M, x) = \frac{M}{\text{mdc}(M, x)} \cdot x.
$$

**Testar todos os períodos.** Como $T(x) \ge x$, nenhum período maior que $L$ serve. Com $L \le 10^6$, dá para testar cada $x$ de $1$ a $L$, com um MDC para cada, e guardar o melhor $T(x)$ que não passa de $L$. Percorrendo em ordem crescente e trocando só quando o valor é **estritamente** maior, o empate fica com o menor $x$.

**Uma visão melhor.** O valor $T(x)$ é sempre múltiplo de $M$, então o máximo possível é o maior múltiplo de $M$ que não passa de $L$, ou seja, $M \cdot \lfloor L / M \rfloor$. Ele sempre é atingido, usando ele mesmo como período. O problema vira achar o menor $x$ que chega nesse valor. Isso serve para conferir a resposta à mão.

!!! exemplo "Exemplo: períodos 3 e 14, com L = 512"

    $M = \text{mmc}(3, 14) = 42$, e o maior múltiplo de $42$ até $512$ é $42 \cdot 12 = 504$. Procuramos o menor $x$ com $\text{mmc}(42, x) = 504$:

    | $x$ | $\text{mdc}(42, x)$ | $\text{mmc}(42, x)$ |
    |---|---|---|
    | 12 | 6 | 84 |
    | 24 | 6 | 168 |
    | 36 | 6 | 252 |
    | 72 | 6 | 504 |

    Usar $x = 12$, o quociente, não basta: $12$ e $42$ têm fatores em comum. Como $504 = 2^3 \cdot 3^2 \cdot 7$ e $42 = 2 \cdot 3 \cdot 7$, o $x$ precisa trazer $2^3$ e $3^2$ inteiros. O menor é $8 \cdot 9 = 72$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + L) \log L}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Cigarras Periódicas"
--8<-- "editoriais/problemas/beecrowd-2660.cpp"
```

!!! cuidado "Erros comuns"

    -   Responder $\lfloor L / M \rfloor$. Isso só funciona quando esse número não tem fatores em comum com $M$.

    -   Calcular `a * b / mdc`. Divida antes: `a / mdc * b` evita números intermediários grandes.

    -   Trocar a resposta também no empate, com `>=`. O enunciado pede o menor período.

    -   Supor que os períodos são primos, como na história das cigarras.

**No guia:** [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md) (MDC e MMC) e [Seção 10.5](../../10-teoria-dos-numeros/fatoracao.md) (fatoração).

**Testes:** os 3 exemplos oficiais, 300 casos aleatórios contra a busca direta e um caso com $L = 10^6$. Sem envio ao juiz.

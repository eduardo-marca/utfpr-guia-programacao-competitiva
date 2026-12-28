---
title: "Swap and Negate"
description: "Editorial em português de Swap and Negate, do Codeforces Round 1131 (Div. 3)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Swap and Negate

<!-- editorial:cf2278/e -->

## Enunciado resumido

É dado um vetor $a$ de $n$ inteiros. Uma operação escolhe duas posições vizinhas, troca os dois valores de lugar e inverte o sinal de ambos: a posição $i$ passa a ter $-a_{i+1}$ e a posição $i + 1$ passa a ter $-a_i$. Com quantas operações quisermos, qual é a maior soma possível do vetor?

**Limites:** até $10^4$ casos de teste; $1 \le n \le 2 \cdot 10^5$; $-10^9 \le a_i \le 10^9$; a soma dos $n$ é no máximo $2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Acompanhe um único elemento. Se ele anda três posições, com que sinal termina? E se volta ao lugar de origem?

??? dica "Dica 2"

    O sinal depende só da paridade da posição. Você consegue multiplicar cada posição por $1$ ou $-1$ de modo que a operação vire uma troca comum?

??? dica "Dica 3"

    Com trocas comuns de vizinhos, todas as ordens são alcançáveis. Que valores você quer nas posições pares?

## Solução

**O sinal segue a posição.** Cada vez que um elemento anda uma casa, o seu sinal inverte. Depois de andar um número par de casas, ele tem o sinal original; depois de um número ímpar, o sinal contrário. Só a posição final importa, e não o caminho.

**Esconder o sinal.** Isso sugere definir $b_i = (-1)^i a_i$, com $i$ de $1$ a $n$, isto é, inverter o sinal das posições ímpares. Aplicando a operação em $i$ e $i + 1$, os novos valores são

$$
\begin{aligned}
b_i' &= (-1)^i \cdot (-a_{i+1}) = (-1)^{i+1} a_{i+1} = b_{i+1}, \\
b_{i+1}' &= (-1)^{i+1} \cdot (-a_i) = (-1)^i a_i = b_i.
\end{aligned}
$$

Em $b$, a operação é uma **troca simples de vizinhos**. Com elas, conseguimos colocar os valores de $b$ em qualquer ordem, como faz o *bubble sort*.

**Escolher a ordem.** Como $a_i = (-1)^i b_i$, a soma do vetor é

$$
\sum_{i \text{ par}} b_i - \sum_{i \text{ ímpar}} b_i.
$$

Há $\ceil{n/2}$ posições ímpares, que entram com sinal de menos. Elas recebem os $\ceil{n/2}$ menores valores de $b$, e as pares recebem os maiores. Se algum valor em posição ímpar fosse maior que um em posição par, trocar os dois aumentaria a soma.

**Uma ideia que falha.** Aplicar a operação em $i$ inverte o sinal da soma $a_i + a_{i+1}$. Parece natural aplicá-la enquanto houver um par com soma negativa. Em $(-5, 6, 0, 1)$, as somas dos pares vizinhos são $1$, $6$ e $1$, então pararíamos com soma $2$. Mas $b = (5, 6, 0, 1)$, e a melhor soma é $(5 + 6) - (0 + 1) = 10$. Para chegar lá, é preciso passar por vetores piores.

!!! exemplo "Exemplo: segundo caso do exemplo oficial"

    Para $a = (1, -2, -3, 4)$:

    | $i$ | 1 | 2 | 3 | 4 |
    |---|---|---|---|---|
    | $a_i$ | $1$ | $-2$ | $-3$ | $4$ |
    | $b_i$ | $-1$ | $-2$ | $3$ | $4$ |

    Os dois menores valores de $b$ são $-2$ e $-1$, e os dois maiores, $3$ e $4$. A resposta é $(3 + 4) - (-2 - 1) = 10$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Swap and Negate"
--8<-- "editoriais/cf2278/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Trocar os papéis das posições pares e ímpares quando os índices começam em $0$. No código, `i = 0` é a posição $1$, que é ímpar.

    -   Dividir ao meio com `n / 2` para as ímpares. Quando $n$ é ímpar, há uma posição ímpar a mais. Com $n = 1$, a resposta é o próprio $a_1$.

    -   Usar `int` na soma, que chega a $2 \cdot 10^{14}$.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) (argumento de troca) e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md).

**Testes:** o exemplo oficial (4 casos), $3000$ casos aleatórios com $n \le 6$ contra a busca em todos os vetores alcançáveis e um caso com $n = 2 \cdot 10^5$. Sem envio ao juiz.

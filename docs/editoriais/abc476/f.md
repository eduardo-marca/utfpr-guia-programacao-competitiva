---
title: "Chebyshev Cafe"
description: "Editorial em português de Chebyshev Cafe, do AtCoder Beginner Contest 476."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Chebyshev Cafe

<!-- editorial:abc476/f -->

## Enunciado resumido

Em uma grade $N \times N$, moram $(A_i \cdot B_j) \bmod M$ pessoas na casa $(i, j)$. Ir da casa $(s_r, s_c)$ até a casa $(t_r, t_c)$ custa $\max(\abs{s_r - t_r}, \abs{s_c - t_c})$ por pessoa. Seja $f(i, j)$ o custo total para reunir todas as pessoas na casa $(i, j)$. Imprima o XOR, em todas as casas, dos valores

$$
f(i, j) + (i - 1) N + (j - 1).
$$

**Limites:** $1 \le N \le 1500$; $2 \le M \le 2 \cdot 10^6$; $1 \le A_i, B_j \le M - 1$. O tempo é de 3 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O XOR só serve para reduzir a saída: precisamos de todos os $f(i, j)$. Como seria o problema em uma reta, com distância $\abs{s - t}$?

??? dica "Dica 2"

    O máximo atrapalha porque mistura linha e coluna. Quanto vale $\abs{a + b} + \abs{a - b}$?

??? dica "Dica 3"

    Com $a$ e $b$ sendo as diferenças de linha e de coluna, $a + b$ e $a - b$ são diferenças de quê?

## Solução

**Passo 1: a versão na reta.** Suponha que $w_q$ pessoas moram no ponto $q$ de uma reta, e seja $F(c) = \sum_q w_q \abs{q - c}$. Ao passar o ponto de encontro de $c$ para $c + 1$, quem está em $c$ ou antes anda $1$ a mais, e quem está depois anda $1$ a menos:

$$
F(c + 1) = F(c) + \sum_{q \le c} w_q - \sum_{q > c} w_q.
$$

Com uma soma acumulada, todos os valores de $F$ saem em tempo linear.

**Passo 2: separar o máximo.** Para quaisquer $a$ e $b$,

$$
\abs{a + b} + \abs{a - b} = 2 \max(\abs{a}, \abs{b}).
$$

De fato, um dos dois termos da esquerda é $\abs{a} + \abs{b}$, e o outro é a diferença entre o maior e o menor dos módulos. Na soma, o menor se cancela.

Agora sejam $u = i + j$ e $v = i - j$, os números das duas diagonais que passam pela casa $(i, j)$. Se $a$ e $b$ são as diferenças de linha e de coluna entre duas casas, então $a + b$ é a diferença entre os $u$, e $a - b$, a diferença entre os $v$. Logo,

$$
\text{custo} = \frac{\abs{\Delta u} + \abs{\Delta v}}{2}.
$$

**Passo 3: duas retas independentes.** Somando sobre todas as pessoas, as duas parcelas se separam:

$$
f(i, j) = \frac{F_u(i + j) + F_v(i - j)}{2}.
$$

$F_u$ é a função do passo 1 em uma reta em que o ponto $q$ tem todas as pessoas da diagonal $i + j = q$. $F_v$ é o mesmo com as diagonais $i - j = q$. A divisão é exata, porque a soma dos módulos é par para cada pessoa.

**Algoritmo.** Percorremos a grade uma vez, somando cada casa nas suas duas diagonais. Calculamos $F_u$ e $F_v$, cada uma com $2N - 1$ pontos. Percorremos a grade de novo, calculando cada $f(i, j)$ em tempo constante.

**Por que as ideias ingênuas falham.** Somar sobre todos os pares de casas custa $N^4 \approx 5 \cdot 10^{12}$. Dá para melhorar contando, com somas de prefixo 2D, quantas pessoas estão a cada distância de cada casa, mas ainda são da ordem de $N^3 \approx 3{,}4 \cdot 10^9$ consultas, com acesso espalhado na memória.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    A grade tem estas quantidades de pessoas. Em destaque, a diagonal $u = 1$, com índices a partir de $0$. Ela soma $8 + 9 = 17$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc476/f-1.svg){ .diagrama }
    </figure>

    | $u$ | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
    |---|---|---|---|---|---|---|---|
    | pessoas | 6 | 17 | 23 | 20 | 19 | 14 | 10 |
    | $F_u$ | 329 | 232 | 169 | 152 | 175 | 236 | 325 |
    | $v$ | $-3$ | $-2$ | $-1$ | 0 | 1 | 2 | 3 |
    | pessoas | 1 | 19 | 30 | 32 | 17 | 7 | 3 |
    | $F_v$ | 296 | 189 | 120 | 111 | 166 | 255 | 358 |

    De $u = 0$ para $u = 1$, as $6$ pessoas do ponto $0$ andam $1$ a mais, e as outras $103$, $1$ a menos: $329 + 6 - 103 = 232$.

    A casa $(1, 2)$ do enunciado é a de linha $0$ e coluna $1$, com $u = 1$ e $v = -1$. O custo é $(232 + 120)/2 = 176$, como o enunciado informa.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N}$

</div>

A grade não precisa ser guardada: cada quantidade é calculada na hora.

## Código

```cpp title="Chebyshev Cafe"
--8<-- "editoriais/abc476/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular $A_i \cdot B_j$ em `int`. O produto chega perto de $4 \cdot 10^{12}$ antes do resto.

    -   Usar $i - j$ direto como índice. Ele vai de $-(N-1)$ a $N - 1$, e por isso o código soma $N - 1$.

    -   Dividir $F_u$ e $F_v$ por $2$ separadamente. Cada uma pode ser ímpar, como $F_v(0) = 111$, e só a soma é par.

    -   Fazer o XOR de $f(i, j)$ e somar o resto depois. A parcela $(i - 1)N + (j - 1)$ entra antes do XOR, em cada casa.

**No guia:** [Seção 15.2.3](../../15-geometria/vetores.md#manhattan), sobre a distância de Manhattan e a rotação de 45 graus: aqui ela é usada no sentido contrário, de Chebyshev para Manhattan. A soma acumulada está na [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md).

**Testes:** os 3 exemplos oficiais, 3000 casos aleatórios com $N \le 9$ contra a soma sobre todos os pares de casas e um caso com $N = 1500$ contra uma contagem por quadrados. Sem envio ao juiz.

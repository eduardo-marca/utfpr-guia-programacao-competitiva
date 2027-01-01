---
title: "Tricolor Pyramid"
description: "Editorial em português de Tricolor Pyramid, do AtCoder Regular Contest 117, problema C."
problema: https://atcoder.jp/contests/arc117/tasks/arc117_c
---

# Tricolor Pyramid

<!-- editorial:problema -->

## Enunciado resumido

Uma pirâmide tem $N$ blocos na base, cada um azul (B), branco (W) ou vermelho (R). Sobre dois blocos vizinhos vai um da mesma cor, se eles são iguais, ou da terceira cor, se são diferentes. Qual é a cor do topo?

**Limites:** $2 \le N \le 400000$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Construir a pirâmide usa quantos blocos?

??? dica "Dica 2"

    Troque as cores por 0, 1 e 2. Existe uma conta com resto por 3 que dê a cor de cima?

??? dica "Dica 3"

    Se cada andar soma vizinhos, quantas vezes cada bloco da base entra na conta do topo?

## Solução

**Por que construir falha.** A pirâmide tem cerca de $N^2 / 2 = 8 \cdot 10^{10}$ blocos.

**Cores como números.** Use B = 0, W = 1 e R = 2. A regra vira uma conta só:

$$\text{cima} = -(a + b) \bmod 3$$

- Iguais: $-(a + a) = -2a \equiv a$. Certo.
- Diferentes: as três cores somam $0 + 1 + 2 = 3 \equiv 0$. Então a terceira é $-(a + b)$. Certo.

**O topo.** Esqueça o sinal por um momento. Se cada andar só soma vizinhos, o coeficiente de cada bloco da base no topo é o número de caminhos até lá, como no triângulo de Pascal: $\binom{N-1}{i}$ para o bloco $i$, contando de 0. O sinal muda uma vez por andar, e são $N - 1$ andares:

$$\text{topo} = (-1)^{N-1} \sum_{i=0}^{N-1} \binom{N-1}{i} c_i \bmod 3$$

**Binomial módulo 3.** Não dá para usar fatoriais e inversos, porque os fatoriais têm fator 3 e viram 0. O **teorema de Lucas** resolve: escreva $n$ e $k$ na base 3 e multiplique os binomiais dos algarismos. São no máximo 12 algarismos.

$$\binom{n}{k} \equiv \prod \binom{n_d}{k_d} \pmod 3$$

Se algum algarismo de $k$ é maior que o de $n$, o resultado é 0.

<figure class="figura" markdown="span">
![Pirâmide com base R, R, B, B. O segundo andar é R, W, B; o terceiro é B, R; o topo é W.](../../assets/figuras/editoriais/problemas/arc117-c.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: RRBB"

    | $i$ | Cor | $c_i$ | $\binom{3}{i}$ | $\binom{3}{i} \bmod 3$ |
    |---:|---|---:|---:|---:|
    | 0 | R | 2 | 1 | 1 |
    | 1 | R | 2 | 3 | 0 |
    | 2 | B | 0 | 3 | 0 |
    | 3 | B | 0 | 1 | 1 |

    A soma é 2. Há 3 andares acima da base, então o sinal é negativo: $-2 \equiv 1$, que é W.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Tricolor Pyramid"
--8<-- "editoriais/problemas/arc117-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular o binomial com fatoriais módulo 3. Todos a partir de $3!$ valem 0.

    -   Esquecer o sinal. Ele só importa quando $N$ é par.

    -   Deixar o resultado negativo ao trocar o sinal.

**No guia:** [Seção 11.2](../../11-combinatoria-e-probabilidade/binomiais.md#teorema-de-lucas) (teorema de Lucas).

**Testes:** os casos oficiais, 300 bases de até 40 blocos contra a construção da pirâmide e um caso com $N = 400000$ (0,02 s). Sem envio ao juiz.

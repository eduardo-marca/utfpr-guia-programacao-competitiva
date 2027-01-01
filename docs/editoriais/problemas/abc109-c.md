---
title: "Skip"
description: "Editorial em português de Skip, do AtCoder Beginner Contest 109, problema C."
problema: https://atcoder.jp/contests/abc109/tasks/abc109_c
---

# Skip

<!-- editorial:problema -->

## Enunciado resumido

Você está na posição $X$ de uma reta e quer visitar $N$ cidades, nas posições $x_i$. Primeiro escolha um inteiro positivo $D$. Depois, cada movimento anda exatamente $D$ para um lado ou para o outro. Qual é o maior $D$ que permite visitar todas?

**Limites:** $1 \le N \le 10^5$, $1 \le X, x_i \le 10^9$, todas as posições diferentes. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Partindo de $X$ com passos de tamanho $D$, em quais posições dá para chegar?

??? dica "Dica 2"

    O que precisa valer entre $D$ e a distância de $X$ até cada cidade?

??? dica "Dica 3"

    Qual é o maior número que divide todas essas distâncias?

## Solução

**Onde dá para chegar.** Depois de alguns passos, você está em $X + kD$, com $k$ inteiro, positivo ou negativo. Então a cidade $x_i$ é alcançável quando $x_i - X$ é múltiplo de $D$.

**O que se pede.** $D$ precisa dividir todas as distâncias $|x_i - X|$. O maior número que faz isso é, por definição, o **máximo divisor comum** delas.

O MDC de vários números se calcula um por vez: guarde o MDC dos que já passaram e combine com o próximo. Começar com 0 funciona, porque $\text{mdc}(0, a) = a$.

Depois que $D$ serve, visitar todas as cidades é só questão de ir e voltar, e o número de movimentos não importa.

!!! exemplo "Exemplo: $X = 81$ e cidades em 33, 105 e 57"

    | Cidade | Distância | MDC até aqui |
    |---:|---:|---:|
    | 33 | 48 | 48 |
    | 105 | 24 | 24 |
    | 57 | 24 | 24 |

    A resposta é 24.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + \log 10^9}$

**Memória:** $\bigO{1}$

</div>

O MDC só diminui ao longo da conta, e por isso o custo dos logaritmos não se repete a cada cidade.

## Código

```cpp title="Skip"
--8<-- "editoriais/problemas/abc109-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular o MDC das posições em vez das distâncias até $X$.

    -   Usar só as distâncias entre cidades vizinhas e esquecer o ponto de partida.

    -   Passar diferenças negativas para uma função de MDC escrita à mão. Use `abs`.

**No guia:** [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md) (divisibilidade, MDC e MMC).

**Testes:** os 3 casos oficiais, cerca de 300 casos aleatórios contra o teste de todos os $D$ e dois casos com $N = 10^5$ (0,01 s). Sem envio ao juiz.

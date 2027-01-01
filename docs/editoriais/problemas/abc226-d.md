---
title: "Teleportation"
description: "Editorial em português de Teleportation, do AtCoder Beginner Contest 226, problema D."
problema: https://atcoder.jp/contests/abc226/tasks/abc226_d
---

# Teleportation

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ cidades em pontos diferentes do plano. Uma magia $(a, b)$ leva de $(x, y)$ para $(x + a, y + b)$ e pode ser repetida. Para ir de uma cidade a outra, só se usa uma magia, quantas vezes for preciso. Quantas magias é preciso aprender para ligar todo par ordenado de cidades?

**Limites:** $2 \le N \le 500$ e coordenadas de 0 a $10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Para ir de $(1, 2)$ a $(3, 6)$, quais magias servem?

??? dica "Dica 2"

    Entre as que servem para um par, qual é a mais útil para os outros pares?

??? dica "Dica 3"

    Como transformar $(2, 4)$ e $(3, 6)$ na mesma magia?

## Solução

**Magias que servem para um par.** Seja $(dx, dy)$ a diferença entre o destino e a origem. Uma magia $(a, b)$ serve quando $(dx, dy) = k \cdot (a, b)$, com $k$ inteiro positivo.

**A melhor delas.** Divida $dx$ e $dy$ pelo maior número possível, que é $g = \text{mdc}(|dx|, |dy|)$. A magia $(dx / g, dy / g)$ anda o mínimo naquela direção. Todas as outras da mesma direção são múltiplos dela. Então ela serve para todo par naquela direção, e basta uma por direção.

Direções diferentes, inclusive opostas, precisam de magias diferentes. A resposta é o número de direções distintas entre os pares ordenados.

<figure class="figura" markdown="span">
![Três cidades, em (1, 2), (3, 6) e (7, 4). As setas mostram as menores magias: (1, 2), (2, −1) e (3, 1).](../../assets/figuras/editoriais/problemas/abc226-d.svg){ .diagrama }
</figure>

**O programa.** Para cada par, calcule a diferença, divida pelo MDC e coloque em um `set`. São $500 \cdot 499$ pares, cerca de 250 mil.

!!! exemplo "Exemplo: (1, 2), (3, 6) e (7, 4)"

    | De | Para | Diferença | MDC | Magia |
    |---|---|---|---:|---|
    | (1, 2) | (3, 6) | (2, 4) | 2 | (1, 2) |
    | (3, 6) | (7, 4) | (4, −2) | 2 | (2, −1) |
    | (1, 2) | (7, 4) | (6, 2) | 2 | (3, 1) |

    Cada uma tem a oposta, para a volta. São 6 magias.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2 \log C}$

**Memória:** $\bigO{N^2}$

</div>

$C$ é a maior coordenada. O logaritmo cobre o MDC e o `set`.

## Código

```cpp title="Teleportation"
--8<-- "editoriais/problemas/abc226-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Comparar a razão $dy / dx$ em `double`. Direções próximas se confundem, e $dx = 0$ divide por zero.

    -   Juntar direções opostas. $(1, 2)$ não volta.

    -   Dividir por um MDC negativo, o que inverte a direção. `gcd` do C++17 é sempre positivo.

**No guia:** [Seção 15.4](../../15-geometria/representacoes.md) (representações e conversões) e [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md) (MDC).

**Testes:** os 3 casos oficiais, 300 casos aleatórios contra outra contagem de direções e um caso com $N = 500$ (0,2 s). Sem envio ao juiz.

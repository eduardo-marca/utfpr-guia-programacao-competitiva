---
title: "Throne"
description: "Editorial em português de Throne, do AtCoder Beginner Contest 186, problema E."
problema: https://atcoder.jp/contests/abc186/tasks/abc186_e
---

# Throne

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ cadeiras em círculo, e uma delas é um trono. Você começa $S$ cadeiras depois do trono, no sentido horário, e cada movimento avança $K$ cadeiras no mesmo sentido. Depois de quantos movimentos você senta no trono pela primeira vez? Se nunca, responda −1. São $T$ casos.

**Limites:** $1 \le T \le 100$, $2 \le N \le 10^9$, $1 \le S < N$ e $1 \le K \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Numere o trono com 0. Em que cadeira você está depois de $x$ movimentos?

??? dica "Dica 2"

    Escreva a condição com resto de divisão. Como resolver uma equação desse tipo?

??? dica "Dica 3"

    O que acontece se $K$ e $N$ têm um fator em comum?

## Solução

**A equação.** Com o trono na posição 0, depois de $x$ movimentos você está em $(S + Kx) \bmod N$. Queremos o menor $x$ com

$$K x \equiv -S \pmod N$$

Simular pode levar até $10^9$ movimentos por caso.

<figure class="figura" markdown="span">
![Dez cadeiras em círculo, trono em 0. Partindo da cadeira 4 com passos de 3, passa-se pela 7 e chega-se ao trono em 2 movimentos.](../../assets/figuras/editoriais/problemas/abc186-e.svg){ .diagrama }
</figure>

**Existe solução?** Seja $g = \text{mdc}(K, N)$. Cada movimento anda um múltiplo de $g$, e dar a volta também. Então a posição nunca muda de resto na divisão por $g$. Como o trono está em 0, é preciso que $g$ divida $S$. Senão, a resposta é −1.

**Simplificar.** Se $g$ divide $S$, divida os três números por $g$. Agora $K$ e $N$ não têm fatores em comum, e $K$ tem **inverso** módulo $N$: um número $K^{-1}$ com $K \cdot K^{-1} \equiv 1$. Multiplicando os dois lados por ele:

$$x \equiv -S \cdot K^{-1} \pmod N$$

O resto entre 0 e $N - 1$ é a menor solução, porque todas as outras diferem por múltiplos de $N$.

**Achar o inverso.** $N$ não é necessariamente primo, então o truque da potência $N - 2$ não serve. O algoritmo de Euclides estendido encontra $x$ e $y$ com $Kx + Ny = 1$, e esse $x$ é o inverso.

!!! exemplo "Exemplo: $N = 10$, $S = 4$ e $K = 3$"

    1. $\text{mdc}(3, 10) = 1$: há solução.
    2. A equação é $3x \equiv -4 \equiv 6 \pmod{10}$.
    3. O inverso de 3 é 7, porque $3 \cdot 7 = 21$.
    4. $x \equiv 6 \cdot 7 = 42 \equiv 2$.

    Conferindo: de 4 para 7 e de 7 para 0. São 2 movimentos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{T \log N}$

**Memória:** $\bigO{\log N}$

</div>

## Código

```cpp title="Throne"
--8<-- "editoriais/problemas/abc186-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular o inverso com $K^{N-2}$. Isso só vale para $N$ primo.

    -   Usar o módulo antigo depois de dividir por $g$. A resposta não seria a menor.

    -   Deixar $-S$ negativo. Em C++, o resto de um número negativo é negativo.

**No guia:** [Seção 10.2](../../10-teoria-dos-numeros/euclides-estendido.md) (Euclides estendido e equações diofantinas) e [Seção 10.3](../../10-teoria-dos-numeros/modular.md) (aritmética modular).

**Testes:** o caso oficial, 300 casos pequenos contra a simulação e 1000 casos grandes, conferindo a equação e se a resposta é a menor. Sem envio ao juiz.

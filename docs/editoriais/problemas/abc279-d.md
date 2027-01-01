---
title: "Freefall"
description: "Editorial em português de Freefall, do AtCoder Beginner Contest 279, problema D."
problema: https://atcoder.jp/contests/abc279/tasks/abc279_d
---

# Freefall

<!-- editorial:problema -->

## Enunciado resumido

Uma queda leva $\frac{A}{\sqrt{g}}$ segundos, e no começo $g = 1$. Antes de pular, você pode usar um poder quantas vezes quiser: cada uso aumenta $g$ em 1 e gasta $B$ segundos. Qual é o menor tempo total até o chão?

**Limites:** $1 \le A, B \le 10^{18}$. Erro absoluto ou relativo de até $10^{-6}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escreva o tempo total em função do número $n$ de usos do poder.

??? dica "Dica 2"

    Uma parte da fórmula cresce com $n$ e a outra diminui. Que forma tem a soma?

??? dica "Dica 3"

    Como achar o fundo do vale comparando só valores vizinhos?

## Solução

**A função.** Com $n$ usos, a gravidade é $n + 1$, e o tempo total é

$$f(n) = B \cdot n + \frac{A}{\sqrt{n + 1}}$$

O primeiro termo cresce sempre no mesmo ritmo. O segundo diminui cada vez mais devagar. No começo, cada uso pode economizar muito. Depois, a economia fica menor que $B$ e nunca mais compensa. Por isso, $f$ desce até um ponto e depois só sobe.

<figure class="figura" markdown="span">
![Tempo total para A = 10 e B = 1: 10; 8,07; 7,77; 8 e 8,47 com 0, 1, 2, 3 e 4 usos do poder. O menor é com 2 usos.](../../assets/figuras/editoriais/problemas/abc279-d.svg){ .diagrama }
</figure>

**Achar o fundo.** Para um $n$ do meio, compare $f(n)$ com $f(n + 1)$:

- se $f(n) \le f(n + 1)$, a subida já começou. O fundo está em $n$ ou antes;
- senão, ainda está descendo. O fundo está depois de $n$.

Cada comparação descarta metade dos candidatos. É a mesma ideia da busca ternária, adaptada para inteiros.

**Até onde procurar.** Com $n > A$, só os usos do poder já gastam mais que $A$ segundos, que é o tempo de pular direto. Então o melhor $n$ está entre 0 e $A$.

**Precisão.** Com $n$ perto de $10^{18}$, o `double` não diferencia $n$ de $n + 1$, e a comparação perde o sentido. O `long double`, com cerca de 19 algarismos no `g++` comum, resolve.

!!! exemplo "Exemplo: $A = 10$ e $B = 1$"

    | $n$ | $B \cdot n$ | $10 / \sqrt{n + 1}$ | Total |
    |---:|---:|---:|---:|
    | 0 | 0 | 10 | 10 |
    | 1 | 1 | 7,07 | 8,07 |
    | 2 | 2 | 5,77 | **7,77** |
    | 3 | 3 | 5 | 8 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log A}$

**Memória:** $\bigO{1}$

</div>

**Com derivada.** Tratando $n$ como número real, o mínimo está em $n + 1 = \left(\frac{A}{2B}\right)^{2/3}$. Basta testar os inteiros próximos desse valor, sem passar abaixo de 0.

## Código

```cpp title="Freefall"
--8<-- "editoriais/problemas/abc279-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar $n = 0, 1, 2, \dots$ até o tempo subir. O melhor $n$ pode passar de $6 \cdot 10^{11}$.

    -   Calcular $B \cdot n$ em `long long`. O produto pode chegar a $10^{36}$.

    -   Usar $\sqrt{n}$ em vez de $\sqrt{n + 1}$. A gravidade começa em 1.

**No guia:** [Seção 3.7](../../03-tecnicas-fundamentais/busca-ternaria.md) (busca ternária).

**Testes:** os 3 casos oficiais, 300 casos pequenos contra todos os valores de $n$ e 304 casos grandes contra a fórmula da derivada, calculada com 60 algarismos. Sem envio ao juiz.

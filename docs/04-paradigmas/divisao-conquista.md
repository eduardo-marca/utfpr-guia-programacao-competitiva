# Divisão e conquista

<!-- animacao:merge-sort antes:cod-merge-sort -->

<!-- apostila:inicio -->

A **divisão e conquista** resolve um problema em três etapas:

1.  **dividir** a entrada em partes menores (geralmente duas metades);

2.  **conquistar**: resolver cada parte recursivamente;

3.  **combinar** as respostas das partes na resposta do todo.

Ao contrário da programação dinâmica, os subproblemas são *independentes*: nenhum é resolvido duas vezes.

## Recorrências e o teorema mestre

O tempo de um algoritmo de divisão e conquista é descrito por uma **recorrência**. Se o problema de tamanho $n$ é dividido em $a$ subproblemas de tamanho $n/b$, e dividir e combinar custam $f(n)$, então $T(n) = a \, T(n/b) + f(n)$.

!!! teorema "Teorema 4.3 (Teorema mestre, forma simplificada)"

    Sejam $a \ge 1$, $b > 1$ e $T(n) = a\,T(n/b) + \bigO{n^d}$ com $d \ge 0$. Então

    $$
    T(n) =
    \begin{cases}
    \bigO{n^d}          & \text{se } d > \log_b a, \\
    \bigO{n^d \log n}   & \text{se } d = \log_b a, \\
    \bigO{n^{\log_b a}} & \text{se } d < \log_b a.
    \end{cases}
    $$

A intuição vem da *árvore de recursão*: o nível $k$ tem $a^k$ subproblemas de tamanho $n/b^k$, com custo total $a^k (n/b^k)^d = n^d (a/b^d)^k$. Se $a/b^d < 1$, os custos decrescem e o primeiro nível domina; se $a/b^d = 1$, todos os $\log_b n$ níveis custam $n^d$; se $a/b^d > 1$, as folhas dominam.

<figure class="figura" markdown="span" id="fig-recursao">
![Árvore de recursão de T(n) = 2T(n/2) + n, a recorrência do merge sort. Cada nível custa n no total, e há log _2 n + 1 níveis: O(n log n).](../assets/figuras/04-paradigmas/recursao.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 4.2.</strong> Árvore de recursão de $T(n) = 2T(n/2) + n$, a recorrência do *merge sort*. Cada nível custa $n$ no total, e há $\log_2 n + 1$ níveis: $\bigO{n \log n}$.</figcaption>
</figure>

| **Recorrência** | **Exemplo** | **Solução** |
|---|---|---|
| $T(n) = T(n/2) + \bigO{1}$ | busca binária, exponenciação rápida | $\bigO{\log n}$ |
| $T(n) = 2T(n/2) + \bigO{1}$ | percorrer uma árvore balanceada | $\bigO{n}$ |
| $T(n) = 2T(n/2) + \bigO{n}$ | merge sort | $\bigO{n \log n}$ |
| $T(n) = 2T(n/2) + \bigO{n \log n}$ | (fora do teorema simplificado) | $\bigO{n \log^2 n}$ |

## Merge sort e contagem de inversões

O **merge sort** ordena dividindo o vetor ao meio, ordenando cada metade recursivamente e *intercalando* as duas metades ordenadas: compara os menores elementos restantes de cada metade e move o menor para o resultado. A intercalação é linear, então $T(n) = 2T(n/2) + \bigO{n} = \bigO{n \log n}$ pelo teorema mestre.

**Contando inversões.** Uma **inversão** é um par $i < j$ com $a[i] > a[j]$; o número de inversões mede quão desordenado está o vetor (e é o número de trocas de vizinhos necessárias para ordená-lo). Pela força bruta, contá-las custa $\bigO{n^2}$. Com o merge sort, as inversões são de três tipos: dentro da metade esquerda, dentro da direita (contadas recursivamente) e entre as metades. As últimas são contadas durante a intercalação: quando um elemento $a[j]$ da direita é movido antes dos elementos restantes $a[i..m)$ da esquerda, ele é menor que todos eles e forma $m - i$ inversões.

<a id="cod-merge-sort" class="ancora"></a>

```cpp title="Código 4.7 · Merge sort com contagem de inversões"
--8<-- "04-paradigmas/merge-sort.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Intercalando $[2, 5, 7]$ e $[1, 3, 8]$"

    O $1$ (direita) sai antes de $2, 5, 7$: $+3$ inversões. Sai o $2$. O $3$ sai antes de $5, 7$: $+2$. Saem $5$ e $7$, e por fim o $8$: $+0$. Total entre as metades: $5$ inversões, e o resultado é $[1, 2, 3, 5, 7, 8]$.

!!! cuidado "Cuidado"

    O número de inversões pode chegar a $n(n-1)/2 \approx 2 \cdot 10^{10}$ para $n = 2 \cdot 10^5$: use `long long`. A comparação `a[i] <= a[j]` (e não `<`) é necessária para que elementos iguais não sejam contados como inversões.

## Exponenciação rápida

**Problema.** Calcular $a^e \bmod m$ para $e$ até $10^{18}$. Multiplicar $a$ por si mesmo $e$ vezes é inviável.

!!! ideia "Ideia principal"

    $a^e = \left(a^{e/2}\right)^2$ se $e$ é par, e $a^e = a \cdot \left(a^{\floor{e/2}}\right)^2$ se $e$ é ímpar. Cada passo divide o expoente por 2.

A recorrência é $T(e) = T(e/2) + \bigO{1}$, ou seja, $\bigO{\log e}$ multiplicações. A versão iterativa usa a representação binária de $e$: por exemplo, $a^{13} = a^{8} \cdot a^{4} \cdot a^{1}$, pois $13 = 1101_2$. A variável `a` passa por $a^1, a^2, a^4, a^8, \ldots$ (elevando ao quadrado a cada passo), e é multiplicada na resposta quando o bit correspondente de $e$ está ligado.

<a id="cod-exponenciacao" class="ancora"></a>

```cpp title="Código 4.8 · Exponenciação rápida modular"
--8<-- "04-paradigmas/exponenciacao.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log e}$

**Memória:** $\bigO{1} \text{ (iterativa)}, \bigO{\log e} \text{ (recursiva)}$

</div>

A mesma ideia vale para qualquer operação associativa: multiplicação de matrizes ([Seção 12.1](../12-matrizes-e-polinomios/matrizes.md)), composição de permutações, etc. A exponenciação modular é a base da aritmética modular ([Seção 10.3](../10-teoria-dos-numeros/modular.md)).

!!! cuidado "Cuidado"

    Reduza $a$ módulo $m$ *antes* de começar: com $a$ até $10^{18}$, o primeiro produto `r * a` estouraria. E `1 % m` (e não `1`) é a resposta correta para $e = 0$ quando $m = 1$.

<!-- apostila:fim -->

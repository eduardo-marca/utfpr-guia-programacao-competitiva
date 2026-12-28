---
title: "Sum of Square of Sum"
description: "Editorial em português de Sum of Square of Sum, do AtCoder Beginner Contest 471."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Sum of Square of Sum

<!-- editorial:abc471/e -->

## Enunciado resumido

Há $N$ bolas, e a bola $i$ traz o número $A_i$. O valor de uma escolha de bolas é o quadrado da soma dos números escolhidos. Some os valores de todas as $\binom{N}{K}$ escolhas de exatamente $K$ bolas e dê o resultado módulo $998244353$.

**Limites:** $1 \le K \le N \le 2 \cdot 10^5$; $1 \le A_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Abra o quadrado da soma. Que tipos de termo aparecem?

??? dica "Dica 2"

    Em vez de somar escolha por escolha, fixe um termo $A_i A_j$. Em quantas escolhas ele aparece?

??? dica "Dica 3"

    A soma dos produtos de todos os pares sai de duas somas simples. Quais?

## Solução

**Por que não enumerar.** O número de escolhas é enorme: já com $N = 60$ e $K = 30$ são mais de $10^{17}$. Precisamos trocar a ordem da soma.

**Passo 1: abrir o quadrado.** Para um conjunto $C$ de bolas,

$$
\Bigl( \sum_{i \in C} A_i \Bigr)^2
= \sum_{i \in C} A_i^2 + \sum_{\substack{i, j \in C \\ i \ne j}} A_i A_j.
$$

Na segunda soma, os pares são ordenados: $(i, j)$ e $(j, i)$ contam os dois.

**Passo 2: contar as aparições.** O termo $A_i^2$ aparece em toda escolha que contém $i$. As outras $K - 1$ bolas saem das $N - 1$ restantes, então são $\binom{N-1}{K-1}$ escolhas. O termo $A_i A_j$ aparece quando as duas bolas estão na escolha, o que acontece $\binom{N-2}{K-2}$ vezes. Nenhum desses números depende de quais são $i$ e $j$.

**Passo 3: juntar.** Sejam $S = \sum A_i$ e $Q = \sum A_i^2$, com todas as bolas. O mesmo desenvolvimento, aplicado ao conjunto inteiro, diz que a soma de $A_i A_j$ sobre os pares ordenados é $S^2 - Q$. A resposta é

$$
Q \binom{N-1}{K-1} + (S^2 - Q) \binom{N-2}{K-2}.
$$

Quando $K = 1$ não há pares, e o segundo binomial vale $0$.

Os binomiais saem dos fatoriais módulo $p = 998244353$. Como $p$ é primo e $N < p$, os denominadores têm inverso, calculado pelo pequeno teorema de Fermat.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $A = (1, 10, 100)$ e $K = 2$, temos $S = 111$ e $Q = 1 + 100 + 10\,000 = 10\,101$. Logo, $S^2 - Q = 12\,321 - 10\,101 = 2220$. Os binomiais são $\binom{2}{1} = 2$ e $\binom{1}{0} = 1$, e a resposta é $2 \cdot 10\,101 + 2220 = 22\,422$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Sum of Square of Sum"
--8<-- "editoriais/abc471/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Acessar `fat[k - 2]` com $K = 1$ ou `fat[n - 2]` com $N = 1$. A função do binomial precisa devolver $0$ nesses casos.

    -   Contar cada par uma vez só. O quadrado tem $2 A_i A_j$ para cada par não ordenado, e $S^2 - Q$ já inclui os dois.

    -   Deixar $S^2 - Q$ negativo depois dos restos. Some $p$ antes de reduzir.

    -   Reduzir só no fim. O valor de $S$ chega a $2 \cdot 10^{14}$, e o quadrado dele não cabe em `long long`.

**No guia:** [Seção 11.2](../../11-combinatoria-e-probabilidade/binomiais.md) e [Seção 10.3](../../10-teoria-dos-numeros/modular.md).

**Testes:** os 3 exemplos oficiais, 4000 casos aleatórios com $N \le 9$ contra todas as escolhas e 1 caso com $N = K = 2 \cdot 10^5$. Sem envio ao juiz.

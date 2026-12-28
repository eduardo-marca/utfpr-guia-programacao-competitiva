---
title: "Outweigh"
description: "Editorial em português de Outweigh, do AtCoder Beginner Contest 474."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Outweigh

<!-- editorial:abc474/d -->

## Enunciado resumido

Há $N$ tipos de pedra, e pedras do mesmo tipo têm o mesmo peso. Do tipo $i$, Takahashi tem $A_i$ pedras e Aoki tem $B_i$. Escolha pesos inteiros $W_1, \ldots, W_N$, com $1 \le W_i \le 10^{18}$, para que o peso total das pedras de Takahashi seja *estritamente* maior que o das de Aoki. Imprima `Yes` e os pesos, ou `No` se for impossível. Qualquer escolha válida é aceita.

**Limites:** $1 \le N \le 10^5$; $1 \le A_i, B_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se Aoki tem pelo menos tantas pedras quanto Takahashi em *todos* os tipos, os pesos podem ajudar?

??? dica "Dica 2"

    Suponha que Takahashi tem mais pedras de um tipo. Que peso você daria a ele? E aos outros?

??? dica "Dica 3"

    No pior caso, quanto Takahashi perde nos outros tipos, se todos pesam $1$? Compare com $10^{18}$.

## Solução

A diferença entre os pesos totais é

$$
W_1 (A_1 - B_1) + W_2 (A_2 - B_2) + \cdots + W_N (A_N - B_N),
$$

e queremos que ela seja positiva.

**Quando é impossível.** Os pesos são positivos. Se $A_i \le B_i$ para todo $i$, nenhuma parcela é positiva, e a soma também não é. A resposta é `No`.

**Nos outros casos, sempre dá.** Seja $i$ um tipo com $A_i > B_i$. Damos a ele o maior peso, $10^{18}$, e peso $1$ a todos os outros. Então:

-   o tipo $i$ contribui com pelo menos $10^{18}$, pois $A_i - B_i \ge 1$;

-   cada um dos outros tira no máximo $10^9 - 1$, e são menos de $10^5$ tipos. A perda total é menor que $10^{14}$.

O ganho supera a perda com folga. O limite de $10^{18}$ para os pesos é um sinal de que a solução usa um peso enorme.

**Uma ideia que falha.** O primeiro exemplo usa $W = A$, e é tentador repetir isso. Com $A = (2, 5)$ e $B = (1, 9)$, a diferença seria $2 \cdot 1 + 5 \cdot (-4) = -18$, mas a resposta é `Yes`: com $W = (10^{18}, 1)$, a diferença é $10^{18} - 4$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $A = (4, 7, 4)$ e $B = (5, 5, 5)$, só o tipo $2$ tem $A_i > B_i$. Com $W = (1, 10^{18}, 1)$, a diferença é $-1 + 2 \cdot 10^{18} - 1 > 0$. A saída não é a do enunciado, mas também é válida.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Outweigh"
--8<-- "editoriais/abc474/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Aceitar $A_i = B_i$ como vantagem. Esse tipo contribui com $0$, qualquer que seja o peso, e o terceiro exemplo é esse caso.

    -   Dar peso $0$ aos outros tipos. O menor peso permitido é $1$.

    -   Escrever o peso como `1e18`. O literal é um `double`, e o `cout` imprimiria `1e+18`. Use uma variável `long long` ou escreva os zeros.

    -   Calcular a soma dos pesos para conferir. Ela pode passar do limite de `long long`, e a solução não precisa dela.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md), na parte sobre construções.

**Testes:** os 3 exemplos oficiais, 20 000 casos aleatórios com $N \le 3$ contra todos os pesos de $1$ a $7$ e 2 casos com $N = 10^5$. O teste confere os pesos impressos com aritmética de 128 bits. Sem envio ao juiz.

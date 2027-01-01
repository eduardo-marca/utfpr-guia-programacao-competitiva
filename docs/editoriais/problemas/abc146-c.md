---
title: "Buy an Integer"
description: "Editorial em português de Buy an Integer, do AtCoder Beginner Contest 146, problema C."
problema: https://atcoder.jp/contests/abc146/tasks/abc146_c
---

# Buy an Integer

<!-- editorial:problema -->

## Enunciado resumido

Uma loja vende os inteiros de 1 a $10^9$. O número $N$ custa $A \cdot N + B \cdot d(N)$, em que $d(N)$ é a quantidade de algarismos de $N$. Com $X$ ienes, qual é o maior número que dá para comprar? Se nenhum, imprima 0.

**Limites:** $1 \le A, B \le 10^9$ e $1 \le X \le 10^{18}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se o dinheiro dá para comprar $N$, dá para comprar $N - 1$?

??? dica "Dica 2"

    Com isso, os números se dividem em "dá" e "não dá". Como achar a fronteira sem testar um por um?

## Solução

**Por que testar todos falha.** São $10^9$ números, e calcular o preço de cada um leva vários passos.

**O preço só sobe.** Ao aumentar $N$, tanto $A \cdot N$ quanto o número de algarismos ficam iguais ou maiores. Então, se $N$ cabe no dinheiro, todos os menores também cabem:

$$\underbrace{1, 2, \dots, N_{\max}}_{\text{dá}}, \underbrace{N_{\max} + 1, \dots}_{\text{não dá}}$$

**Busca binária na resposta.** Mantenha dois números:

- `bom`: um que cabe no dinheiro. Começa em 0, que significa não comprar nada;
- `ruim`: um que não serve. Começa em $10^9 + 1$, que a loja não vende.

Teste o do meio. Se cabe, ele vira o novo `bom`. Senão, vira o novo `ruim`. Quando os dois são vizinhos, `bom` é a resposta. São cerca de 30 testes.

!!! exemplo "Exemplo: $A = 10$, $B = 7$ e $X = 100$"

    | $N$ | Preço | Cabe? |
    |---:|---|---|
    | 5 | $50 + 7 = 57$ | sim |
    | 9 | $90 + 7 = 97$ | sim |
    | 10 | $100 + 14 = 114$ | não |

    A fronteira está entre 9 e 10. A resposta é 9.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log 10^9}$

**Memória:** $\bigO{1}$

</div>

O maior preço calculado é $10^9 \cdot 10^9 + 10 \cdot 10^9$, pouco mais de $10^{18}$. Cabe em `long long`.

## Código

```cpp title="Buy an Integer"
--8<-- "editoriais/problemas/abc146-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Começar `ruim` em $10^9$. A resposta nunca poderia ser $10^9$.

    -   Usar `int` no produto $A \cdot N$.

    -   Começar `bom` em 1 sem testá-lo. Quando nem o 1 cabe, a resposta é 0.

**No guia:** [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md#busca-binária-na-resposta) (busca binária na resposta).

**Testes:** os 4 casos oficiais, 300 casos pequenos contra o teste de todos os números e 100 casos grandes contra uma fórmula por quantidade de algarismos. Sem envio ao juiz.

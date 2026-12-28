---
title: "Band Count"
description: "Editorial em português de Band Count, do AtCoder Beginner Contest 482."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Band Count

<!-- editorial:abc482/c -->

## Enunciado resumido

Uma grade com $H$ linhas e $W$ colunas tem $N$ peças em células diferentes; a peça $i$ está em $(R_i, C_i)$. Responda a $Q$ consultas de dois tipos:

-   `1 u d`: quantas peças estão nas linhas de $u$ a $d$?

-   `2 l r`: quantas peças estão nas colunas de $l$ a $r$?

**Limites:** $1 \le H, W \le 10^9$; $1 \le N, Q \le 3 \cdot 10^5$; $1 \le u \le d \le H$; $1 \le l \le r \le W$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Para responder a uma consulta do tipo 1, a coluna da peça importa?

??? dica "Dica 2"

    Com os valores $R_i$ em ordem crescente, onde ficam os que estão entre $u$ e $d$?

## Solução

**Observação 1: linhas e colunas não se misturam.** Uma consulta do tipo 1 só olha os $R_i$, e uma do tipo 2 só olha os $C_i$. O problema em duas dimensões vira dois problemas iguais em uma dimensão: dada uma lista de números, quantos estão no intervalo $[a, b]$?

**Observação 2: na lista ordenada, eles são vizinhos.** A quantidade de valores em $[a, b]$ é

$$
(\text{quantos são} \le b) - (\text{quantos são} < a),
$$

e a busca binária acha cada uma das parcelas. Em C++, `upper_bound` de $b$ aponta para o primeiro valor maior que $b$, e `lower_bound` de $a$ aponta para o primeiro valor maior ou igual a $a$. A diferença entre as duas posições é a resposta.

**Por que as ideias ingênuas falham.** Percorrer as $N$ peças a cada consulta custa até $9 \cdot 10^{10}$ operações. Já um vetor de somas de prefixos indexado pela linha teria $10^9$ posições, o que não cabe na memória.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As peças estão em $(1,1)$, $(2,3)$, $(2,5)$, $(4,3)$ e $(5,7)$. As listas ordenadas são $R = (1, 2, 2, 4, 5)$ e $C = (1, 3, 3, 5, 7)$.

    -   `1 2 4`: em $R$, há $4$ valores até $4$ e $1$ menor que $2$. A resposta é $4 - 1 = 3$.

    -   `2 3 5`: em $C$, há $4$ valores até $5$ e $1$ menor que $3$. A resposta é $3$.

    -   `1 3 3`: em $R$, há $3$ valores até $3$ e $3$ menores que $3$. A resposta é $0$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Band Count"
--8<-- "editoriais/abc482/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Remover valores repetidos. Duas peças na mesma linha contam duas vezes.

    -   Usar `lower_bound` nas duas pontas e perder as peças que estão exatamente em $b$.

    -   Ler e escrever $3 \cdot 10^5$ linhas com `endl` e sem desligar a sincronização de `cin`.

**No guia:** [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md) e [Seção 1.6](../../01-introducao/io-rapido.md).

**Testes:** os 2 exemplos oficiais, 3000 grades aleatórias de até $6 \times 6$ contra a contagem direta e um caso com $N = Q = 3 \cdot 10^5$. Sem envio ao juiz.

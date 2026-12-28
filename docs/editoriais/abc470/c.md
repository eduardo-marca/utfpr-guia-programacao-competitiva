---
title: "Inc, Dec, Xor"
description: "Editorial em português de Inc, Dec, Xor, do AtCoder Beginner Contest 470."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Inc, Dec, Xor

<!-- editorial:abc470/c -->

## Enunciado resumido

Uma sequência $A_1, \ldots, A_N$ começa toda em zero. São dadas $Q$ consultas, de dois tipos:

-   `1 x`: some $1$ a $A_x$;

-   `2`: subtraia $1$ de cada $A_i$ que seja pelo menos $1$.

Depois de cada consulta, imprima o XOR de todos os valores.

**Limites:** $1 \le N, Q \le 5 \cdot 10^5$; $1 \le x \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se só um valor muda, como atualizar o XOR sem percorrer a sequência?

??? dica "Dica 2"

    No tipo 2, os zeros não mudam. Quais índices precisam ser visitados?

??? dica "Dica 3"

    Cada visita do tipo 2 desfaz uma soma de $1$. Quantas somas acontecem, no máximo, na execução inteira?

## Solução

**Observação 1: o XOR se atualiza em tempo constante.** Como $v \oplus v = 0$, aplicar o XOR com o valor antigo de $A_i$ o remove do total. Depois, aplicar o XOR com o valor novo o inclui. São duas operações para cada valor que muda.

**Observação 2: só os positivos mudam no tipo 2.** Guardamos uma lista com os índices de valor positivo. Um índice entra na lista quando seu valor passa de $0$ para $1$. No tipo 2, percorremos a lista, diminuímos cada valor e mantemos só os índices que continuam positivos.

**Por que isso é rápido.** Uma única consulta do tipo 2 pode visitar centenas de milhares de índices, e parece que repetir isso seria caro. Mas cada visita diminui um valor em $1$, e nenhum valor fica negativo. Portanto, o total de visitas não passa do total de somas feitas pelo tipo 1, que é no máximo $Q$. O custo de todas as consultas juntas é $\bigO{Q}$. Essa forma de contar, pela soma e não pelo pior caso de cada operação, é a análise amortizada.

**Por que a ideia ingênua falha.** Percorrer os $N$ valores a cada consulta do tipo 2 custa até $N \cdot Q = 2{,}5 \cdot 10^{11}$ passos, quase todos em posições que valem zero.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | Consulta | $A$ | lista de positivos | XOR |
    |---|---|---|---|
    | `1 2` | $(0, 1)$ | $2$ | 1 |
    | `1 2` | $(0, 2)$ | $2$ | 2 |
    | `1 1` | $(1, 2)$ | $2, 1$ | 3 |
    | `2` | $(0, 1)$ | $2$ | 1 |
    | `2` | $(0, 0)$ | vazia | 0 |

    Foram três somas e três visitas: duas na quarta consulta e uma na quinta.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Inc, Dec, Xor"
--8<-- "editoriais/abc470/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Pôr o índice na lista a cada soma. Ele apareceria repetido, e uma única consulta do tipo 2 o diminuiria mais de uma vez.

    -   Deixar na lista os índices que chegaram a zero. Além de poder torná-los negativos, isso quebra a conta do custo.

    -   Usar `endl` em cada linha. São até $5 \cdot 10^5$ linhas, e esvaziar o buffer em todas elas é lento.

**No guia:** [Seção 3.1](../../03-tecnicas-fundamentais/complexidade.md), que apresenta a análise amortizada, e [Seção 3.8](../../03-tecnicas-fundamentais/bits.md), sobre o XOR.

**Testes:** os 2 exemplos oficiais, 5000 sequências aleatórias de consultas com $N \le 8$ contra a simulação direta e 2 casos com $Q = 5 \cdot 10^5$. Sem envio ao juiz.

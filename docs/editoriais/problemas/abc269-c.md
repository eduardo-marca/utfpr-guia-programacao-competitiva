---
title: "Submask"
description: "Editorial em português de Submask, do AtCoder Beginner Contest 269, problema C."
problema: https://atcoder.jp/contests/abc269/tasks/abc269_c
---

# Submask

<!-- editorial:problema -->

## Enunciado resumido

Dado um inteiro $N$, imprima em ordem crescente todos os inteiros não negativos cujos bits 1 estão em posições onde $N$ também tem bit 1.

**Limites:** $0 \le N < 2^{60}$, e $N$ tem no máximo 15 bits iguais a 1. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Testar todos os números até $N$ é possível com $N$ perto de $2^{60}$?

??? dica "Dica 2"

    Quantas respostas existem, no máximo?

??? dica "Dica 3"

    Imagine que as posições com 0 em $N$ não existam. Como seria contar em binário só nas outras?

## Solução

**Por que testar todos falha.** $N$ pode passar de $10^{18}$. Mas há no máximo $2^{15} = 32768$ respostas, uma para cada forma de escolher entre os 15 bits.

**Pular de uma resposta para a próxima.** Dada a resposta $x$, a próxima é

$$(x - N) \mathbin{\&} N$$

Para entender, pense em somar 1 a $x$ de modo que o "vai um" atravesse as posições onde $N$ tem 0. Isso acontece se essas posições estiverem preenchidas com 1. O número $x$ com todas elas em 1 é `x | ~N`. Como os bits não se sobrepõem, isso é igual a $x + {\sim}N$. Em inteiros de C++, ${\sim}N = -N - 1$. Somando 1:

$$x + {\sim}N + 1 = x - N$$

O `& N` no fim limpa as posições que não são de $N$. O resultado é o menor número válido maior que $x$.

Quando $x = N$, a conta dá 0, e o laço termina.

!!! exemplo "Exemplo: $N = 11$, ou 1011 em binário"

    | $x$ | Binário | $(x - 11) \mathbin{\&} 11$ |
    |---:|---|---:|
    | 0 | 0000 | 1 |
    | 1 | 0001 | 2 |
    | 2 | 0010 | 3 |
    | 3 | 0011 | 8 |
    | 8 | 1000 | 9 |
    | 9 | 1001 | 10 |
    | 10 | 1010 | 11 |
    | 11 | 1011 | 0: fim |

    De 3 para 8, a contagem pulou a posição em que $N$ tem 0.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^b}$

**Memória:** $\bigO{1}$

</div>

$b$ é o número de bits 1 de $N$, no máximo 15. Outro caminho é listar as posições dos bits e montar um número para cada uma das $2^b$ escolhas. O truque conhecido `x = (x - 1) & N` também percorre todas, mas em ordem decrescente.

## Código

```cpp title="Submask"
--8<-- "editoriais/problemas/abc269-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `1 << k` com $k$ acima de 30. Para `long long`, escreva `1LL << k`.

    -   Usar `while (x != 0)` no começo do laço. Como $x$ começa em 0, nada seria impresso.

    -   Imprimir em ordem decrescente.

**No guia:** [Seção 3.8](../../03-tecnicas-fundamentais/bits.md) (manipulação de bits).

**Testes:** os 3 casos oficiais, todos os valores de 0 a 299 contra o teste direto e 20 valores aleatórios com 15 bits espalhados até a posição 59. Sem envio ao juiz.

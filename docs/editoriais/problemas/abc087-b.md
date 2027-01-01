---
title: "Coins"
description: "Editorial em português de Coins, do AtCoder Beginner Contest 87, problema B."
problema: https://atcoder.jp/contests/abc087/tasks/abc087_b
---

# Coins

<!-- editorial:problema -->

## Enunciado resumido

Você tem $A$ moedas de 500, $B$ moedas de 100 e $C$ moedas de 50. De quantas maneiras dá para escolher algumas que somem exatamente $X$? Moedas do mesmo valor são iguais: só importa quantas de cada tipo foram usadas.

**Limites:** $0 \le A, B, C \le 50$, com pelo menos uma moeda, e $50 \le X \le 20000$, múltiplo de 50. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma maneira é descrita por três números. Quais?

??? dica "Dica 2"

    Quantas combinações desses três números existem, no máximo?

??? dica "Dica 3"

    Se você já escolheu as moedas de 500 e de 100, quantas escolhas sobram para as de 50?

## Solução

**O que é uma maneira.** Uma escolha é um trio: $i$ moedas de 500, $j$ de 100 e $k$ de 50, com $0 \le i \le A$, $0 \le j \le B$ e $0 \le k \le C$. Ela vale se $500i + 100j + 50k = X$.

**Testar tudo.** São no máximo $51^3 = 132\,651$ trios. Um computador faz isso em muito menos de um segundo, então três laços resolvem.

**Um laço a menos.** Depois de escolher $i$ e $j$, falta a quantia $X - 500i - 100j$. Só as moedas de 50 podem completá-la, e de um único jeito: $k = \text{falta} / 50$. A escolha vale se a falta não é negativa e se há moedas suficientes, $k \le C$. A divisão é sempre exata, porque todos os valores são múltiplos de 50.

!!! exemplo "Exemplo: o primeiro caso oficial, com 2 moedas de cada e $X = 100$"

    | 500 | 100 | Falta | Moedas de 50 | Vale? |
    |---:|---:|---:|---:|:---:|
    | 0 | 0 | 100 | 2 | sim |
    | 0 | 1 | 0 | 0 | sim |
    | 0 | 2 | −100 | | não |

    Com uma moeda de 500 ou mais, a quantia já passou. A resposta é 2.

<div class="complexidade" markdown>

**Tempo:** $\bigO{A \cdot B}$

**Memória:** $\bigO{1}$

</div>

Com três laços, o tempo é $A \cdot B \cdot C$, e também passa.

## Código

```cpp title="Coins"
--8<-- "editoriais/problemas/abc087-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Começar os laços em 1. Usar zero moedas de um tipo é permitido.

    -   Parar em `i < a` em vez de `i <= a`, e nunca usar todas as moedas.

    -   Esquecer de conferir se há moedas de 50 suficientes.

    -   Contar moedas iguais como diferentes.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md) (busca completa).

**Testes:** os 3 casos oficiais e 300 casos aleatórios contra os três laços. Sem envio ao juiz.

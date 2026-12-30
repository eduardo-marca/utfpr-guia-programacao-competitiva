---
title: "Stones"
description: "Editorial em português de Stones, do AtCoder Educational DP Contest, problema K."
problema: https://atcoder.jp/contests/dp/tasks/dp_k
---

# Stones

<!-- editorial:problema -->

## Enunciado resumido

Há uma pilha com $K$ pedras e um conjunto $A$ com $N$ números. Taro e Jiro jogam alternadamente, e Taro começa. Em cada jogada, o jogador escolhe um $x$ de $A$ e tira exatamente $x$ pedras. Quem não consegue jogar perde. Quem vence, se os dois jogam bem?

**Limites:** $1 \le N \le 100$ e $1 \le K \le 10^5$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Com quantas pedras quem joga perde na hora?

??? dica "Dica 2"

    Se existe uma jogada que deixa o outro em uma situação perdedora, o que você sabe da sua?

??? dica "Dica 3"

    Calcule para 0, 1, 2, ... pedras, nessa ordem.

## Solução

**Por que simular as partidas falha.** O número de partidas possíveis cresce de forma exponencial com $K$.

**Situações, não partidas.** O futuro do jogo depende só de quantas pedras restam. Chame uma quantidade de **vencedora** se quem está na vez consegue forçar a vitória, e de **perdedora** se não consegue:

- $p$ é vencedora se **existe** uma jogada $x$ que deixa $p - x$ perdedora para o outro;
- $p$ é perdedora se **todas** as jogadas deixam quantidades vencedoras, ou se não há jogada.

Como $p$ depende só de quantidades menores, calculamos de 0 até $K$.

!!! exemplo "Exemplo: $A = \{2, 3\}$"

    | Pedras | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
    |---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
    | Situação | P | P | V | V | V | P | P | V |

    Com 4 pedras, tirar 3 deixa 1, que é perdedora: vence. Com 5, as opções deixam 3 ou 2, ambas vencedoras para o outro: perde. Com 7, tirar 2 deixa 5: vence. Esses são os três primeiros casos oficiais ($K = 4$, 5 e 7).

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \cdot K}$

**Memória:** $\bigO{K}$

</div>

## Código

```cpp title="Stones"
--8<-- "editoriais/problemas/dp-k.cpp"
```

!!! cuidado "Erros comuns"

    -   Marcar $p$ como vencedora se alguma jogada leva a uma situação **vencedora**. Ela é vencedora para o adversário.

    -   Tentar um guloso, como tirar sempre o máximo.

    -   Acessar $p - x$ negativo.

**No guia:** [Seção 13.1](../../13-teoria-dos-jogos/imparciais.md) (jogos imparciais).

**Testes:** os 6 casos oficiais, 600 casos aleatórios com até 40 pedras contra uma recursão direta e um caso com $N = 100$ e $K = 10^5$ (0,02 s). Sem envio ao juiz.

---
title: "Deque"
description: "Editorial em português de Deque, do AtCoder Educational DP Contest, problema L."
problema: https://atcoder.jp/contests/dp/tasks/dp_l
---

# Deque

<!-- editorial:problema -->

## Enunciado resumido

Há uma sequência de $N$ números. Taro e Jiro tiram, alternadamente, um número de uma das pontas e somam o valor aos próprios pontos. Taro começa. Taro quer a maior diferença $X - Y$ entre os pontos dele e os de Jiro, e Jiro quer a menor. Qual é a diferença final?

**Limites:** $1 \le N \le 3000$ e $1 \le a_i \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que sobra na mesa é sempre um trecho contínuo. Quantos trechos existem?

??? dica "Dica 2"

    Defina a diferença do ponto de vista de quem está na vez, seja quem for.

??? dica "Dica 3"

    Se você tira a ponta esquerda, ganha $a_l$. O que vale o resto, visto por você, se agora é a vez do outro?

## Solução

**Por que o guloso falha.** Com $10, 100, 10$, qualquer primeira jogada libera o 100. Com $1, 2, 9, 3$, pegar a maior ponta (3) libera o 9, e o certo é pegar o 1. É preciso olhar adiante.

**Um estado por trecho.** Seja $dif(l, r)$ a maior diferença, pontos de quem está na vez menos pontos do outro, no trecho de $l$ a $r$. Quem joga tem duas opções:

- tirar $a_l$: ganha $a_l$, e o outro passa a jogar em $[l + 1, r]$. Lá, a diferença do ponto de vista **dele** é $dif(l + 1, r)$. Do nosso, é o oposto. Total: $a_l - dif(l + 1, r)$;
- tirar $a_r$: $a_r - dif(l, r - 1)$.

$$
dif(l, r) = \max(a_l - dif(l+1, r),\; a_r - dif(l, r-1)), \qquad dif(i, i) = a_i.
$$

Usar sempre o ponto de vista de quem joga evita duas fórmulas, uma para Taro e outra para Jiro.

!!! exemplo "Exemplo: o primeiro caso oficial, com 10, 80, 90, 30"

    | Trecho | Tirar da esquerda | Tirar da direita | $dif$ |
    |---|---:|---:|---:|
    | 10, 80 | $10 - 80$ | $80 - 10$ | 70 |
    | 80, 90 | $80 - 90$ | $90 - 80$ | 10 |
    | 90, 30 | $90 - 30$ | $30 - 90$ | 60 |
    | 10, 80, 90 | $10 - 10$ | $90 - 70$ | 20 |
    | 80, 90, 30 | $80 - 60$ | $30 - 10$ | 20 |
    | todos | $10 - 20$ | $30 - 20$ | 10 |

    A resposta é 10.

**Ordem.** Cada trecho depende de trechos menores. O código percorre $l$ do fim para o começo e, para cada um, $r$ crescendo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N^2}$

</div>

São $9 \cdot 10^6$ números de 64 bits, cerca de 72 MB.

## Código

```cpp title="Deque"
--8<-- "editoriais/problemas/dp-l.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar $dif$ em vez de subtrair.

    -   Usar `int`. A diferença chega a mais de $10^{12}$.

    -   Percorrer os trechos em uma ordem em que os menores ainda não foram calculados.

**No guia:** [Seção 6.4](../../06-programacao-dinamica/intervalos.md#jogos-nas-pontas) (jogos nas pontas).

**Testes:** os 5 casos oficiais, 600 casos aleatórios com até 9 números contra a análise de todas as partidas e um caso com $N = 3000$ (0,08 s). Sem envio ao juiz.

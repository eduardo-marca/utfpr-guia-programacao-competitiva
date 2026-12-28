---
title: "Belt's Can Badge"
description: "Editorial em português de Belt's Can Badge, do AtCoder Beginner Contest 490."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Belt's Can Badge

<!-- editorial:abc490/c -->

## Enunciado resumido

Uma alça de bolsa é uma grade de $2$ linhas e $W$ colunas. As seções marcadas com um ponto (`.`) aceitam no máximo um broche cada; as marcadas com `#` têm uma peça de metal e não aceitam nenhum. Duas seções vizinhas na horizontal ou na vertical não podem ter broche ao mesmo tempo. Calcule o maior número de broches que cabem na alça.

**Limites:** $1 \le W \le 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos broches cabem em uma coluna? Liste as situações possíveis.

??? dica "Dica 2"

    Suponha que as primeiras colunas já foram preenchidas. O que você precisa saber sobre elas para decidir a próxima?

??? dica "Dica 3"

    Guarde três números: o melhor total quando a última coluna está vazia, tem broche em cima ou tem broche embaixo.

## Solução

**Observação 1: cada coluna tem três situações.** As duas seções de uma coluna são vizinhas, então ela fica vazia, com um broche em cima ou com um broche embaixo.

**Observação 2: só a última coluna importa.** Um broche só atrapalha as seções vizinhas. Para decidir a coluna $j$, não interessa como as colunas anteriores a $j - 1$ foram preenchidas, e sim qual é a situação da coluna $j - 1$ e quantos broches já foram postos.

Isso leva a uma DP. Para cada coluna, guardamos o maior total de broches até ela em cada situação: $n$ (nada), $c$ (em cima) e $b$ (embaixo). Ao passar para a próxima coluna:

$$
\begin{aligned}
n' &= \max(n, c, b), \\
c' &= \max(n, b) + 1 \quad \text{se a seção de cima está livre}, \\
b' &= \max(n, c) + 1 \quad \text{se a seção de baixo está livre}.
\end{aligned}
$$

Quando a seção é `#`, a situação é impossível e recebe um valor muito negativo. No começo, $n = 0$ e as outras duas são impossíveis. A resposta é o maior dos três valores depois da última coluna.

A DP está correta porque toda configuração válida cai em exatamente uma das três situações em cada coluna, e as transições proíbem só o que o enunciado proíbe: dois broches lado a lado na mesma linha.

**Por que as ideias ingênuas falham.** Testar todos os conjuntos de seções custa $2^{2W}$. Já o guloso “ponha em cima sempre que der, senão embaixo” erra: no exemplo abaixo, ele começa por cima na coluna 1, trava a coluna 2 e termina com $2$ broches em vez de $3$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    A alça é `..#` em cima e `.#.` embaixo. As seções cinza são de metal, e os círculos mostram a solução ótima:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc490/c-1.svg){ .diagrama }
    </figure>

    |  | nada | em cima | embaixo |
    |---|---|---|---|
    | Início | 0 | — | — |
    | Depois da coluna 1 | 0 | 1 | 1 |
    | Depois da coluna 2 | 1 | 2 | — |
    | Depois da coluna 3 | 2 | — | 3 |

    Na coluna 2, o valor $2$ vem de $b = 1$ na coluna 1. Na coluna 3, o valor $3$ vem de $c = 2$ na coluna 2.

<div class="complexidade" markdown>

**Tempo:** $\bigO{W}$

**Memória:** $\bigO{W}$

</div>

A memória é a das strings lidas; a DP usa só três números.

## Código

```cpp title="Belt's Can Badge"
--8<-- "editoriais/abc490/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Atualizar as três variáveis no próprio lugar. O novo valor de `cima` seria usado no cálculo de `baixo` da mesma coluna.

    -   Contar um broche por coluna com alguma seção livre. Com `..` em cima e `##` embaixo, a resposta é $1$, não $2$.

    -   Tratar a situação impossível como $0$. Isso permite, na próxima coluna, partir de um broche que não existe.

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md). Para grades com mais linhas, a mesma ideia vira a DP sobre perfis ([Seção 6.5](../../06-programacao-dinamica/bitmask.md)).

**Testes:** os 3 exemplos oficiais, todas as $5460$ alças com $W \le 6$ contra a enumeração dos conjuntos de seções e 3 casos com $W = 2 \cdot 10^5$. Sem envio ao juiz.

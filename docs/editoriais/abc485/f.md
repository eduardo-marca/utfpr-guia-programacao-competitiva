---
title: "Big Bridge"
description: "Editorial em português de Big Bridge, do AtCoder Beginner Contest 485."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Big Bridge

<!-- editorial:abc485/f -->

## Enunciado resumido

Há $N$ itens, um de cada. O item $i$ tem preço $c_i$ e valor $v_i$. Cada vez que Takahashi atravessa uma ponte, o preço de todo item que custa pelo menos $1$ cai em $1$. Para cada $j = 0, 1, \ldots, M$, calcule o maior valor total de um conjunto de itens cujo preço total, depois de $j$ travessias, é no máximo $M$.

**Limites:** $1 \le N \le 100$; $1 \le c_i \le M \le 10^4$; $1 \le v_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Depois de $j$ travessias, os itens com $c_i \le j$ são grátis. Entre os outros, quanto cai o preço de um conjunto de $k$ itens?

??? dica "Dica 2"

    Uma mochila que guarde a quantidade de itens serve para vários $j$ ao mesmo tempo. O problema é que a soma dos preços originais pode ser muito maior que $M$. Dá para medir os preços a partir de outro zero?

??? dica "Dica 3"

    Meça cada preço a partir do item pago mais barato. Se esse item custa $d$ agora, $k$ itens custam $k \cdot d$ mais os excessos, e os excessos nunca precisam passar de $M$.

## Solução

**Passo 1: separar os grátis.** Fixado $j$, os itens com $c_i \le j$ custam $0$ e entram todos. Os outros são os *pagos*, com preço $c_i - j \ge 1$. Se ordenamos os itens do mais caro para o mais barato, os pagos são sempre os primeiros da lista. Quando $j$ cresce, essa lista só muda ao passar por algum $c_i$.

**Passo 2: usar um preço de referência.** Suponha que os pagos são os $i$ primeiros, e que $c$ é o preço original do mais barato deles. Chamamos de *excesso* de um item pago a diferença entre o preço dele e $c$. O excesso não depende de $j$, porque os dois preços caem juntos. Com $d = c - j \ge 1$, um conjunto de $k$ itens pagos custa

$$
\text{(soma dos excessos)} + k \cdot d.
$$

Esse total precisa ser no máximo $M$, então só interessam excessos de $0$ a $M$. É isso que mantém a tabela pequena.

**Passo 3: a mochila.** Seja $\mathit{dp}[k][s]$ o maior valor de um conjunto de $k$ itens pagos com soma dos excessos no máximo $s$. Para cada $j$ com esses mesmos itens pagos, a resposta é

$$
\text{(valor dos grátis)} +
\max_{k \,:\, kd \le M} \mathit{dp}[k][M - k d].
$$

**Passo 4: acrescentar um item.** Quando o próximo item da lista passa a ser pago, ele é o novo mais barato, e a referência cai de $c$ para $c'$. O excesso de cada item antigo cresce em $c - c'$, e o de um conjunto de $k$ itens cresce em $k(c - c')$. Na tabela, isso é só um deslocamento:

$$
\mathit{dp}'[k][s] = \mathit{dp}[k][s - k(c - c')],
$$

e a posição é impossível se o índice fica negativo. O item novo tem excesso $0$, e a mochila 0/1 fica simples:

$$
\mathit{dp}''[k + 1][s] =
\max(\mathit{dp}'[k + 1][s],\; \mathit{dp}'[k][s] + v).
$$

Os conjuntos que saem da tabela no deslocamento têm excesso maior que $M$. Eles não fazem falta, porque a referência só cai e o excesso deles só aumenta.

**Por que as ideias ingênuas falham.** Uma mochila para cada $j$ custa $\bigO{N M^2}$, cerca de $10^{10}$ passos. Guardar a soma dos preços originais no lugar dos excessos resolve todos os $j$ de uma vez, mas essa soma vai até $N M = 10^6$, e a tabela fica $100$ vezes maior.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $M = 4$ e os itens, do mais caro para o mais barato, são $(4, 8)$, $(2, 5)$ e $(1, 3)$, em pares (preço, valor). O traço marca o que é impossível. A linha $k = 0$ é sempre $0$.

    | itens pagos | $k$ | $s = 0$ | 1 | 2 | 3 | 4 |
    |---|---|---|---|---|---|---|
    | $(4, 8)$; $c = 4$ | 1 | 8 | 8 | 8 | 8 | 8 |
    | mais $(2, 5)$; $c = 2$ | 1 | 5 | 5 | 8 | 8 | 8 |
    |  | 2 | — | — | 13 | 13 | 13 |
    | mais $(1, 3)$; $c = 1$ | 1 | 3 | 5 | 5 | 8 | 8 |
    |  | 2 | — | 8 | 8 | 11 | 13 |
    |  | 3 | — | — | — | — | 16 |

    -   $j = 4$: tudo é grátis, e a resposta é $16$.

    -   $j = 3$ e $j = 2$: só o item $(4, 8)$ é pago, com $d = 1$ e $d = 2$. Ele cabe, e a resposta é $(5 + 3) + 8 = 16$.

    -   $j = 1$: dois itens são pagos, com $d = 1$. Para $k = 2$, olhamos $\mathit{dp}[2][4 - 2] = 13$. Com o item grátis, $3 + 13 = 16$.

    -   $j = 0$: os três são pagos, com $d = 1$. As opções são $\mathit{dp}[1][3] = 8$, $\mathit{dp}[2][2] = 8$ e $\mathit{dp}[3][1]$, que é impossível. A resposta é $8$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2 M}$

**Memória:** $\bigO{NM}$

</div>

Cada item desloca e atualiza até $N$ linhas de $M + 1$ posições, no total cerca de $10^8$ operações simples. As consultas somam só $\bigO{NM}$.

## Código

```cpp title="Big Bridge"
--8<-- "editoriais/abc485/f.cpp"
```

O deslocamento é feito no próprio vetor, com $s$ decrescente, para que $\mathit{dp}[k][s - k(c - c')]$ ainda tenha o valor antigo quando é lido. Na mochila, $k$ é decrescente pelo mesmo motivo: cada item entra no máximo uma vez.

!!! cuidado "Erros comuns"

    -   Usar o preço $c_i - j$ sem parar no $0$. Os itens baratos ficariam com preço negativo e “pagariam” os outros.

    -   Deslocar todas as linhas na mesma quantidade. O deslocamento é proporcional a $k$.

    -   Esquecer o caso em que há preços repetidos. O intervalo de $j$ entre dois itens de mesmo preço é vazio, e a consulta só acontece depois do último deles.

    -   Esquecer os $j$ a partir do maior preço, em que tudo é grátis.

    -   Somar valores em `int`: a resposta chega a $10^{11}$.

**No guia:** [Seção 6.3](../../06-programacao-dinamica/mochila.md) e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md).

**Testes:** os 3 exemplos oficiais; $20000$ casos com $N \le 7$ e $M \le 12$ contra todos os subconjuntos; $3000$ casos com $N \le 25$ e $M \le 80$ contra uma mochila separada para cada $j$. Com $N = 100$ e $M = 10^4$, medimos só o tempo, abaixo de $0{,}2$ s. Sem envio ao juiz.

---
title: "Monsters"
description: "Editorial em português de Monsters, do AtCoder Beginner Contest 486."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Monsters

<!-- editorial:abc486/d -->

## Enunciado resumido

Takahashi começa no nível $1$ e encontra $N$ monstros, em ordem. O monstro $i$ tem nível $L_i$ e força $P_i$. Se $L_i$ é maior que o nível atual de Takahashi, não há luta. Caso contrário, ele escolhe entre ignorar o monstro e lutar. Lutar gasta $P_i$ de energia e aumenta o nível dele em $1$.

Calcule a menor energia total para derrotar o monstro $N$, ou imprima $-1$ se isso for impossível.

**Limites:** $1 \le N \le 6000$; $1 \le L_i, P_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Depois de passar por alguns monstros, o que é preciso saber do passado para decidir o futuro?

??? dica "Dica 2"

    Dois históricos com o mesmo número de vitórias levam ao mesmo nível. Qual deles vale a pena guardar?

??? dica "Dica 3"

    O limite $N \le 6000$ aceita uma solução $\bigO{N^2}$.

## Solução

O nível é sempre $1$ mais o número de vitórias. Não importa *quais* monstros foram derrotados: o futuro depende só de quantos foram. Entre dois históricos com o mesmo número de vitórias, basta guardar o mais barato.

**Estado.** Seja $\mathit{custo}[v]$ a menor energia gasta para ter exatamente $v$ vitórias entre os monstros já vistos. No início, $\mathit{custo}[0] = 0$ e o resto é infinito.

**Transição.** Ao chegar no monstro $i$, só pode lutar quem tem $v + 1 \ge L_i$. Para esses valores de $v$,

$$
\mathit{custo}[v + 1] \gets
\min(\mathit{custo}[v + 1],\ \mathit{custo}[v] + P_i).
$$

Ignorar o monstro corresponde a manter o valor antigo. Como as duas escolhas estão cobertas e todo histórico se resume a $v$, a DP considera todas as possibilidades. São cerca de $N^2/2 = 1{,}8 \cdot 10^7$ transições.

**Resposta.** O último monstro é obrigatório. Ela é $P_N$ mais o menor $\mathit{custo}[v]$ com $v + 1 \ge L_N$, antes de processar o monstro $N$. Se todos forem infinitos, a resposta é $-1$.

**Uma única linha.** Como na mochila 0/1, usamos um só vetor e percorremos $v$ de trás para a frente. Assim, ao calcular $\mathit{custo}[v + 1]$, o valor $\mathit{custo}[v]$ ainda é o de antes do monstro $i$, e ninguém luta duas vezes com o mesmo monstro.

**Por que a ideia ingênua falha.** É tentador pegar os $L_N - 1$ monstros mais baratos antes do último. No primeiro exemplo, $L_5 = 3$ pede duas vitórias, e as forças mais baratas são $1$ e $10$. Mas o monstro de força $10$ tem nível $2$ e aparece antes do de força $1$: ele só pode ser enfrentado por quem já pagou $1000$ pelo primeiro monstro. A ordem importa.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Cada linha mostra o vetor depois do monstro indicado:

    | Monstro $(L_i, P_i)$ | $v = 0$ | $v = 1$ | $v = 2$ | $v = 3$ |
    |---|---|---|---|---|
    | início | 0 | $\infty$ | $\infty$ | $\infty$ |
    | 1: $(1, 1000)$ | 0 | 1000 | $\infty$ | $\infty$ |
    | 2: $(9, 100)$ | 0 | 1000 | $\infty$ | $\infty$ |
    | 3: $(2, 10)$ | 0 | 1000 | 1010 | $\infty$ |
    | 4: $(1, 1)$ | 0 | 1 | 1001 | 1011 |

    O último monstro exige $v \ge 2$: a resposta é $\min(1001, 1011) + 10000 = 11001$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Monsters"
--8<-- "editoriais/abc486/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int`: a energia total chega a $6000 \cdot 10^9 = 6 \cdot 10^{12}$.

    -   Responder com o menor valor de todo o vetor no fim. Ele pode vir de um histórico que não derrotou o monstro $N$.

    -   Percorrer $v$ em ordem crescente, o que permite derrotar o mesmo monstro várias vezes.

    -   Usar $L_i$ como índice de vetor sem cuidado: ele vai até $10^9$, enquanto o nível nunca passa de $N + 1$.

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md) (estados e transições) e [Seção 6.3](../../06-programacao-dinamica/mochila.md) (o laço de trás para a frente).

**Testes:** os 2 exemplos oficiais, 5000 casos aleatórios com $N \le 10$ contra todos os subconjuntos de monstros e um caso com $N = 6000$. Sem envio ao juiz.

---
title: "Sigma Sha X"
description: "Editorial em português de Sigma Sha X, do AtCoder Beginner Contest 470."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Sigma Sha X

<!-- editorial:abc470/g -->

## Enunciado resumido

É dada uma sequência $A_1, \ldots, A_N$ de inteiros não negativos. O mex de um conjunto é o menor inteiro não negativo que não está nele. Calcule a soma do mex de $A_l, \ldots, A_r$ sobre todos os pares $1 \le l \le r \le N$.

**Limites:** $1 \le N \le 3 \cdot 10^5$; $0 \le A_i \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Fixe $l$ e olhe o mex como função de $r$. Ela pode diminuir?

??? dica "Dica 2"

    Passe de $l$ para $l + 1$, isto é, apague $A_l$. Para quais $r$ o mex muda, e qual é o novo valor?

??? dica "Dica 3"

    Os $r$ que mudam formam um trecho e recebem todos o mesmo valor. Guarde a função em blocos de valores iguais. Quantos blocos podem ser criados e apagados no total?

## Solução

**Passo 1: fixar o início.** Para um $l$ fixo, seja $g(r)$ o mex de $A_l, \ldots, A_r$. Quando $r$ cresce, entram elementos no conjunto, e o mex não diminui. Então $g$ é uma escada que só sobe. Para $l = 1$, calculamos $g$ com um ponteiro que avança. A contribuição de $l$ para a resposta é a soma de $g(r)$ para $r \ge l$.

**Passo 2: apagar $A_l$.** Seja $x = A_l$, e seja $p$ a próxima posição em que $x$ aparece (ou $N + 1$, se não há outra). Ao passar para $l + 1$:

-   se $r \ge p$, o valor $x$ continua no intervalo, e $g(r)$ não muda;

-   se $r < p$ e $g(r) < x$, o mex já era um valor menor que $x$, e continua sendo ele;

-   se $r < p$ e $g(r) > x$, todos os valores menores que $x$ estão no intervalo, e $x$ acaba de sair. O novo mex é exatamente $x$.

O caso $g(r) = x$ não acontece, porque $x$ estava no intervalo. Em resumo, para $r < p$, todo $g(r)$ maior que $x$ vira $x$.

**Passo 3: a mudança é num trecho só.** Como $g$ não diminui, os $r < p$ com $g(r) > x$ são os últimos antes de $p$. Eles formam um trecho que termina em $p - 1$, e nele escrevemos um único valor. A função continua sem diminuir: antes do trecho, os valores são menores que $x$, e de $p$ em diante, são maiores.

**Passo 4: guardar blocos.** Guardamos $g$ como uma lista de blocos consecutivos de valor constante, num `map` do início de cada bloco para o valor dele. Mantemos também a soma de todos os $g(r)$. Para cada $l$:

1.  somamos a soma atual à resposta;

2.  retiramos a posição $r = l$, que deixa de existir;

3.  cortamos o bloco que contém $p$, para que um bloco comece em $p$;

4.  andando de $p$ para a esquerda, apagamos os blocos de valor maior que $x$, corrigindo a soma, e colocamos um bloco de valor $x$ no lugar.

**Por que isso é rápido.** No começo há no máximo $N$ blocos. Cada $l$ cria no máximo três: dois pelos cortes e um pela escrita. Cada bloco é apagado no máximo uma vez, então o laço do item 4 apaga no máximo $4N$ blocos na execução inteira, mesmo que um único $l$ apague muitos.

**Por que a ideia ingênua falha.** Calcular o mex de cada par, mesmo com um ponteiro para cada $l$, visita $N(N+1)/2 \approx 4{,}5 \cdot 10^{10}$ pares.

!!! exemplo "Exemplo: segundo exemplo do enunciado"

    $A = (2, 1, 0, 2, 1, 4)$. Cada linha mostra $g$ antes de apagar $A_l$:

    | $l$ | $A_l$ | $p$ | $g(1)$ | $g(2)$ | $g(3)$ | $g(4)$ | $g(5)$ | $g(6)$ | soma | ao apagar $A_l$ |
    |---|---|---|---|---|---|---|---|---|---|---|
    | 1 | 2 | 4 | 0 | 0 | 3 | 3 | 3 | 3 | 12 | $g(3)$ vira $2$ |
    | 2 | 1 | 5 |  | 0 | 2 | 3 | 3 | 3 | 11 | $g(3)$ e $g(4)$ viram $1$ |
    | 3 | 0 | 7 |  |  | 1 | 1 | 3 | 3 | 8 | de $g(4)$ a $g(6)$, tudo vira $0$ |
    | 4 | 2 | 7 |  |  |  | 0 | 0 | 0 | 0 | nada muda |

    Os inícios $5$ e $6$ também somam $0$. O total é $12 + 11 + 8 = 31$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Sigma Sha X"
--8<-- "editoriais/abc470/g.cpp"
```

O código usa posições a partir de $0$. A chave $n$ do `map` é um bloco falso que marca o fim, e o valor dele nunca entra na soma.

!!! cuidado "Erros comuns"

    -   Fazer a varredura pelo fim $r$, acrescentando elementos. O valor novo do mex não é o mesmo para todos os $l$, e a atualização fica bem mais complicada. Apagar pelo início é o que dá um valor único.

    -   Esquecer o limite $p$. Se $x$ aparece de novo, os intervalos que chegam até lá não perdem nada.

    -   Guardar a soma em `int`. Para um único $l$, ela pode chegar a $N(N+1)/2 \approx 4{,}5 \cdot 10^{10}$.

    -   Criar o vetor `visto` com tamanho $N$. Os valores vão até $N$, e a busca pelo mex pode olhar uma posição além.

**No guia:** [Seção 2.5](../../02-cpp-e-stl/associativos.md), sobre o `map`, e [Seção 3.1](../../03-tecnicas-fundamentais/complexidade.md), sobre análise amortizada. Outra solução guarda $g$ numa segment tree com atribuição em intervalo e soma ([Seção 5.6](../../05-estruturas-de-dados/segtree-lazy.md)). O mex é definido na [Seção 13.3](../../13-teoria-dos-jogos/sprague-grundy.md).

**Testes:** os 3 exemplos oficiais, todas as sequências com $N \le 6$ e 5000 casos aleatórios com $N \le 50$ contra o cálculo direto, além de 3 casos com $N = 3 \cdot 10^5$ e resposta conhecida. Em entradas aleatórias desse tamanho, o tempo ficou perto de $0{,}12$ s. Sem envio ao juiz.

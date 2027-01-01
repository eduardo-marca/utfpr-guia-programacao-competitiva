---
title: "Lazy Segment Tree"
description: "Editorial em português de Lazy Segment Tree, do AtCoder Library Practice Contest, problema L."
problema: https://atcoder.jp/contests/practice2/tasks/practice2_l
---

# Lazy Segment Tree

<!-- editorial:problema -->

## Enunciado resumido

Dado um vetor de bits, processe $Q$ operações: inverter todos os bits de um trecho ou contar as inversões de um trecho, isto é, os pares em que um 1 aparece antes de um 0.

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$. Tempo de 5 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Ao juntar duas metades, que pares novos aparecem? O que é preciso saber de cada metade para contá-los?

??? dica "Dica 2"

    Ao inverter todos os bits, em que se transforma um par (1, 0)? E um par (0, 1)?

??? dica "Dica 3"

    Que informação a mais o nó precisa guardar para saber se atualizar depois de uma inversão?

## Solução

**Juntar duas metades.** As inversões do trecho são as de dentro da esquerda, as de dentro da direita e as que têm o 1 na esquerda e o 0 na direita. Essas últimas são todos os pares possíveis:

`inv = e.inv + d.inv + e.uns * d.zeros`

Então cada nó guarda `zeros`, `uns` e `inv`.

<figure class="figura" markdown="span">
![Nó com os bits 0 1 0 e 0 1 juntados: inversões 1 da esquerda, 0 da direita e 1 entre as metades, total 2.](../../assets/figuras/editoriais/problemas/practice2-l.svg){ .diagrama }
</figure>

**Inverter os bits de um nó inteiro.** Os zeros viram uns e vice-versa: basta trocar os contadores. E as inversões? Cada par (0, 1) vira (1, 0) e passa a contar. Cada par (1, 0) deixa de contar. O novo número de inversões é o antigo número de pares (0, 1).

Por isso, guarde também `inv_rev`, a quantidade de pares com 0 antes de 1. Inverter é fazer duas trocas: `zeros` com `uns`, e `inv` com `inv_rev`.

**Propagação preguiçosa.** Inverter um trecho pode cobrir muitos nós. Quando um nó está todo dentro do trecho, atualize só ele e marque `vira`, para avisar que os filhos estão atrasados. A marca desce quando for preciso entrar no nó. Duas inversões se cancelam, e por isso a marca alterna em vez de só ligar.

!!! exemplo "Exemplo: o vetor 0, 1, 0, 0, 1"

    | Operação | Vetor | Resposta |
    |---|---|---:|
    | contar de 1 a 5 | 0 1 0 0 1 | 2 |
    | inverter de 3 a 4 | 0 1 1 1 1 | |
    | contar de 2 a 5 | 1 1 1 1 | 0 |
    | inverter de 1 a 3 | 1 0 0 1 1 | |
    | contar de 1 a 2 | 1 0 | 1 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Lazy Segment Tree"
--8<-- "editoriais/problemas/practice2-l.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular `inv_rev` só na hora de inverter. Sem ele guardado, seria preciso olhar todos os elementos.

    -   Ligar a marca com `vira = true`. Duas inversões pendentes precisam se anular.

    -   Ler o nó sem descer a marca antes. Os filhos ainda teriam os valores antigos.

    -   Usar `int` para as inversões. Com metade uns e metade zeros, são $10^{10}$.

**No guia:** [Seção 5.6](../../05-estruturas-de-dados/segtree-lazy.md) (propagação preguiçosa) e [Seção 5.7](../../05-estruturas-de-dados/segtree-adaptar.md#a-receita-com-lazy) (escolher o nó e a marca).

**Testes:** o caso oficial, 300 sequências aleatórias contra a conta direta, um caso com $N = Q = 2 \cdot 10^5$ (0,2 s) e um com $10^{10}$ inversões. Sem envio ao juiz.

---
title: "Big Array"
description: "Editorial em português de Big Array, do AtCoder Beginner Contest 61, problema C."
problema: https://atcoder.jp/contests/abc061/tasks/abc061_c
---

# Big Array

<!-- editorial:problema -->

## Enunciado resumido

Um vetor começa vazio. Em cada uma de $N$ operações, entram $b_i$ cópias do número $a_i$. Depois de todas, qual é o $K$-ésimo menor elemento?

**Limites:** $1 \le N \le 10^5$, $1 \le a_i, b_i \le 10^5$ e $1 \le K \le b_1 + \dots + b_N$. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos elementos o vetor pode ter no fim?

??? dica "Dica 2"

    É preciso guardar cada cópia? O que basta saber sobre cada valor?

??? dica "Dica 3"

    Com os valores em ordem, quantas cópias você pode pular de uma vez?

## Solução

**Por que montar o vetor falha.** Ele pode ter $10^5 \cdot 10^5 = 10^{10}$ elementos. Não cabe na memória.

**Contar em vez de guardar.** Os valores vão só até $10^5$. Guarde, para cada valor, quantas cópias existem, e some as operações que repetem o mesmo valor.

**Andar em blocos.** No vetor ordenado, primeiro vêm todas as cópias do 1, depois as do 2, e assim por diante. Percorra os valores em ordem:

- se $K$ é maior que a quantidade de cópias do valor atual, o elemento procurado está mais à frente. Desconte essas cópias de $K$ e avance;
- senão, ele é uma das cópias do valor atual. Essa é a resposta.

!!! exemplo "Exemplo: o primeiro caso oficial, com $K = 4$"

    O vetor seria $1, 2, 2, 3, 3, 3$.

    | Valor | Cópias | $K$ antes | O que fazer |
    |---:|---:|---:|---|
    | 1 | 1 | 4 | descontar: $K = 3$ |
    | 2 | 2 | 3 | descontar: $K = 1$ |
    | 3 | 3 | 1 | parar: a resposta é 3 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{M}$

</div>

$M = 10^5$ é o maior valor. Se os valores fossem até $10^9$, bastaria ordenar os pares $(a_i, b_i)$, com tempo $N \log N$.

## Código

```cpp title="Big Array"
--8<-- "editoriais/problemas/abc061-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int` para $K$ e para as quantidades, que chegam a $10^{10}$.

    -   Usar $K \ge$ cópias na condição de avançar. Com $K$ igual às cópias, o elemento é a última cópia do valor atual.

    -   Guardar `copias[a] = b` em vez de somar. O mesmo valor pode aparecer em várias operações.

**No guia:** [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) (ordenação e aplicações) e [Seção 2.3](../../02-cpp-e-stl/tipos.md) (tipos numéricos e *overflow*).

**Testes:** os 2 casos oficiais, 300 casos aleatórios contra o vetor montado e ordenado e dois casos com $10^{10}$ elementos (0,01 s). Sem envio ao juiz.

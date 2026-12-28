---
title: "Sort Subarray"
description: "Editorial em português de Sort Subarray, do AtCoder Beginner Contest 478."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Sort Subarray

<!-- editorial:abc478/c -->

## Enunciado resumido

É dada uma sequência $A$ de $N$ inteiros. Você faz *exatamente uma* operação: escolhe $K$ posições consecutivas e ordena os valores delas em ordem crescente, sem mexer no resto. Diga se é possível deixar $A$ inteira em ordem crescente (valores iguais podem ficar vizinhos).

**Limites:** $1 \le K < N \le 2 \cdot 10^5$; $1 \le A_i \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se der certo, como fica a sequência no fim? Ela depende do trecho escolhido?

??? dica "Dica 2"

    Compare $A$ com essa sequência final. O que precisa acontecer com as posições em que as duas diferem?

## Solução

**O final é conhecido.** A operação só troca valores de lugar. Se no fim tudo está em ordem, a sequência final é $B$, a versão ordenada de $A$.

**As diferenças precisam caber no trecho.** Sejam $l$ e $r$ a primeira e a última posição em que $A$ e $B$ diferem. Fora do trecho escolhido, nada muda, então $l$ e $r$ precisam estar dentro dele. Isso exige

$$
r - l + 1 \le K.
$$

**E isso basta.** Se a condição vale, existe um trecho de tamanho $K$ que contém $l$ e $r$, porque $K < N$. Fora dele, $A$ já é igual a $B$. Como $A$ e $B$ têm os mesmos valores no total, elas também têm os mesmos valores dentro do trecho. Em $B$, esses valores estão em ordem, então ordenar o trecho de $A$ produz exatamente $B$.

Se $A$ já está ordenada, não há diferença nenhuma, e a resposta é `Yes`: ordenar qualquer trecho não muda nada.

**Por que a ideia ingênua falha.** Testar cada um dos $N - K + 1$ trechos, ordenando e conferindo, custa pelo menos $N$ passos por trecho. No pior caso, passa de $10^{10}$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $K = 6$, as linhas abaixo comparam $A$ e $B$. As posições diferentes estão em negrito.

    | Posição | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
    |---|---|---|---|---|---|---|---|---|---|
    | $A$ | 1 | **4** | 1 | **4** | **2** | **1** | **3** | 5 | 6 |
    | $B$ | 1 | **1** | 1 | **2** | **3** | **4** | **4** | 5 | 6 |

    Temos $l = 2$ e $r = 7$, um trecho de tamanho $6 \le K$, e a resposta é `Yes`. A posição $3$ está no meio e não difere, mas isso não ajuda: o trecho escolhido é contínuo. Com $K = 5$, a resposta seria `No`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Sort Subarray"
--8<-- "editoriais/abc478/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar quantas posições diferem, em vez de medir a distância entre a primeira e a última. No exemplo, são $5$ posições, mas o trecho precisa ter tamanho $6$.

    -   Procurar só a primeira e a última descida ($A_i > A_{i+1}$). Em $(2, 3, 1)$, a única descida está entre as posições $2$ e $3$, mas as três posições mudam.

    -   Esquecer a sequência já ordenada, em que $l$ e $r$ não existem.

**No guia:** [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md), sobre ordenação.

**Testes:** os 3 exemplos oficiais, todas as sequências com $N \le 6$ e valores até $\min(N, 4)$, com todo $K$, contra a definição e um caso com $N = 2 \cdot 10^5$. Sem envio ao juiz.

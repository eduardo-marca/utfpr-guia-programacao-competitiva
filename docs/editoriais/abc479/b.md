---
title: "Longest Rainy Streak"
description: "Editorial em português de Longest Rainy Streak, do AtCoder Beginner Contest 479."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Longest Rainy Streak

<!-- editorial:abc479/b -->

## Enunciado resumido

Uma string $S$ de tamanho $N$ registra o tempo em $N$ dias seguidos: `S` é um dia de sol, e `R`, um dia de chuva. Imprima a maior quantidade de dias de chuva consecutivos, ou $0$ se não choveu nenhuma vez.

**Limites:** $1 \le N \le 100$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Percorra os dias em ordem. O que você precisa lembrar sobre os dias anteriores?

??? dica "Dica 2"

    O que acontece com a sequência atual de chuva quando aparece um dia de sol?

## Solução

Guardamos quantos dias de chuva seguidos terminam no dia atual. Se o dia é `R`, o contador aumenta em $1$. Se é `S`, a sequência acabou, e ele volta a $0$.

Toda sequência de dias de chuva termina em algum dia, e nesse dia o contador vale pelo menos o tamanho dela. Por isso, a resposta é o maior valor que o contador assume.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    | dia | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
    |---|---|---|---|---|---|---|---|
    | $S$ | `R` | `R` | `S` | `R` | `R` | `R` | `S` |
    | contador | 1 | 2 | 0 | 1 | 2 | 3 | 0 |

    O maior valor é $3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Longest Rainy Streak"
--8<-- "editoriais/abc479/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Atualizar a resposta só quando aparece um `S`. Se a maior sequência termina no último dia, ela é esquecida.

    -   Contar o total de dias de chuva, sem zerar o contador.

    -   Trocar as letras: `S` é *sunny* (sol), e `R`, *rainy* (chuva).

**No guia:** [Seção 2.3](../../02-cpp-e-stl/sequenciais.md). A mesma forma de pensar, com “o melhor trecho que termina aqui”, aparece em [Seção 3.1.5](../../03-tecnicas-fundamentais/complexidade.md#kadane).

**Testes:** os 3 exemplos oficiais e todas as strings com $N \le 12$, contra a busca de cada bloco de `R`. Sem envio ao juiz.

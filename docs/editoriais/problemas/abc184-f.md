---
title: "Programming Contest"
description: "Editorial em português de Programming Contest, do AtCoder Beginner Contest 184, problema F."
problema: https://atcoder.jp/contests/abc184/tasks/abc184_f
---

# Programming Contest

<!-- editorial:problema -->

## Enunciado resumido

Uma prova dura $T$ minutos e tem $N$ problemas. O problema $i$ leva $A_i$ minutos. Escolha alguns cujo tempo total não passe de $T$. Qual é o maior tempo total possível?

**Limites:** $1 \le N \le 40$, $1 \le T \le 10^9$ e $1 \le A_i \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma tabela de mochila indexada pelo tempo teria quantas posições? E quantos subconjuntos há com $N = 40$?

??? dica "Dica 2"

    E se você dividisse os problemas em dois grupos de 20?

??? dica "Dica 3"

    Fixada a soma do primeiro grupo, qual é a melhor soma do segundo? Como achá-la rápido?

## Solução

**Por que o óbvio falha.** São $2^{40} \approx 10^{12}$ subconjuntos. A DP da mochila precisaria de uma posição para cada tempo até $10^9$, para cada problema: $4 \cdot 10^{10}$ passos.

**Encontro no meio.** Divida os problemas em duas metades de 20. Cada metade tem só $2^{20} \approx 10^6$ subconjuntos. Calcule todas as somas de cada uma e guarde em duas listas, `esq` e `dir`. Todo subconjunto é uma soma de `esq` mais uma de `dir`.

**Combinar.** Testar todos os pares voltaria a $10^{12}$. Mas, para uma soma $x$ de `esq`, só interessa a maior de `dir` que não passa de $T - x$.

Ordene as duas listas e use dois ponteiros: percorra `esq` em ordem crescente e `dir` a partir do fim. Como $x$ só cresce, o limite $T - x$ só diminui, e o ponteiro em `dir` nunca volta. Cada lista é percorrida uma vez.

O ponteiro sempre para em algum lugar, porque `dir[0]` é 0, a soma do conjunto vazio, e $x \le T$.

!!! exemplo "Exemplo: tempos 2, 3, 5, 7 e 11, com $T = 17$"

    A metade `esq` tem 2 e 3, com somas $0, 2, 3, 5$. A metade `dir` tem 5, 7 e 11, com somas $0, 5, 7, 11, 12, 16, 18, 23$.

    | $x$ | $T - x$ | Maior soma em `dir` | Total |
    |---:|---:|---:|---:|
    | 0 | 17 | 16 | 16 |
    | 2 | 15 | 12 | 14 |
    | 3 | 14 | 12 | 15 |
    | 5 | 12 | 12 | **17** |

    A resposta é 17: os problemas de 2, 3, 5 e 7 minutos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^{N/2} \cdot N}$

**Memória:** $\bigO{2^{N/2}}$

</div>

Uma busca binária em `dir` para cada $x$ tem a mesma complexidade e também passa.

## Código

```cpp title="Programming Contest"
--8<-- "editoriais/problemas/abc184-f.cpp"
```

!!! cuidado "Erros comuns"

    -   Guardar as somas em `int`. Vinte valores de $10^9$ passam do limite.

    -   Esquecer o conjunto vazio nas listas. A melhor escolha pode estar toda em uma metade.

    -   Continuar quando $x > T$. O ponteiro sairia do começo de `dir`.

**No guia:** [Seção 4.3](../../04-paradigmas/meet-in-the-middle.md) (*meet in the middle*) e [Seção 3.4](../../03-tecnicas-fundamentais/dois-ponteiros.md) (dois ponteiros).

**Testes:** os 4 casos oficiais, 300 casos aleatórios contra todas as somas possíveis e quatro casos com $N = 40$ (0,17 s). Sem envio ao juiz.

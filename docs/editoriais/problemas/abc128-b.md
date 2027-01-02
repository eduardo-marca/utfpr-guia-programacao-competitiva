---
title: "Guidebook"
description: "Editorial em português de Guidebook, do AtCoder Beginner Contest 128, problema B."
problema: https://atcoder.jp/contests/abc128/tasks/abc128_b
---

# Guidebook

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ restaurantes, numerados de 1 a $N$. De cada um, sabemos a cidade e a nota, e não há duas notas iguais. Mostre os números dos restaurantes ordenados pelo nome da cidade, em ordem alfabética, e, na mesma cidade, da maior nota para a menor.

**Limites:** $1 \le N \le 100$, nomes com 1 a 10 letras minúsculas e notas de 0 a 100. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Ordenar só as cidades não basta. O que precisa andar junto com cada nome?

??? dica "Dica 2"

    Como o C++ compara dois pares ou duas tuplas?

??? dica "Dica 3"

    A ordem padrão é crescente. Que truque faz a maior nota vir primeiro?

## Solução

**Três informações juntas.** Depois de ordenar, ainda precisamos do número original de cada restaurante. Por isso, guardamos a cidade, a nota e o número em uma só `tuple`.

**Como tuplas são comparadas.** O C++ compara o primeiro campo. Se há empate, compara o segundo, e assim por diante. Com a cidade em primeiro e a nota em segundo, a ordem é quase a pedida.

**Inverter a nota.** Falta que a maior nota venha antes. Guarde a nota **negativa**: como $-50 < -35$, a ordem crescente dos negativos é a ordem decrescente das notas.

!!! exemplo "Exemplo: o primeiro caso oficial, já ordenado"

    | Cidade | Nota guardada | Número |
    |---|---:|---:|
    | `kazan` | −50 | 3 |
    | `kazan` | −35 | 4 |
    | `khabarovsk` | −40 | 6 |
    | `khabarovsk` | −20 | 1 |
    | `moscow` | −60 | 5 |
    | `moscow` | −10 | 2 |

    A saída é a última coluna: 3, 4, 6, 1, 5, 2.

Outra opção é escrever uma função de comparação para o `sort`. Ela é mais longa, mas serve quando não dá para trocar o sinal, como em textos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

Cada comparação de nomes olha até 10 letras.

## Código

```cpp title="Guidebook"
--8<-- "editoriais/problemas/abc128-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Mostrar a posição depois da ordenação em vez do número original.

    -   Ordenar tudo em ordem crescente e depois inverter a lista. As cidades também ficam invertidas.

    -   Em uma função de comparação, usar `<=`. O `sort` exige que um elemento não seja menor que ele mesmo.

**No guia:** [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) (ordenação) e [Seção 2.7](../../02-cpp-e-stl/algoritmos.md) (algoritmos da biblioteca padrão).

**Testes:** os 2 casos oficiais e 300 listas aleatórias, com até 100 restaurantes, contra a contagem de quantos vêm antes de cada um. Sem envio ao juiz.

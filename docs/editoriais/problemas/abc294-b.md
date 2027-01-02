---
title: "ASCII Art"
description: "Editorial em português de ASCII Art, do AtCoder Beginner Contest 294, problema B."
problema: https://atcoder.jp/contests/abc294/tasks/abc294_b
---

# ASCII Art

<!-- editorial:problema -->

## Enunciado resumido

Uma matriz $H \times W$ tem inteiros de 0 a 26. Imprima a matriz trocando 0 por ponto e cada número de 1 a 26 pela letra maiúscula dessa posição no alfabeto (1 é `A`, 26 é `Z`).

**Limites:** $1 \le H, W \le 100$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Como o C++ guarda um `char`? O que é `'A' + 1`?

??? dica "Dica 2"

    Se 1 vira `A`, quanto é preciso somar a `'A'` para o número $a$?

## Solução

**Letras são números.** Um `char` guarda o código da letra, e as maiúsculas têm códigos seguidos. `'A' + 1` é o código do `B`, e `'A' + 25`, o do `Z`.

Como a contagem do problema começa em 1, a letra do número $a$ é `'A' + a - 1`. O zero é um caso à parte e vira ponto.

**Voltar para `char`.** A soma de um `char` com um `int` é um `int`. Sem a conversão `char(...)`, um `cout` mostraria 66 em vez de `B`.

Leia um número por vez, acrescente o caractere a uma `string` e imprima a linha quando ela terminar. Não é preciso guardar a matriz.

!!! exemplo "Exemplo: o primeiro caso oficial"

    | Números | Conta | Linha |
    |---|---|---|
    | 0 1 2 | ponto, `'A' + 0`, `'A' + 1` | `.AB` |
    | 0 0 3 | ponto, ponto, `'A' + 2` | `..C` |

<div class="complexidade" markdown>

**Tempo:** $\bigO{H \cdot W}$

**Memória:** $\bigO{W}$

</div>

## Código

```cpp title="ASCII Art"
--8<-- "editoriais/problemas/abc294-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o $-1$, o que troca `A` por `B` e faz o 26 virar `[`, o caractere depois do `Z`.

    -   Imprimir espaços entre as letras.

    -   Trocar $H$ por $W$ nos laços. O erro não aparece em matrizes quadradas.

**No guia:** [Seção 2.4](../../02-cpp-e-stl/sequenciais.md) (contêineres sequenciais) e [Seção 2.1](../../02-cpp-e-stl/primeiros-passos.md) (primeiros passos em C++).

**Testes:** os 4 casos oficiais e 100 matrizes aleatórias. Sem envio ao juiz.

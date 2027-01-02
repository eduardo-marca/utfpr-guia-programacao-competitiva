---
title: "Product"
description: "Editorial em português de Product, do AtCoder Beginner Contest 86, problema A."
problema: https://atcoder.jp/contests/abc086/tasks/abc086_a
---

# Product

<!-- editorial:problema -->

## Enunciado resumido

São dados dois inteiros positivos, $a$ e $b$. Diga se o produto deles é par (`Even`) ou ímpar (`Odd`).

**Limites:** $1 \le a, b \le 10000$. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Como saber se um número é par usando o resto de uma divisão?

??? dica "Dica 2"

    O maior produto possível cabe em um `int`?

## Solução

**Par ou ímpar.** Um número é par quando o resto da divisão por 2 é zero. Em C++, o operador `%` dá o resto: `x % 2 == 0` testa se $x$ é par.

Então basta multiplicar e testar. O maior produto é $10000 \cdot 10000 = 10^8$, que cabe em um `int` (o limite é cerca de $2 \cdot 10^9$).

!!! exemplo "Exemplo: os casos oficiais"

    | $a$ | $b$ | Produto | Resto por 2 | Saída |
    |---:|---:|---:|---:|---|
    | 3 | 4 | 12 | 0 | `Even` |
    | 1 | 21 | 21 | 1 | `Odd` |

**Sem multiplicar.** O produto é ímpar só quando os dois números são ímpares. Basta um deles ser par para o produto ter um fator 2. Essa versão serve mesmo quando o produto não cabe em nenhum tipo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Product"
--8<-- "editoriais/problemas/abc086-a.cpp"
```

!!! cuidado "Erros comuns"

    -   Escrever `=` no lugar de `==` dentro do `if`. O primeiro guarda um valor, e o segundo compara.

    -   Errar as letras da saída. O juiz espera `Even` e `Odd`, com a primeira maiúscula.

    -   Trocar os dois casos.

**No guia:** [Seção 2.1](../../02-cpp-e-stl/primeiros-passos.md) (primeiros passos em C++) e [Seção 1.4](../../01-introducao/lendo-problema.md) (lendo e analisando um problema).

**Testes:** os 2 casos oficiais, todos os pares até 12 e o maior caso. Sem envio ao juiz.

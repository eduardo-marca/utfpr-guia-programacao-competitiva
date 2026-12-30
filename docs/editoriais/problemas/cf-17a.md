---
title: "Noldbach Problem"
description: "Editorial em português de Noldbach Problem, do Codeforces."
problema: https://codeforces.com/problemset/problem/17/A
---

# Noldbach Problem

<!-- editorial:problema -->

## Enunciado resumido

Dois primos são **vizinhos** se não há outro primo entre eles. Alguns primos são a soma de dois primos vizinhos mais 1, como $19 = 7 + 11 + 1$. Diga se há pelo menos $k$ primos assim entre 2 e $n$.

**Limites:** $2 \le n \le 1000$ e $0 \le k \le 1000$. Tempo de 2 segundos e memória de 64 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Em vez de testar cada primo até $n$ como soma, comece pelos pares de vizinhos. Quantos são?

??? dica "Dica 2"

    Para cada par de vizinhos $p$ e $q$, o número $p + q + 1$ é primo e cabe em $n$?

## Solução

**Percorrer os pares.** Há só 168 primos até 1000, e cada um tem um próximo. Para cada par de vizinhos $p < q$, calcule $p + q + 1$. Se o resultado é primo e não passa de $n$, conte 1.

Pares diferentes dão somas diferentes, porque ao avançar os dois primos crescem. Assim, nenhum número é contado duas vezes. E como a soma só cresce, podemos parar quando ela passa de $n$.

!!! exemplo "Exemplo: os casos oficiais"

    | Vizinhos | Soma mais 1 | É primo? |
    |---|---:|:---:|
    | 2, 3 | 6 | não |
    | 3, 5 | 9 | não |
    | 5, 7 | 13 | **sim** |
    | 7, 11 | 19 | **sim** |
    | 11, 13 | 25 | não |
    | 13, 17 | 31 | **sim** |
    | 17, 19 | 37 | **sim** |
    | 19, 23 | 43 | **sim** |

    Até $n = 27$ são 2 (13 e 19), e com $k = 2$ a resposta é `YES`. Até $n = 45$ são 5, menos que $k = 7$: `NO`.

**Testar primos.** Com números até 1000, basta tentar os divisores até a raiz. O código guarda só o último primo visto, que é o vizinho do próximo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \sqrt{n}}$

**Memória:** $\bigO{1}$

</div>

O crivo de Eratóstenes também serve, e é a melhor escolha para limites maiores.

## Código

```cpp title="Noldbach Problem"
--8<-- "editoriais/problemas/cf-17a.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar primos que não são vizinhos.

    -   Responder `YES` só quando a quantidade é exatamente $k$. O pedido é **pelo menos** $k$.

    -   Contar somas maiores que $n$.

    -   Tratar 1 como primo.

**No guia:** [Seção 10.4](../../10-teoria-dos-numeros/crivo.md) (crivo de Eratóstenes).

**Testes:** os casos oficiais e todos os $n$ de 2 a 1000, com quatro valores de $k$ cada, contra outra forma de contar. Sem envio ao juiz.

---
title: "Divisores"
description: "Editorial em português de Divisores, da primeira fase da Maratona SBC de 2016."
problema: https://judge.beecrowd.com/pt/problems/view/2238
---

# Divisores

<!-- editorial:problema -->

## Enunciado resumido

São dados quatro inteiros $A$, $B$, $C$ e $D$. Ache o menor inteiro positivo $n$ tal que:

- $A$ divide $n$;
- $B$ **não** divide $n$;
- $n$ divide $C$;
- $n$ **não** divide $D$.

Se não existir, imprima $-1$.

**Limites:** $1 \le A, B, C, D \le 10^9$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Testar todos os $n$ até $10^9$ é lento. Qual das quatro condições deixa menos candidatos?

??? dica "Dica 2"

    $n$ precisa ser um divisor de $C$. Como listar todos os divisores sem ir até $C$?

## Solução

**Por que testar tudo falha.** São até $10^9$ candidatos, com quatro divisões cada.

**A condição que mais restringe.** $n$ divide $C$, então basta olhar para os divisores de $C$. Um número até $10^9$ tem no máximo $1344$ divisores.

**Listar os divisores.** Eles vêm em pares: se $i$ divide $C$, então $C / i$ também divide. Em cada par, um dos dois é no máximo $\sqrt C$, senão o produto passaria de $C$. Percorrendo $i$ até $\sqrt C \approx 31\,623$, achamos os dois de cada par.

**Testar.** Para cada divisor $n$, confira as outras três condições com o operador de resto e guarde o menor que passa. Como os pares não saem em ordem, é preciso comparar todos, e não parar no primeiro.

!!! exemplo "Exemplo: A = 2, B = 12, C = 8, D = 2"

    | $n$ | $2$ divide $n$? | $12$ não divide $n$? | $n$ não divide $2$? |
    |---|---|---|---|
    | 1 | não | | |
    | 2 | sim | sim | não |
    | 4 | sim | sim | sim |
    | 8 | sim | sim | sim |

    Os divisores de $8$ que servem são $4$ e $8$. A resposta é $4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt C}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Divisores"
--8<-- "editoriais/problemas/beecrowd-2238.cpp"
```

!!! cuidado "Erros comuns"

    -   Trocar o sentido da divisão. "$A$ divide $n$" é `n % a == 0`, e "$n$ divide $C$" é `c % n == 0`.

    -   Parar no primeiro $i$ que serve, sem lembrar que um par anterior pode ter guardado um $C / i$ válido. O código compara todos.

    -   Escrever `i * i <= c` com `int`. Aqui ainda cabe, mas com limites maiores estoura. O código usa `long long`.

    -   Percorrer só os múltiplos de $A$ até $C$. Com $A = 1$, volta a ser $10^9$.

**No guia:** [Seção 10.5](../../10-teoria-dos-numeros/fatoracao.md) (divisores) e [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md) (divisibilidade).

**Testes:** os 2 exemplos oficiais, 600 casos aleatórios contra a busca em todos os $n$ e um caso com $C = 10^9$. Sem envio ao juiz.

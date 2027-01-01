---
title: "Factorial and Multiple"
description: "Editorial em português de Factorial and Multiple, do AtCoder Beginner Contest 280, problema D."
problema: https://atcoder.jp/contests/abc280/tasks/abc280_d
---

# Factorial and Multiple

<!-- editorial:problema -->

## Enunciado resumido

Dado $K$, encontre o menor inteiro positivo $N$ em que $N!$ é múltiplo de $K$.

**Limites:** $2 \le K \le 10^{12}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se $K$ é um primo grande, qual é a resposta? Dá para calcular fatoriais até lá?

??? dica "Dica 2"

    Escreva $K$ como produto de potências de primos. O que $N!$ precisa ter para ser múltiplo de $K$?

??? dica "Dica 3"

    Quantos fatores 2 tem $6!$? De onde eles vêm?

## Solução

**Por que multiplicar até dar falha.** Se $K$ é primo, a resposta é o próprio $K$, que pode passar de $10^{11}$. São passos demais.

**Olhar os primos.** Fatore $K = p_1^{e_1} p_2^{e_2} \cdots$. O fatorial $N!$ é múltiplo de $K$ quando tem pelo menos $e_i$ fatores $p_i$, **para cada** primo. As exigências são independentes, e todas precisam valer. Então a resposta é a maior entre os $N$ que cada primo exige.

**Um primo.** Os fatores $p$ de $N!$ vêm dos múltiplos de $p$: $p, 2p, 3p, \dots$ Alguns trazem mais de um, como $p^2$. Percorra os múltiplos e desconte de $e$ quantos fatores cada um traz. Quando $e$ acaba, o múltiplo atual é o menor $N$.

Como $K \le 10^{12} < 2^{40}$, o expoente é no máximo 39, e são poucos passos.

**Fatorar.** Divida por $p = 2, 3, 4, \dots$ enquanto $p^2 \le K$. Se sobra um número maior que 1, ele é um primo com expoente 1, e exige $N$ igual a ele.

!!! exemplo "Exemplo: $K = 720 = 2^4 \cdot 3^2 \cdot 5$"

    Para $2^4$, percorra os múltiplos de 2:

    | Múltiplo | Fatores 2 | Ainda faltam |
    |---:|---:|---:|
    | 2 | 1 | 3 |
    | 4 | 2 | 1 |
    | 6 | 1 | 0 |

    O primo 2 exige $N = 6$. O 3 também exige 6, com os múltiplos 3 e 6, e o 5 exige 5. A resposta é 6. De fato, $6! = 720$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt{K}}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Factorial and Multiple"
--8<-- "editoriais/problemas/abc280-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Responder com o maior fator primo. Para $K = 4$, seria 2, mas $2! = 2$. A resposta é 4.

    -   Responder $p \cdot e$. Para $2^4$, daria 8, e o 4 já traz dois fatores.

    -   Guardar $p$ em `int` e calcular $p \cdot p$. Com $p$ perto de $10^6$, estoura.

    -   Esquecer o primo que sobra no fim da fatoração.

**No guia:** [Seção 10.5](../../10-teoria-dos-numeros/fatoracao.md) (fatoração e divisores).

**Testes:** os 3 casos oficiais, todos os $K$ de 2 a 699 contra o cálculo direto do fatorial e seis casos grandes (menos de 0,01 s). Sem envio ao juiz.

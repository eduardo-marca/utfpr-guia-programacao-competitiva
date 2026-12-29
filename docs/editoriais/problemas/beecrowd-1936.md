---
title: "Fatorial"
description: "Editorial em português de Fatorial, da primeira fase da Maratona SBC de 2015."
problema: https://judge.beecrowd.com/pt/problems/view/1936
---

# Fatorial

<!-- editorial:problema -->

## Enunciado resumido

Dado um inteiro $N$, escreva-o como soma de fatoriais de inteiros positivos, que podem se repetir, usando a menor quantidade possível deles. Imprima essa quantidade.

**Limites:** $1 \le N \le 10^5$. Tempo de 1 segundo e memória de 200 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos fatoriais não passam de $10^5$? Escreva todos.

??? dica "Dica 2"

    Pense em troco: os fatoriais são as notas. Qual nota você usaria primeiro?

??? dica "Dica 3"

    Usar a maior nota nem sempre funciona em problemas de troco. O que os fatoriais têm de especial? Compare $k!$ com $(k+1)!$.

## Solução

Só interessam os fatoriais até $8! = 40\,320$, porque $9! = 362\,880$ já passa do limite. São as "notas" $1, 2, 6, 24, 120, 720, 5040, 40320$, e queremos formar $N$ com o menor número delas.

**O guloso.** Use a maior nota que cabe, quantas vezes der, e siga para a próxima com o que sobrou.

**Por que não é óbvio.** Em troco com notas quaisquer, isso falha. Com as notas $1, 3, 4$ e o valor $6$, o guloso dá $4 + 1 + 1$, com três notas, e o melhor é $3 + 3$, com duas.

**Por que aqui funciona.** Cada fatorial divide o seguinte: $(k + 1)! = (k + 1) \cdot k!$. Numa solução ótima, o fatorial $k!$ aparece no máximo $k$ vezes, porque $k + 1$ cópias dele poderiam ser trocadas por um único $(k+1)!$. Então tudo o que uma solução ótima forma com fatoriais menores que $m!$ vale no máximo

$$
1 \cdot 1! + 2 \cdot 2! + \dots + (m - 1)(m - 1)! = m! - 1.
$$

A igualdade vem de $k \cdot k! = (k + 1)! - k!$: na soma, quase tudo se cancela. Ou seja, os menores sozinhos nunca completam $m!$. Enquanto o que resta for pelo menos $m!$, a solução ótima **precisa** usar mais um $m!$, que é exatamente o que o guloso faz.

!!! exemplo "Exemplo: N = 10 e N = 100"

    | $N$ | Divisões | Soma | Quantidade |
    |---|---|---|---|
    | 10 | $10 = 1 \cdot 6 + 4$; $4 = 2 \cdot 2$ | $3! + 2! + 2!$ | 3 |
    | 100 | $100 = 4 \cdot 24 + 4$; $4 = 2 \cdot 2$ | $4 \cdot 4! + 2 \cdot 2!$ | 6 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

São sempre $8$ divisões. Uma DP de troco, com $8N$ passos, também passaria com esse limite, e é uma boa saída quando você não tem certeza de que o guloso funciona.

## Código

```cpp title="Fatorial"
--8<-- "editoriais/problemas/beecrowd-1936.cpp"
```

!!! cuidado "Erros comuns"

    -   Incluir $0! = 1$ como uma nota a mais. Ele tem o mesmo valor de $1!$ e não muda nada, e o enunciado só permite inteiros positivos.

    -   Calcular fatoriais até $N$. O valor estoura o `int` a partir de $13!$.

    -   Confiar no guloso em qualquer problema de troco. Ele vale aqui porque cada fatorial divide o próximo.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) (algoritmos gulosos) e [Seção 6.2](../../06-programacao-dinamica/classicos.md) (problema do troco com DP).

**Testes:** os 2 exemplos oficiais e cerca de mil valores, incluindo todos até $299$ e $N = 10^5$, contra a DP de troco. Sem envio ao juiz.

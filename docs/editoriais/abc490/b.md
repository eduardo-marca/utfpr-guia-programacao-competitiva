---
title: "Ring of Can Badges"
description: "Editorial em português de Ring of Can Badges, do AtCoder Beginner Contest 490."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Ring of Can Badges

<!-- editorial:abc490/b -->

## Enunciado resumido

Dois anéis têm $N$ broches cada, nas posições de $1$ a $N$ em sentido horário. O broche da posição $i$ tem cor $A_i$ no primeiro anel e $B_i$ no segundo. Podemos girar o segundo anel quantas vezes quisermos: em cada giro, o broche da posição $i$ vai para a posição $i + 1$, e o da posição $N$ vai para a posição $1$. Calcule o maior número possível de posições em que os dois anéis têm a mesma cor.

**Limites:** $1 \le N \le 100$; $1 \le A_i, B_i \le 8$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas configurações diferentes o segundo anel pode ter?

??? dica "Dica 2"

    Depois de $r$ giros, onde está o broche que começou na posição $i$?

## Solução

**São só $N$ configurações.** Depois de $N$ giros, todo broche volta ao lugar de onde saiu. Então basta testar $r = 0, 1, \ldots, N - 1$ giros.

**Não é preciso girar o vetor.** Com posições numeradas de $0$ a $N - 1$, o broche que começou em $i$ está em $(i + r) \bmod N$ depois de $r$ giros. Para cada $r$, contamos quantos $i$ satisfazem

$$
B_i = A_{(i + r) \bmod N}
$$

e ficamos com a maior contagem.

São $N$ giros com $N$ comparações: no máximo $10^4$ passos. Aqui a ideia direta já resolve, e não há o que otimizar.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    $A = (1, 2, 1, 2, 3)$ e $B = (2, 1, 3, 1, 2)$. As posições em que as cores coincidem estão em negrito:

    | Giros | Segundo anel | Coincidências |
    |---|---|---|
    | 0 | 2 1 3 1 2 | 0 |
    | 1 | 2 **2** **1** 3 1 | 2 |
    | 2 | **1** **2** 2 1 **3** | 3 |
    | 3 | 3 1 2 **2** 1 | 1 |
    | 4 | **1** 3 **1** **2** 2 | 3 |

    A resposta é $3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Ring of Can Badges"
--8<-- "editoriais/abc490/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o caso sem nenhum giro. O enunciado permite zero giros.

    -   Calcular `(i - r) % n` com $i < r$. Em C++, o resto de um número negativo não é positivo, e o índice sai do vetor. Use a soma, como no código, ou `(i - r + n) % n`.

    -   Comparar as cores como conjuntos, sem olhar as posições.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md) e [Seção 10.3](../../10-teoria-dos-numeros/modular.md) (restos de números negativos).

**Testes:** os 3 exemplos oficiais e 3000 casos aleatórios, com todos os valores de $N$ até $100$, contra a simulação giro a giro. Sem envio ao juiz.

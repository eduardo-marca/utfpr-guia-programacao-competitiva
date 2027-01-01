---
title: "Islands War"
description: "Editorial em português de Islands War, do AtCoder Beginner Contest 103, problema D."
problema: https://atcoder.jp/contests/abc103/tasks/abc103_d
---

# Islands War

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ ilhas em fila, e a ponte $i$ liga a ilha $i$ à $i + 1$. Cada um de $M$ pedidos diz que não deve ser possível ir da ilha $a_i$ à ilha $b_i$. Qual é o menor número de pontes a remover para atender a todos?

**Limites:** $2 \le N \le 10^5$, $1 \le M \le 10^5$ e $1 \le a_i < b_i \le N$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quais pontes atendem ao pedido $(a, b)$?

??? dica "Dica 2"

    Olhe o pedido que termina mais cedo. Alguma ponte precisa ser removida dentro dele. Qual é a mais útil para os outros?

## Solução

**Traduzir.** Para separar as ilhas $a$ e $b$, é preciso remover pelo menos uma das pontes $a, a + 1, \dots, b - 1$. Cada pedido é um intervalo de pontes, e queremos o menor conjunto de pontes que toca todos os intervalos.

**A escolha gulosa.** Olhe o pedido com o menor $b$. Alguma ponte dele tem que sair. Escolha a última, $b - 1$: todos os outros pedidos terminam depois ou junto, então quanto mais à direita, mais deles são atendidos.

O algoritmo:

1. ordene os pedidos por $b$;
2. guarde a última ponte removida;
3. para cada pedido, se a última removida é pelo menos $a$, ele já está atendido. Senão, remova a ponte $b - 1$.

Basta comparar com $a$, porque a última ponte removida nunca passa de $b - 1$ nessa ordem.

**Por que é ótimo.** Cada vez que o algoritmo remove uma ponte, o pedido atual começa depois da última removida. Os pedidos que causaram remoções não têm pontes em comum. Qualquer solução precisa de uma ponte diferente para cada um deles, ou seja, de pelo menos tantas quanto o algoritmo usou.

<figure class="figura" markdown="span">
![Nove ilhas em fila e os cinco pedidos como intervalos, em ordem de fim. Remover as pontes 4 e 8 corta todos.](../../assets/figuras/editoriais/problemas/abc103-d.svg){ .diagrama }
</figure>

!!! exemplo "Exemplo: o segundo caso oficial"

    | Pedido, por $b$ | Última removida | O que fazer |
    |---|---:|---|
    | 3 a 5 | nenhuma | remover a ponte 4 |
    | 4 a 6 | 4 | $4 \ge 4$: atendido |
    | 2 a 7 | 4 | atendido |
    | 1 a 8 | 4 | atendido |
    | 7 a 9 | 4 | $4 < 7$: remover a ponte 8 |

    São 2 pontes.

<div class="complexidade" markdown>

**Tempo:** $\bigO{M \log M}$

**Memória:** $\bigO{M}$

</div>

## Código

```cpp title="Islands War"
--8<-- "editoriais/problemas/abc103-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Ordenar por $a$. O primeiro pedido pode ser muito longo, e a escolha dele atrapalha os outros.

    -   Remover a ponte $b$, que fica depois da ilha $b$ e não separa nada.

    -   Remover a primeira ponte do intervalo em vez da última.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) (algoritmos gulosos).

**Testes:** os 3 casos oficiais, 300 casos aleatórios contra todos os conjuntos de pontes e dois casos com cerca de $10^5$ pedidos (0,02 s). Sem envio ao juiz.

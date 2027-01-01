---
title: "Sorting Queries"
description: "Editorial em português de Sorting Queries, do AtCoder Beginner Contest 217, problema E."
problema: https://atcoder.jp/contests/abc217/tasks/abc217_e
---

# Sorting Queries

<!-- editorial:problema -->

## Enunciado resumido

Uma sequência começa vazia. Há três operações: acrescentar $x$ no fim; imprimir e remover o primeiro elemento; ordenar a sequência toda em ordem crescente. Responda às operações do tipo 2.

**Limites:** $1 \le Q \le 2 \cdot 10^5$ e $0 \le x \le 10^9$. A operação 2 nunca aparece com a sequência vazia. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quanto custa chamar `sort` em cada operação do tipo 3?

??? dica "Dica 2"

    Depois de ordenar, o que muda na sequência quando chegam números novos no fim?

??? dica "Dica 3"

    A sequência tem sempre duas partes. Que estrutura serve para cada uma?

## Solução

**Por que ordenar toda vez é lento.** Com $10^5$ elementos e quase $10^5$ operações do tipo 3, são $10^{10}$ passos ou mais.

**Duas partes.** Em qualquer momento, a sequência é formada por:

- **ordenados:** os elementos que já passaram por uma ordenação. Estão em ordem crescente e ficam na frente;
- **novos:** os que chegaram depois da última ordenação, na ordem de chegada.

<figure class="figura" markdown="span">
![A sequência em duas partes: os ordenados 2, 3, 4 na frente e o novo 0 atrás. A saída é pela esquerda e a entrada pela direita.](../../assets/figuras/editoriais/problemas/abc217-e.svg){ .diagrama }
</figure>

Cada parte pede uma estrutura. Dos ordenados, sai sempre o menor: uma `priority_queue` com o menor no topo. Dos novos, sai o mais antigo: uma `queue`.

**As operações:**

- **acrescentar:** entra nos novos;
- **remover:** sai dos ordenados. Se eles acabaram, sai dos novos;
- **ordenar:** passe todos os novos para a fila de prioridade.

**Por que é rápido.** Cada número passa dos novos para os ordenados no máximo uma vez, com custo $\log Q$. Uma ordenação sem novos não custa nada.

!!! exemplo "Exemplo: o primeiro caso oficial"

    | Operação | Ordenados | Novos | Saída |
    |---|---|---|---:|
    | acrescentar 4, 3, 2 e 1 | | 4, 3, 2, 1 | |
    | ordenar | 1, 2, 3, 4 | | |
    | remover | 2, 3, 4 | | 1 |
    | acrescentar 0 | 2, 3, 4 | 0 | |
    | remover | 3, 4 | 0 | 2 |

    O 0 é o menor de todos, mas está no fim: a sequência não foi ordenada depois que ele entrou.

<div class="complexidade" markdown>

**Tempo:** $\bigO{Q \log Q}$

**Memória:** $\bigO{Q}$

</div>

Um `multiset` no lugar da `priority_queue` também funciona, um pouco mais devagar.

## Código

```cpp title="Sorting Queries"
--8<-- "editoriais/problemas/abc217-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Declarar `priority_queue<int>`, que entrega o maior. Para o menor, é preciso o `greater<int>`.

    -   Colocar o número novo direto na fila de prioridade.

    -   Na operação 2, olhar os novos antes dos ordenados.

**No guia:** [Seção 2.4](../../02-cpp-e-stl/adaptadores.md) (pilha, fila e fila de prioridade).

**Testes:** os 2 casos oficiais, 300 sequências aleatórias contra a simulação direta e dois casos com quase $2 \cdot 10^5$ operações (0,03 s). Sem envio ao juiz.

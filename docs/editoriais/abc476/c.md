---
title: "Third Largest Number"
description: "Editorial em português de Third Largest Number, do AtCoder Beginner Contest 476."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Third Largest Number

<!-- editorial:abc476/c -->

## Enunciado resumido

É dada uma sequência $A_1, \ldots, A_N$. Para cada $k = 3, 4, \ldots, N$, coloque $A_1, \ldots, A_k$ em ordem decrescente e imprima o valor que fica na terceira posição. Valores repetidos ocupam posições separadas.

**Limites:** $3 \le N \le 5 \cdot 10^5$; $1 \le A_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    De um $k$ para o seguinte, entra um único número. O que precisa ser refeito?

??? dica "Dica 2"

    Um número que já tem três outros maiores ou iguais na frente dele pode voltar a ser a resposta?

??? dica "Dica 3"

    Guarde só três números. Qual deles é a resposta, e qual deles sai quando chega um novo?

## Solução

**Observação: só os três maiores importam.** Se um número ficou fora dos três maiores, há três números na frente dele. Os próximos elementos só podem empurrá-lo mais para trás, então ele nunca mais será a resposta e pode ser esquecido.

Guardamos os três maiores valores vistos. A resposta de cada $k$ é o menor deles. Quando chega $A_{k+1}$, ficamos com quatro candidatos e descartamos o menor.

As duas operações, “qual é o menor?” e “remova o menor”, são as de uma fila de prioridade com o *menor* no topo. A mesma ideia serve para o $K$-ésimo maior, com uma fila de tamanho $K$.

**Por que a ideia ingênua falha.** Ordenar cada prefixo de novo custa $\bigO{N^2 \log N}$. Mesmo inserir cada elemento na posição certa de um vetor ordenado pode mover todos os outros, o que dá da ordem de $N^2/2 \approx 1{,}25 \cdot 10^{11}$ movimentos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $A = (1, 2, 1, 2, 3)$:

    | $k$ | entra | candidatos | sai | resposta |
    |---|---|---|---|---|
    | 3 | 1 | $2, 1, 1$ | — | 1 |
    | 4 | 2 | $2, 2, 1, 1$ | 1 | 1 |
    | 5 | 3 | $3, 2, 2, 1$ | 1 | 2 |

    Em $k = 4$, há dois números $1$ entre os candidatos, e só um deles sai.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

A fila nunca passa de quatro elementos, então cada operação custa tempo constante. Com o $K$-ésimo maior, seriam $\bigO{N \log K}$.

## Código

```cpp title="Third Largest Number"
--8<-- "editoriais/abc476/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `set`, que elimina repetidos. Em $(2, 2, 1, 1)$, o terceiro valor é $1$, mas no conjunto $\{1, 2\}$ nem existe terceiro.

    -   Esquecer o `greater<int>`. A `priority_queue` padrão deixa o maior no topo, e sairia justamente o elemento que deve ficar.

    -   Imprimir com `endl`. São até $5 \cdot 10^5$ linhas, e esvaziar a saída a cada uma é lento.

**No guia:** [Seção 2.4](../../02-cpp-e-stl/adaptadores.md), sobre `priority_queue`, e [Seção 1.6](../../01-introducao/io-rapido.md).

**Testes:** os 3 exemplos oficiais, todas as sequências de $1$ a $4$ com $N \le 6$ e 2000 sequências aleatórias com $N \le 40$ contra a ordenação de cada prefixo, e 3 casos com $N = 5 \cdot 10^5$. Sem envio ao juiz.

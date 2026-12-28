# Pilha e fila monotônicas

<!-- animacao:monotonica antes:cod-monotonica -->

<!-- apostila:inicio -->

**Problema.** Para cada posição $i$ de um vetor, encontre a posição mais próxima à esquerda com valor menor que $a[i]$ (o **menor anterior**). Pela força bruta, cada posição percorre o vetor para trás: $\bigO{n^2}$ no pior caso.

!!! ideia "Ideia principal"

    Se $j < k$ e $a[j] \ge a[k]$, então $j$ nunca será a resposta de nenhuma posição depois de $k$: $k$ está mais perto e é menor ou igual. Basta guardar, numa pilha, os candidatos que ainda podem ser resposta; os valores na pilha ficam em ordem crescente.

Ao processar $i$, removemos do topo da pilha todos os índices com valor $\ge a[i]$ (eles não servem mais para ninguém). O que sobra no topo é o menor anterior de $i$; depois, empilhamos $i$. Cada índice entra e sai da pilha no máximo uma vez, então o total é $\bigO{n}$, apesar do `while` dentro do `for` (análise amortizada, [Seção 3.1](../03-tecnicas-fundamentais/complexidade.md)). Uma pilha assim, sempre ordenada, é chamada de **pilha monotônica**.

!!! exemplo "Exemplo: Menor anterior em $a = [3, 1, 4, 1, 5, 2]$"

    | $i$ | $a[i]$ | pilha (valores) após processar | resposta |
    |---|---|---|---|
    | 0 | 3 | $[3]$ | $-1$ |
    | 1 | 1 | $[1]$ (o 3 sai) | $-1$ |
    | 2 | 4 | $[1, 4]$ | 1 |
    | 3 | 1 | $[1]$ (saem 4 e 1) | $-1$ |
    | 4 | 5 | $[1, 5]$ | 3 |
    | 5 | 2 | $[1, 2]$ (o 5 sai) | 3 |

**Maior retângulo em histograma.** Dado um histograma com barras de largura 1 e alturas $h_i$, qual o maior retângulo contido nele? O maior retângulo tem a altura de alguma barra $i$ e se estende para os lados enquanto as barras forem pelo menos tão altas quanto $h_i$: do menor anterior até o menor seguinte (exclusive). Calculando os dois com pilhas monotônicas (o menor seguinte é o menor anterior do vetor invertido), a resposta sai em $\bigO{n}$.

**Mínimo em janela deslizante.** A mesma ideia resolve o mínimo de cada janela de tamanho $k$ ([Seção 3.5](../03-tecnicas-fundamentais/janela.md)) em $\bigO{n}$: usamos um `deque` de índices com valores crescentes. Novos elementos entram por trás, removendo os maiores ou iguais; a frente é o mínimo da janela e sai quando fica fora dela. Essa estrutura é a **fila monotônica**.

<a id="cod-monotonica" class="ancora"></a>

```cpp title="Código 5.1 · Pilha e fila monotônicas"
--8<-- "05-estruturas-de-dados/monotonica.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Variações: “maior anterior” (troque `>=` por `<=`), “menor ou igual anterior” (troque `>=` por `>`) e “menor seguinte” (percorra da direita para a esquerda). Pense sempre em quais candidatos podem ser descartados para sempre.

<!-- apostila:fim -->

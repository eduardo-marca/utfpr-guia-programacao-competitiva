---
title: "Linhas de Metrô"
description: "Editorial em português de Linhas de Metrô, da primeira fase da Maratona SBC de 2018."
problema: https://judge.beecrowd.com/pt/problems/view/2887
---

# Linhas de Metrô

<!-- editorial:problema -->

## Enunciado resumido

Um metrô tem $N$ estações ligadas por túneis, com um único caminho entre duas estações quaisquer. Uma linha vai de uma estação a outra por esse caminho. Em cada uma das $Q$ consultas são dadas duas linhas, de $A$ a $B$ e de $C$ a $D$. Diga quantas estações elas têm em comum.

**Limites:** $5 \le N \le 10^5$, $1 \le Q \le 20\,000$, e $A, B, C, D$ são diferentes. Tempo de 1 segundo e memória de 1024 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O sistema é uma árvore. Que forma pode ter a parte comum a dois caminhos de uma árvore?

??? dica "Dica 2"

    Se você soubesse calcular rápido a distância entre duas estações, conseguiria medir o trecho comum sem percorrê-lo?

??? dica "Dica 3"

    Compare a soma dos comprimentos das duas linhas com a soma que você obtém trocando os pares: $A$ com $C$ e $B$ com $D$.

## Solução

**Por que a ideia ingênua falha.** Percorrer os dois caminhos custa até $N$ por consulta. Numa árvore em forma de linha, são cerca de $20\,000 \times 10^5 = 2 \cdot 10^9$ passos.

**A parte comum é um caminho só.** Dois caminhos de uma árvore não podem se separar e se juntar de novo, pois isso formaria um ciclo. Então o trecho comum, se existe, é contínuo. Digamos que ele tem $k$ túneis, e portanto $k + 1$ estações.

**Medir só com distâncias.** Seja $\text{d}(x, y)$ o número de túneis entre $x$ e $y$. Compare três somas:

- as linhas dadas: $\text{d}(A, B) + \text{d}(C, D)$;
- as duas trocas de pares: $\text{d}(A, C) + \text{d}(B, D)$ e $\text{d}(A, D) + \text{d}(B, C)$.

As duas linhas passam pelo trecho comum, então a primeira soma conta seus $k$ túneis **duas vezes**. Ligando os terminais que estão do mesmo lado do trecho, não passamos por ele, e os outros túneis são os mesmos. Essa é a menor das trocas, e

$$
k = \frac{\text{linhas} - \text{menor troca}}{2}.
$$

**Quando não há encontro.** Se as linhas não se tocam, qualquer troca precisa atravessar o espaço entre elas, duas vezes. As trocas ficam maiores que a primeira soma, e a diferença é negativa: a resposta é $0$. Se a diferença é zero, elas se cruzam em uma única estação, e a fórmula dá $k + 1 = 1$.

**Distâncias rápidas.** Enraíze a árvore e guarde a profundidade de cada estação. O caminho entre $x$ e $y$ sobe até o menor ancestral comum (LCA) e desce, e por isso

$$
\text{d}(x, y) = \text{prof}(x) + \text{prof}(y) - 2 \cdot \text{prof}(\text{lca}(x, y)).
$$

Com *binary lifting*, cada LCA custa $\bigO{\log N}$. São seis por consulta.

!!! exemplo "Exemplo: última consulta do primeiro exemplo da prova"

    <figure class="figura" markdown="span">
    ![Árvore com 10 estações. A linha de 5 a 10, em traço cheio, passa por 4, 3, 7 e 8. A linha de 2 a 9, tracejada, passa por 3, 7 e 8. As estações 3, 7 e 8 estão em cinza.](../../assets/figuras/editoriais/problemas/beecrowd-2887.svg){ .diagrama }
    </figure>

    As linhas são $5$–$10$, em traço cheio, e $2$–$9$, tracejada.

    | Soma | Conta | Valor |
    |---|---|---|
    | linhas | $\text{d}(5, 10) + \text{d}(2, 9) = 5 + 4$ | $9$ |
    | troca 1 | $\text{d}(5, 2) + \text{d}(10, 9) = 3 + 2$ | $5$ |
    | troca 2 | $\text{d}(5, 9) + \text{d}(10, 2) = 5 + 4$ | $9$ |

    O trecho comum tem $(9 - 5)/2 = 2$ túneis e $3$ estações: $3$, $7$ e $8$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + Q) \log N}$

**Memória:** $\bigO{N \log N}$

</div>

## Código

```cpp title="Linhas de Metrô"
--8<-- "editoriais/problemas/beecrowd-2887.cpp"
```

!!! cuidado "Erros comuns"

    -   Responder o número de túneis em comum, $k$, e não o de estações, $k + 1$.

    -   Não separar os casos de diferença zero e negativa. No primeiro, há uma estação em comum. No segundo, nenhuma.

    -   Usar só uma das trocas. A ordem dos terminais na entrada não diz quais ficam do mesmo lado.

    -   Calcular profundidades com DFS recursiva. Numa árvore em linha, são $10^5$ chamadas aninhadas, que podem estourar a pilha. O código usa uma BFS.

**No guia:** [Seção 8.3](../../08-arvores/lca.md) (LCA e distâncias) e [Seção 8.1](../../08-arvores/propriedades.md) (propriedades de árvores).

**Testes:** os 2 exemplos oficiais, 9000 consultas em 300 árvores aleatórias contra a interseção direta dos caminhos e duas árvores com $N = 10^5$ e $Q = 20\,000$, uma delas em linha. Sem envio ao juiz.

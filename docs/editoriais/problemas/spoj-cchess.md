---
title: "CCHESS - COSTLY CHESS"
description: "Editorial em português de CCHESS - COSTLY CHESS, do SPOJ."
problema: https://www.spoj.com/problems/CCHESS
---

# CCHESS - COSTLY CHESS

<!-- editorial:problema -->

## Enunciado resumido

Um cavalo está em um tabuleiro $8 \times 8$, com coordenadas de $0$ a $7$. Ir da casa $(a, b)$ para a casa $(c, d)$ em um movimento custa $a \cdot c + b \cdot d$. Dadas a casa inicial e a final, encontre o menor custo total, com quantos movimentos quiser, ou $-1$ se for impossível. A entrada tem vários casos, até o fim do arquivo.

**Limites:** entre $100$ e $150$ casos de teste. Tempo de 1 segundo e memória de 1536 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada casa pode ser um vértice. Quais são as arestas, e quanto custam?

??? dica "Dica 2"

    O caminho com menos movimentos é sempre o mais barato? Tente achar um contraexemplo perto do canto $(0, 0)$.

??? dica "Dica 3"

    Os custos são diferentes, mas nunca negativos. Que algoritmo de caminho mínimo serve?

## Solução

**Por que uma BFS falha.** Ela encontra o caminho com menos movimentos, mas o custo depende das casas. Perto do canto $(0, 0)$, há movimentos de graça, e uma volta por ali pode valer a pena.

!!! exemplo "Exemplo: de $A = (0, 1)$ para $B = (2, 1)$"

    <figure class="figura" markdown="span">
    ![Dois caminhos do cavalo de A até B. O tracejado passa por (1, 3) e tem 2 movimentos. O contínuo passa por (2, 0), (1, 2) e (0, 0) e tem 4 movimentos.](../../assets/figuras/editoriais/problemas/spoj-cchess.svg){ .diagrama }
    </figure>

    | Caminho | Custos | Total |
    |---|---|---|
    | tracejado: $(0,1), (1,3), (2,1)$ | $3 + 5$ | $8$ |
    | contínuo: $(0,1), (2,0), (1,2), (0,0), (2,1)$ | $0 + 2 + 0 + 0$ | $2$ |

    O caminho com o dobro de movimentos custa quatro vezes menos.

**O grafo.** Cada uma das $64$ casas é um vértice, com até $8$ arestas, uma por movimento do cavalo. A aresta de $(a, b)$ para $(c, d)$ custa $ac + bd$, que nunca é negativo. O algoritmo de Dijkstra resolve.

**Como o Dijkstra trabalha.** Ele fecha as casas em ordem crescente de custo. Quando a casa de menor custo sai da fila, nenhum outro caminho pode melhorá-la, porque qualquer desvio passaria por uma casa de custo maior ou igual e só somaria valores.

**Vários casos.** O grafo é tão pequeno que podemos rodar o Dijkstra de novo em cada caso. São no máximo $150$ execuções com $64$ vértices.

O cavalo consegue ir de qualquer casa a qualquer outra em um tabuleiro $8 \times 8$, então o $-1$ nunca aparece. O código trata o caso mesmo assim.

<div class="complexidade" markdown>

**Tempo:** $\bigO{T \cdot E \log V}$

**Memória:** $\bigO{V}$

</div>

Aqui, $T$ é o número de casos, $V = 64$ e $E \le 512$.

## Código

```cpp title="CCHESS - COSTLY CHESS"
--8<-- "editoriais/problemas/spoj-cchess.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar BFS ou contar movimentos.

    -   Ler um número fixo de casos. A entrada vai até o fim do arquivo.

    -   Achar que a resposta do terceiro caso oficial está errada. O valor $18$ está certo: $(1,2), (2,0), (0,1), (2,2), (3,4)$ custa $2 + 0 + 2 + 14$.

    -   Permitir casas fora do tabuleiro.

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md#dijkstra) (Dijkstra).

**Testes:** os 3 casos oficiais e os 4096 pares de casas contra um Bellman-Ford. O caso máximo rodou em menos de 0,1 s. Sem envio ao juiz.

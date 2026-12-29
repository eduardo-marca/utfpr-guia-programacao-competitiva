---
title: "ADATRIP - Ada and Trip"
description: "Editorial em português de ADATRIP - Ada and Trip, do SPOJ."
problema: https://www.spoj.com/problems/ADATRIP
---

# ADATRIP - Ada and Trip

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ cidades e $M$ estradas de mão dupla, com comprimentos entre $0$ e $10$. Em cada uma das $Q$ perguntas é dada uma cidade de chegada. Entre as cidades que podem ser alcançadas a partir dela, encontre a maior distância de caminho mínimo e **quantas** cidades estão a essa distância. Pode haver estradas repetidas e estradas de uma cidade para ela mesma.

**Limites:** $1 \le N \le 5 \cdot 10^5$, $0 \le M \le 10^6$ e $\max(N, M) \cdot Q \le 10^7$. Tempo de 5,5 segundos e memória de 1536 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que o limite de $\max(N, M) \cdot Q$ diz sobre fazer um caminho mínimo por pergunta?

??? dica "Dica 2"

    Os comprimentos são muito pequenos. A fila de prioridade do Dijkstra precisa mesmo de um *heap*?

??? dica "Dica 3"

    Quando o Dijkstra está na distância $d$, as distâncias na fila vão de $d$ a $d + 10$. Bastam 11 listas.

## Solução

**Uma busca por pergunta.** O produto $\max(N, M) \cdot Q$ é no máximo $10^7$. Isso permite percorrer o grafo inteiro em cada pergunta, desde que o custo por estrada seja pequeno. Uma BFS comum não serve, porque os comprimentos são diferentes.

**Trocar o *heap* por baldes.** O Dijkstra com *heap* funciona, mas paga um fator $\log N$. Aqui dá para evitar isso. Guardamos as cidades em baldes: o balde $d$ tem as cidades com distância $d$. Percorremos os baldes em ordem, e a primeira vez que uma cidade aparece com a distância atual dela é definitiva, como no Dijkstra.

**Por que bastam 11 baldes.** Ao tratar a distância $d$, só criamos distâncias entre $d$ e $d + 10$. Nenhuma outra está na fila ao mesmo tempo. Então o balde de $d$ pode ser reaproveitado para $d + 11$, e usamos o índice $d \bmod 11$. Paramos quando não há mais nada na fila.

**Entradas antigas.** Uma cidade pode entrar em um balde e depois receber uma distância menor. A entrada velha fica lá. Quando ela aparece, `dist[u] != d`, e a ignoramos.

**Contar as mais distantes.** As cidades são fechadas em ordem crescente de distância. Se a distância aumentou, a contagem recomeça do zero. No fim, sobram a maior distância e a quantidade de cidades nela. Quem não é alcançado nunca entra na conta.

!!! exemplo "Exemplo: a pergunta 5 do caso oficial"

    <figure class="figura" markdown="span">
    ![Grafo com as cidades 4 a 9. A partir da cidade 5, as distâncias são 10 para 4 e 8, 5 para 6, e 8 para 7 e 9.](../../assets/figuras/editoriais/problemas/spoj-adatrip.svg){ .diagrama }
    </figure>

    | Distância | Cidades fechadas | Maior | Quantas |
    |---|---|---|---|
    | 0 | 5 | 0 | 1 |
    | 5 | 6 | 5 | 1 |
    | 8 | 7 e 9 | 8 | 2 |
    | 10 | 4 e 8 | 10 | 2 |

    A resposta é `10 2`. As cidades $0$ a $3$ não são alcançadas a partir da $5$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{Q \cdot (N + M)}$

**Memória:** $\bigO{N + M}$

</div>

A distância máxima é menor que $10N$, e percorrer baldes vazios custa no máximo $10$ passos por cidade alcançada.

## Código

```cpp title="ADATRIP - Ada and Trip"
--8<-- "editoriais/problemas/spoj-adatrip.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar as cidades que não podem ser alcançadas.

    -   Esquecer as estradas de comprimento $0$. Elas colocam cidades no **mesmo** balde que está sendo percorrido.

    -   Guardar uma referência para o balde e percorrê-lo com um laço que não aceita crescimento, como o `for (int u : balde)`.

    -   Contar a mesma cidade duas vezes por causa de entradas repetidas.

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md#dijkstra) (Dijkstra) e [Seção 7.2](../../07-grafos/bfs.md#bfs-0-1) (BFS 0-1, a mesma ideia com 2 distâncias).

**Testes:** o caso oficial, 400 grafos aleatórios com até 8 cidades, laços e estradas repetidas contra um Floyd-Warshall, um caso com $N = 5 \cdot 10^5$, $M = 10^6$ e $Q = 10$ (1,5 s) e um caso com $Q = 1000$ (0,1 s). Sem envio ao juiz.

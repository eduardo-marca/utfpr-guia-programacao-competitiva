---
title: "Evil Shortest Path"
description: "Editorial em português de Evil Shortest Path, do AtCoder Beginner Contest 481."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Evil Shortest Path

<!-- editorial:abc481/f -->

## Enunciado resumido

É dado um grafo dirigido com $N$ vértices e $M$ arestas. A aresta $i$ vai de $A_i$ a $B_i$ e tem um dígito $C_i$, de $1$ a $9$. A pontuação de um passeio é o número formado pelos dígitos das arestas, na ordem em que são percorridas: os dígitos $3, 1, 4$ dão $314$. Para cada vértice $v = 2, \ldots, N$, calcule a menor pontuação de um passeio de $1$ a $v$ e imprima o resto dela na divisão por $998244353$.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $N - 1 \le M \le 2 \cdot 10^5$. Todos os vértices são alcançáveis a partir do $1$. Pode haver laços e arestas repetidas.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Não há dígito zero. O que decide primeiro qual de dois números é menor? O que isso diz sobre o número de arestas do melhor passeio?

??? dica "Dica 2"

    Entre números do mesmo tamanho, compara-se dígito a dígito. Se os vértices de uma camada da BFS já estão em ordem de pontuação, como ordenar os da próxima?

??? dica "Dica 3"

    Cuidado com os empates: dois vértices podem ter a mesma pontuação. Trate todos os empatados juntos.

## Solução

**Comparar pontuações.** Como não há zeros, um número com menos dígitos é sempre menor. Logo, o melhor passeio até $v$ usa o mínimo de arestas, que é a distância da BFS. Entre passeios desse tamanho, vence o de dígitos lexicograficamente menores.

**Os prefixos também são ótimos.** Se o melhor passeio até $v$ termina com a aresta $u \to v$ de dígito $c$, a pontuação dele é $10 \cdot P + c$, em que $P$ é a pontuação até $u$. Trocar $P$ por um valor menor diminuiria o total, então $P$ é a menor pontuação de $u$. Portanto, a pontuação de $v$ é o menor valor de $10 \cdot P_u + c$ entre as arestas que chegam a ele.

**Só a ordem importa.** Para comparar $10 \cdot P_u + c$ com $10 \cdot P_w + c'$, basta saber qual é menor entre $P_u$ e $P_w$ e, só se forem iguais, comparar $c$ com $c'$. Os números em si não são necessários.

**BFS por grupos.** Chamamos de grupo o conjunto dos vértices com a mesma menor pontuação. A fila da BFS guarda grupos, e não vértices, em ordem crescente de pontuação. Ao tirar um grupo de pontuação $P$:

1.  juntamos as arestas que saem de *todos* os vértices do grupo e as separamos pelo dígito;

2.  para cada $c$ de $1$ a $9$, os vértices ainda não visitados que são alcançados com o dígito $c$ formam um grupo novo, de pontuação $10 \cdot P + c$, que vai para o fim da fila.

**Por que está certo.** Os grupos entram na fila em ordem crescente. Dentro de um mesmo grupo, isso vale porque os dígitos são percorridos do menor para o maior. Entre dois grupos com $P < P'$, temos $P + 1 \le P'$, e então $10P + 9 < 10P' + 1$: tudo o que sai do primeiro é menor do que tudo o que sai do segundo. Assim, a primeira vez que um vértice é alcançado é com a menor pontuação dele. E dois vértices com a mesma pontuação sempre caem no mesmo grupo, porque nasceram de grupos de mesma pontuação $P$, isto é, do mesmo grupo, e com o mesmo dígito.

O resto da divisão é só um valor que acompanha o grupo. Ele nunca é usado em comparações.

**Por que as ideias ingênuas falham.**

-   Dijkstra com os restos compara valores que já deram a volta no módulo: no terceiro exemplo, os vértices $10$ e $11$ têm o mesmo resto, mas pontuações de $9$ e $10$ dígitos.

-   Dijkstra com os números completos precisa de números de até $2 \cdot 10^5$ dígitos.

-   A BFS comum, mesmo com as arestas de cada vértice ordenadas pelo dígito, erra nos empates, como mostra o exemplo a seguir.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc481/f-1.svg){ .diagrama }
    </figure>

    -   *Grupo $\{1\}$*, pontuação vazia: com o dígito $1$, alcança $2$ e $3$. Forma-se o grupo $\{2, 3\}$, de pontuação $1$.

    -   *Grupo $\{2, 3\}$*: as arestas têm dígitos $9$ e $2$, e o dígito $2$ vem primeiro. Ele alcança o vértice $4$, com pontuação $10 \cdot 1 + 2 = 12$. A aresta de dígito $9$ chega tarde.

    Uma BFS vértice a vértice trataria o $2$ antes do $3$ e daria $19$ ao vértice $4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Evil Shortest Path"
--8<-- "editoriais/abc481/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Separar em grupos diferentes vértices com a mesma pontuação. Todos os destinos de um mesmo dígito vão para um grupo só, mesmo que venham de vértices diferentes.

    -   Marcar o vértice como visitado ao separar as arestas por dígito. A marca só pode vir na segunda passada, em ordem de dígito.

    -   Esquecer que o mesmo destino pode aparecer várias vezes na lista de um dígito. O código testa `visto` de novo antes de incluir.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md). A ideia de ordenar pelo par (posição do prefixo, próximo símbolo) também aparece na construção do suffix array ([Seção 14.7](../../14-strings/suffix-array.md)).

**Testes:** os 3 exemplos oficiais, 4000 grafos aleatórios com $N \le 31$ contra o relaxamento repetido das arestas com as pontuações guardadas como texto, um caminho com $N = 2 \cdot 10^5$ e um caso com $99999$ vértices empatados. Sem envio ao juiz.

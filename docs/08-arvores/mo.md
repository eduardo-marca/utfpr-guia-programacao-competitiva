# Mo em árvores

<!-- apostila:inicio -->

**Problema.** Cada vértice tem uma cor. Muitas consultas perguntam quantas cores distintas há no caminho de $u$ até $v$ (SPOJ *COT2*). Em vetores, o algoritmo de Mo ([Seção 5.9](../05-estruturas-de-dados/sqrt.md), [Código 5.27](../05-estruturas-de-dados/sqrt.md#cod-mo)) responde isso offline; queremos transformar caminhos em intervalos.

Para *subárvores* não há nada novo: a subárvore de $v$ é o intervalo $[tin[v], tout[v])$ do Euler tour, e basta rodar o Mo comum sobre o vetor linearizado. Caminhos exigem um tour diferente.

!!! ideia "Ideia principal"

    Faça uma DFS anotando cada vértice duas vezes, ao entrar ($st[v]$) e ao sair ($en[v]$): uma sequência de $2n$ posições. Num trecho da sequência entre dois vértices, quem está fora do caminho aparece duas vezes (entrou e saiu) ou nenhuma, e quem está no caminho aparece uma vez. O Mo mantém o conjunto dos vértices que aparecem um número *ímpar* de vezes na janela: cada passo de ponteiro inverte a presença de um vértice.

Com $st[u] \le st[v]$ e $w = \text{lca}(u, v)$:

-   se $w = u$, os vértices que aparecem uma vez em $[st[u], st[v]]$ são exatamente os do caminho;

-   senão, os que aparecem uma vez em $[en[u], st[v]]$ são os do caminho menos $w$, que é incluído à parte antes da resposta e retirado depois.

!!! exemplo "Exemplo: A sequência de entradas e saídas"

    Na árvore com raiz 0, filhos 1 e 2, e com 3 e 4 filhos de 1, a DFS produz a sequência abaixo ($st = 0, 1, 7, 2, 4$ e $en = 9, 6, 8, 3, 5$ para os vértices $0, \ldots, 4$).

    <figure class="figura" markdown="span">
    ![](../assets/figuras/08-arvores/mo-1.svg){ .diagrama }
    </figure>

    Para $u = 3$ e $v = 2$, o LCA é 0 e o trecho é $[en[3], st[2]] = [3, 7]$, com $3, 4, 4, 1, 2$: o 4 aparece duas vezes e sai, sobram 3, 1 e 2, e com o LCA 0 temos o caminho $3, 1, 0, 2$. Para $u = 1$ e $v = 4$, o 1 é o LCA e o trecho $[1, 4]$ tem $1, 3, 3, 4$: sobram 1 e 4.

<a id="cod-mo-arvore" class="ancora"></a>

```cpp title="Código 8.10 · Mo em árvores (valores distintos em caminhos)"
--8<-- "08-arvores/mo-arvore.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{(n + q)\sqrt n + q \log n}$

**Memória:** $\bigO{n + q}$

</div>

!!! nota "Observação"

    Como cada passo apenas *inverte* a presença de um vértice, a ordem em que os ponteiros andam não importa aqui (ao contrário do Mo comum): a presença de $x$ é sempre a paridade das suas ocorrências na janela. Use blocos de tamanho $2n / \sqrt q$, pois a sequência tem $2n$ posições.

<!-- apostila:fim -->

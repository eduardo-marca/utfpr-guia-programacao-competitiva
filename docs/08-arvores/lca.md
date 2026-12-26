# Menor ancestral comum (LCA)

<!-- apostila:inicio -->

**Problema.** Dados $u$ e $v$ numa árvore enraizada, qual o **menor ancestral comum** (*Lowest Common Ancestor*): o ancestral comum de maior profundidade? Com ele, a distância entre $u$ e $v$ é

$$
d(u, v) = prof(u) + prof(v) - 2\,prof(\text{lca}(u, v)),
$$

e o caminho $u$–$v$ se divide em dois caminhos “verticais”: de $u$ subindo até o LCA e de lá descendo até $v$ (CSES *Distance Queries*).

## Binary lifting

Como nos grafos funcionais ([Seção 7.11](../07-grafos/funcionais.md)), guarde $up[j][v]$, o ancestral $2^j$ de $v$ (a raiz é seu próprio pai). Para o LCA de $u$ e $v$:

1.  suba o mais profundo até a profundidade do outro (o “$k$-ésimo ancestral”, pelos bits da diferença);

2.  se ficaram iguais, esse é o LCA;

3.  senão, para $j$ do maior para o menor, se $up[j][u] \ne up[j][v]$, suba os dois $2^j$. No fim, $u$ e $v$ são filhos distintos do LCA, que é $up[0][u]$.

O passo 3 é uma busca binária: os ancestrais comuns formam um “prefixo” do caminho até a raiz, e subimos o máximo possível sem entrar nele.

<figure class="figura" markdown="span" id="fig-lca">
![LCA de u = 7 e v = 8. O passo 1 iguala as profundidades (7 sobe para 5). No passo 3, o salto de 2 levaria os dois ao mesmo vértice e é recusado; o de 1 leva a 3 e 4, que são diferentes. O LCA é o pai deles, 2.](../assets/figuras/08-arvores/lca.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 8.1.</strong> LCA de $u = 7$ e $v = 8$. O passo 1 iguala as profundidades (7 sobe para 5). No passo 3, o salto de 2 levaria os dois ao mesmo vértice e é recusado; o de 1 leva a 3 e 4, que são diferentes. O LCA é o pai deles, 2.</figcaption>
</figure>

<a id="cod-lca" class="ancora"></a>

```cpp title="Código 8.3 · LCA com binary lifting"
--8<-- "08-arvores/lca.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n} \text{ de pré-processamento}, \bigO{\log n} \text{ por consulta}$

**Memória:** $\bigO{n \log n}$

</div>

## Euler tour + RMQ

Faça uma DFS anotando o vértice atual ao entrar e *após voltar de cada filho*: o tour tem $2n - 1$ posições. Entre a primeira ocorrência de $u$ e a primeira de $v$, o tour passa pelo LCA e por nenhum vértice mais raso que ele. Logo o LCA é o vértice de menor profundidade nesse trecho: uma consulta de mínimo em intervalo, em $\bigO{1}$ com sparse table ([Seção 5.3](../05-estruturas-de-dados/sparse-table.md)).

<a id="cod-lca-rmq" class="ancora"></a>

```cpp title="Código 8.4 · LCA com Euler tour e sparse table"
--8<-- "08-arvores/lca-rmq.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n} \text{ de pré-processamento}, \bigO{1} \text{ por consulta}$

**Memória:** $\bigO{n \log n}$

</div>

!!! dica "Dica"

    Na prova, o binary lifting é a escolha padrão: é curto, dá o $k$-ésimo ancestral de brinde e se estende a agregações no caminho. Use a versão com RMQ quando houver muitas consultas (da ordem de $10^6$ ou mais) e o $\log$ pesar.

## Consultas em caminhos

Junto com $up[j][v]$, o binary lifting pode guardar um agregado dos $2^j$ passos acima de $v$: o maior peso de aresta, a soma, o mínimo. Ao subir, combinamos os agregados dos saltos. Isso responde “qual a maior aresta no caminho $u$–$v$?” em $\bigO{\log n}$, desde que a árvore não mude. Com atualizações, use a decomposição heavy-light ([Seção 8.8](hld.md)).

<a id="cod-lca-peso" class="ancora"></a>

```cpp title="Código 8.5 · Binary lifting com maior aresta no caminho"
--8<-- "08-arvores/lca-peso.cpp"
```

!!! exemplo "Exemplo: Segunda melhor AGM"

    Qual a árvore geradora de menor custo *diferente* da AGM $T$ encontrada por Kruskal ([Código 7.10](../07-grafos/agm.md#cod-kruskal))? Pode-se mostrar que existe uma segunda melhor que difere de $T$ em uma única troca: adicionar uma aresta $(u, v, w)$ fora de $T$ forma um ciclo com o caminho $u$–$v$ de $T$, e retiramos a maior aresta desse caminho. O custo é $\text{custo}(T) + w - \text{maior}(u, v)$, e basta minimizar sobre as arestas fora de $T$.

<a id="cod-segunda-agm" class="ancora"></a>

```cpp title="Código 8.6 · Segunda melhor árvore geradora mínima"
--8<-- "08-arvores/segunda-agm.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{m \log n}$

**Memória:** $\bigO{n \log n + m}$

</div>

!!! exemplo "Exemplo: Counting Paths, CSES"

    São dados $m$ caminhos $u_i$–$v_i$, e queremos saber, para cada vértice, quantos caminhos passam por ele. Para cada caminho, some 1 em $u_i$ e em $v_i$, subtraia 1 no LCA e no pai do LCA. A resposta de um vértice é a soma desses valores na sua subárvore (calculada com a ordem BFS de trás para frente): cada caminho conta exatamente nos vértices entre suas pontas e o LCA.

<!-- apostila:fim -->

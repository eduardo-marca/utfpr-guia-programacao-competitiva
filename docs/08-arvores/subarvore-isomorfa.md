# Uma árvore dentro de outra

<!-- apostila:inicio -->

**Problema.** Dadas uma árvore grande $G$ e uma árvore pequena $P$, existe um pedaço conexo de $G$ com exatamente a forma de $P$? (É o F da Final Brasileira de 2022.) Em grafos gerais, essa pergunta é NP-completa; em árvores, uma DP com emparelhamentos responde em tempo polinomial.

!!! ideia "Ideia principal"

    Enraíze $P$ e tente encaixar a raiz em cada vértice de $G$. Encaixar $v$ em $u$ é dar a *cada filho* de $v$ um vizinho *diferente* de $u$ em que ele também caiba: um emparelhamento bipartido.

**Estados.** Seja $\mathit{cabe}(u, p, v)$ verdadeiro se a subárvore de $v$ em $P$ cabe em $G$ com $v$ em $u$, sem usar o vizinho $p$ de $u$, de onde viemos. Monte um grafo bipartido com os filhos $c$ de $v$ à esquerda e os vizinhos $w \ne p$ de $u$ à direita, com aresta quando $\mathit{cabe}(w, u, c)$. A resposta é verdadeira se o emparelhamento máximo ([Seção 9.5](../09-fluxo-e-emparelhamento/emparelhamento.md)) cobre todos os filhos. Vizinhos de $u$ podem sobrar, porque $G$ pode ter mais vértices. A resposta final é o “ou” de $\mathit{cabe}(u, \text{nenhum}, \text{raiz})$ sobre todo $u$.

**Basta uma raiz para $P$.** Se há uma cópia de $P$ em $G$, a raiz escolhida está em *algum* vértice $u$ dessa cópia, e testamos todos os $u$. Já o “de onde viemos” é necessário em $G$, porque o pedaço pode crescer em qualquer direção.

**Complexidade.** Os pares ($u$, $p$) são $n + 2(n - 1)$, o que dá $\bigO{n m}$ estados. Um estado com $d_v$ filhos e $d_u$ vizinhos custa até $\bigO{d_v \cdot d_v d_u}$ com Kuhn. Somando sobre todos, $\sum_u d_u^2 \cdot \sum_v d_v^2 \le \bigO{n^2 m^2}$, um limite que só seria atingido com duas estrelas, e nem nelas: o emparelhamento sai de primeira.

<a id="cod-subarvore-isomorfa" class="ancora"></a>

```cpp title="Código 8.17 · Subárvore isomorfa com DP e emparelhamento"
--8<-- "08-arvores/subarvore-isomorfa.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2 m^2} \text{ no pior caso}$

**Memória:** $\bigO{n m}$

</div>

!!! cuidado "Cuidado"

    -   Um guloso que dá a cada filho o primeiro vizinho em que ele cabe falha: um filho “fácil” pode ocupar o único lugar de um filho “difícil”. É para isso que serve o emparelhamento.

    -   Aqui, “subárvore” é qualquer pedaço conexo. Se o enunciado fala de um vértice com *todos* os descendentes, o problema é outro: o isomorfismo exato, sem sobras ([Seção 8.11](isomorfismo.md)).

<!-- apostila:fim -->

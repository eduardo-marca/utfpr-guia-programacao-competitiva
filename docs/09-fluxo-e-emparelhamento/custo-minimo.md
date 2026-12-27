# Fluxo de custo mínimo

<!-- apostila:inicio -->

**Problema.** Cada aresta tem, além da capacidade, um *custo por unidade* de fluxo. Queremos enviar $F$ unidades de $s$ a $t$ (ou o máximo possível) com o menor custo total. Exemplo: Distinct Routes II (CSES) pede $k$ caminhos disjuntos em arestas com o menor número total de arestas: capacidade 1 e custo 1 em cada aresta, e $F = k$.

!!! ideia "Ideia principal"

    Repita o algoritmo de Ford-Fulkerson, mas aumente sempre pelo caminho de *menor custo* no grafo residual. A aresta reversa de uma aresta de custo $c$ tem custo $-c$: desfazer fluxo devolve o que foi pago.

!!! teorema "Teorema 9.9"

    Se cada aumento usa um caminho de custo mínimo no residual, então, depois de enviar $f$ unidades, o fluxo tem o menor custo entre todos os fluxos de valor $f$.

??? prova "Ideia da prova"

    Um fluxo de valor $f$ tem custo mínimo se e somente se o seu grafo residual não tem ciclo de custo negativo (um ciclo assim poderia ser “girado” sem mudar o valor, baixando o custo). Por indução: se não havia ciclo negativo e aumentamos por um caminho mínimo, um ciclo negativo novo teria de usar arestas reversas do caminho, e combiná-lo com o caminho daria um caminho de $s$ a $t$ mais barato que o escolhido, contradição.

Por causa das arestas reversas, o residual tem custos negativos, e o caminho mínimo precisaria de Bellman-Ford ([Código 7.11](../07-grafos/menor-caminho.md#cod-bellman-ford)), em $\bigO{VE}$ por aumento. Os **potenciais de Johnson** evitam isso: com $\pi(v)$ igual à distância de $s$ a $v$ na rodada anterior, o *custo reduzido* $c(u, v) + \pi(u) - \pi(v)$ de toda aresta do residual é $\ge 0$ (desigualdade triangular), e Dijkstra ([Código 7.8](../07-grafos/menor-caminho.md#cod-dijkstra)) volta a funcionar. Os custos reduzidos mudam o custo de todo caminho de $s$ a $t$ pela mesma constante $\pi(s) - \pi(t)$, então o caminho mínimo é o mesmo. Um Bellman-Ford inicial calcula os primeiros potenciais quando há custos negativos.

<a id="cod-mcmf" class="ancora"></a>

```cpp title="Código 9.8 · Fluxo de custo mínimo (Dijkstra com potenciais)"
--8<-- "09-fluxo-e-emparelhamento/mcmf.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{VE + F \cdot E \log V}$

**Memória:** $\bigO{V + E}$

</div>

O limite $F$ vem do número de aumentos, que é no máximo o valor do fluxo (cada aumento envia pelo menos uma unidade). Em problemas de maratona, $F$ costuma ser pequeno (número de pessoas, de caminhos) e o algoritmo é rápido na prática.

!!! dica "Dica"

    -   **Fluxo de valor exato $k$:** `fluxo(s, t, k)` e confira se o fluxo devolvido é $k$.

    -   **Custo mínimo, com qualquer valor de fluxo:** pare assim que o caminho mais barato tiver custo $\ge 0$ (isto é, $\pi(t) - \pi(s) \ge 0$ depois de atualizar os potenciais). Os custos dos caminhos sucessivos nunca diminuem.

    -   **Lucro máximo:** use custos negativos (*custo* $= -$*lucro*).

!!! cuidado "Cuidado"

    O algoritmo supõe que a rede inicial não tem ciclos de custo negativo. Se tiver (ciclos com lucro), é preciso saturá-los antes (cancelamento de ciclos), o que raramente aparece em maratonas.

<!-- apostila:fim -->

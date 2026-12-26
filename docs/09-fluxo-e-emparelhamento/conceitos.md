# Conceitos de fluxo

<!-- apostila:inicio -->

!!! definicao "Definição 9.1"

    Uma **rede** é um grafo dirigido com uma **fonte** $s$, um **sorvedouro** $t$ e uma capacidade $c(u, v) \ge 0$ em cada aresta. Um **fluxo** atribui $f(u, v)$ a cada aresta com

    -   $0 \le f(u, v) \le c(u, v)$ (capacidade);

    -   em todo vértice $v \ne s, t$, o que entra é igual ao que sai (conservação).

    O *valor* do fluxo é o total que sai de $s$ (igual ao que chega em $t$). O problema do **fluxo máximo** pede o maior valor possível.

**Grafo residual.** Aumentar o fluxo “gulosamente” por caminhos com folga pode travar numa solução ruim. A correção é permitir *desfazer* fluxo: para cada aresta $(u, v)$ com fluxo $f$, o **grafo residual** tem

-   a aresta $(u, v)$ com capacidade residual $c(u, v) - f(u, v)$ (o que ainda cabe);

-   a aresta reversa $(v, u)$ com capacidade residual $f(u, v)$ (o que pode ser devolvido).

Um **caminho aumentante** é um caminho de $s$ a $t$ no residual usando só arestas com capacidade residual positiva. Enviar $\delta$ (o menor residual do caminho, o *gargalo*) por ele aumenta o valor do fluxo em $\delta$.

Na implementação, cada aresta é guardada junto com a reversa, em posições $i$ e $i \oplus 1$ de um vetor; enviar $\delta$ por $i$ diminui `cap[i]` e aumenta `cap[i ^ 1]`.

**Cortes.** Um **corte** $(S, T)$ separa os vértices em dois lados, com $s \in S$ e $t \in T$. Sua capacidade é a soma das capacidades das arestas que vão de $S$ para $T$. Todo fluxo precisa atravessar o corte, então o valor de qualquer fluxo é no máximo a capacidade de qualquer corte.

!!! teorema "Teorema 9.2 (Fluxo máximo e corte mínimo)"

    Para um fluxo $f$, são equivalentes:

    1.  $f$ é máximo;

    2.  não há caminho aumentante no residual;

    3.  existe um corte com capacidade igual ao valor de $f$.

    Em particular, o fluxo máximo é igual à capacidade do corte mínimo.

??? prova "Demonstração"

    (1 $\Rightarrow$ 2) Um caminho aumentante aumentaria $f$. (2 $\Rightarrow$ 3) Seja $S$ o conjunto dos vértices alcançáveis de $s$ no residual; $t \notin S$. Toda aresta de $S$ para $T$ está saturada (senão seu destino estaria em $S$) e toda aresta de $T$ para $S$ tem fluxo zero (senão a reversa a colocaria em $S$). Então o fluxo que atravessa o corte é exatamente a sua capacidade. (3 $\Rightarrow$ 1) Nenhum fluxo passa da capacidade desse corte.

A prova também diz como *encontrar* o corte mínimo: depois do fluxo máximo, $S$ é o conjunto alcançável de $s$ no residual.

A [Figura 9.1](#fig-corte) mostra um fluxo máximo, o residual e o corte que ele revela.

<figure class="figura" markdown="span" id="fig-corte">
![À esquerda, um fluxo máximo de valor 5. À direita, o residual (tracejadas: arestas reversas). De s só se alcança a, então S = s, a (destacados), e o corte mínimo são as três arestas grossas: 2 + 1 + 2 = 5.](../assets/figuras/09-fluxo-e-emparelhamento/corte.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 9.1.</strong> À esquerda, um fluxo máximo de valor 5. À direita, o residual (tracejadas: arestas reversas). De $s$ só se alcança $a$, então $S = \{s, a\}$ (destacados), e o corte mínimo são as três arestas grossas: $2 + 1 + 2 = 5$.</figcaption>
</figure>

!!! dica "Dica"

    **Integralidade:** se todas as capacidades são inteiras, os algoritmos de caminhos aumentantes encontram um fluxo máximo *inteiro*. É isso que permite modelar escolhas (“usa ou não usa”) com capacidades 1.

<!-- apostila:fim -->

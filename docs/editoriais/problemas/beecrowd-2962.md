---
title: "Arte Valiosa"
description: "Editorial em português de Arte Valiosa, da primeira fase da Maratona SBC de 2019."
problema: https://judge.beecrowd.com/pt/problems/view/2962
---

# Arte Valiosa

<!-- editorial:problema -->

## Enunciado resumido

Um ladrão entra em uma sala de $M \times N$ metros pelo canto $(0, 0)$ e quer chegar ao quadro, no canto oposto, $(M, N)$. Há $K$ sensores. O sensor $i$ fica em $(X_i, Y_i)$ e dispara com qualquer movimento a até $S_i$ metros dele. Diga se há um caminho sem disparar nenhum alarme: `S` ou `N`.

**Limites:** $10 \le M, N \le 10^4$, $1 \le K \le 1000$, $0 < X_i < M$, $0 < Y_i < N$ e $0 < S_i \le 10^4$, tudo inteiro. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O caminho pode ter qualquer forma, e há infinitos deles. Pense ao contrário: o que precisa existir para que **nenhum** passe?

??? dica "Dica 2"

    Dois sensores cujos círculos se tocam não deixam passagem entre eles. Um círculo que toca uma parede também não deixa passagem ali.

??? dica "Dica 3"

    Uma barreira separa a entrada do quadro. De que parede a que parede ela pode ir?

## Solução

**Por que procurar o caminho é difícil.** O ladrão pode andar em qualquer direção, e a sala não é uma grade. Dividi-la em quadradinhos pode esconder uma passagem estreita.

**Procurar a barreira.** O ladrão só é impedido se círculos encadeados formam uma parede contínua que separa a entrada do quadro.

- **Entre dois sensores** não há passagem quando os círculos se tocam: distância entre os centros menor ou igual a $S_i + S_j$.
- **Entre um sensor e uma parede** não há passagem quando o círculo a toca, por exemplo $X_i - S_i \le 0$ para a parede esquerda.

**Quais paredes.** A entrada e o quadro dividem a borda da sala em dois lados:

- o lado $A$, com a parede **esquerda e a de cima**, em traço cheio na figura;
- o lado $B$, com a **de baixo e a direita**, em tracejado.

Uma barreira que liga $A$ a $B$ separa os dois cantos. Uma que liga $A$ a $A$, como da esquerda à de cima, só isola um pedaço que não importa.

<figure class="figura" markdown="span">
![Duas salas. Na primeira, dois círculos que se tocam ligam a parede esquerda à de baixo, e a entrada fica isolada. Na segunda, dois círculos pequenos não tocam nada, e há passagem.](../../assets/figuras/editoriais/problemas/beecrowd-2962.svg){ .diagrama }
</figure>

**Um grafo de barreiras.** Cada sensor é um nó, e os lados $A$ e $B$ são dois nós extras. Una os que se tocam com uma estrutura de conjuntos disjuntos (DSU). O ladrão é barrado exatamente quando $A$ e $B$ ficam no mesmo conjunto.

**Sem raiz quadrada.** Compare os quadrados: $dx^2 + dy^2 \le (S_i + S_j)^2$. Com inteiros, o caso em que os círculos só encostam é decidido sem erro.

!!! exemplo "Exemplo: segundo exemplo da prova"

    A sala tem $10 \times 10$, com sensores $(3, 7)$ e $(5, 4)$, os dois de alcance $4$. É a primeira da figura.

    - O primeiro toca a esquerda, porque $3 - 4 \le 0$, e fica no conjunto de $A$.
    - O segundo toca embaixo, porque $4 - 4 \le 0$, e fica no de $B$.
    - A distância entre eles ao quadrado é $4 + 9 = 13 \le 8^2$. Os conjuntos se unem.

    $A$ e $B$ estão ligados: a resposta é `N`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{K^2 \log K}$

**Memória:** $\bigO{K}$

</div>

O teste de todos os pares domina: são cerca de $5 \cdot 10^5$. No lugar da DSU, uma busca que parte dos sensores ligados a $A$ também serve.

## Código

```cpp title="Arte Valiosa"
--8<-- "editoriais/problemas/beecrowd-2962.cpp"
```

!!! cuidado "Erros comuns"

    -   Agrupar as paredes erradas, como esquerda com direita. Confira com um sensor sozinho no canto da entrada: ele toca a esquerda e a de baixo, e precisa bloquear.

    -   Usar `<` no lugar de `<=`. O alarme dispara a **exatamente** $S$ metros, então círculos que só encostam já bloqueiam.

    -   Calcular distâncias com `double` e comparar por igualdade.

    -   Usar o mesmo nó para as quatro paredes. Qualquer sensor encostado em uma parede bloquearia tudo.

**No guia:** [Seção 5.2](../../05-estruturas-de-dados/dsu.md) (DSU) e [Seção 15.12](../../15-geometria/circulos.md) (círculos).

**Testes:** os 3 exemplos oficiais, 207 salas pequenas em que uma busca em uma grade fina dá uma resposta segura e um caso com $K = 1000$. Sem envio ao juiz.

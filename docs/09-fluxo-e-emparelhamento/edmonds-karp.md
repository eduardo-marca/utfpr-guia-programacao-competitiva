# Ford-Fulkerson e Edmonds-Karp

<!-- apostila:inicio -->

O método de **Ford-Fulkerson** é a ideia da seção anterior transformada em algoritmo: enquanto houver caminho aumentante, envie o gargalo por ele. Com capacidades inteiras, cada iteração aumenta o fluxo em pelo menos 1, então são no máximo $F$ iterações ($F$ = fluxo máximo), em $\bigO{E \cdot F}$. Quando $F$ é pequeno (por exemplo, fluxos unitários com poucos caminhos), isso basta.

O método não diz *qual* caminho usar, e uma escolha ruim pode ser lenta. O algoritmo de **Edmonds-Karp** escolhe sempre o caminho com *menos arestas*, encontrado por BFS. Pode-se provar que a distância de $s$ a cada vértice no residual nunca diminui e que cada aresta vira gargalo $\bigO{V}$ vezes, o que limita o número de iterações a $\bigO{VE}$, independentemente das capacidades.

<a id="cod-edmonds-karp" class="ancora"></a>

```cpp title="Código 9.1 · Fluxo máximo com Edmonds-Karp"
--8<-- "09-fluxo-e-emparelhamento/edmonds-karp.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{V E^2}$

**Memória:** $\bigO{V + E}$

</div>

!!! exemplo "Exemplo: Download Speed, CSES"

    Velocidade máxima de download do servidor 1 ao computador $n$, com as conexões e suas velocidades: exatamente um fluxo máximo de $1$ a $n$. Arestas paralelas não atrapalham: cada uma é uma aresta separada.

<!-- apostila:fim -->

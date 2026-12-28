# Ford-Fulkerson e Edmonds-Karp

<!-- animacao:edmonds-karp antes:cod-edmonds-karp -->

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

## Exemplos e detalhes

### Os caminhos da animação

| Iteração | Caminho | Folga de cada aresta | Gargalo | Fluxo total |
|---|---|---|---:|---:|
| 1 | 0, 1, 4, 7 | 4, 3, 3 | 3 | 3 |
| 2 | 0, 1, 5, 6, 7 | 1, 2, 4, 2 | 1 | 4 |
| 3 | 0, 2, 3, 4, 1, 5, 6, 7 | 3, 2, 3, **3**, 1, 3, 1 | 1 | 5 |

Na terceira iteração, o passo de 4 para 1 usa a aresta $1 \to 4$ ao contrário. A folga 3 é o fluxo que passa nela, e que pode ser desfeito. Depois do envio, uma unidade que ia por $1 \to 4$ passa a ir por $1 \to 5$, e o vértice 4 recebe a mesma quantidade vinda de 3.

!!! dica "Sem a aresta reversa, a resposta seria 4"
    Depois das duas primeiras iterações, nenhum caminho só com arestas no sentido original chega ao 7. É a possibilidade de desfazer uma escolha que leva ao máximo.

### Ler o fluxo de cada aresta

A aresta criada pela $k$-ésima chamada de `add`, contando do zero, é `e[2 * k]`, e a reversa é `e[2 * k + 1]`. Como a reversa começa com capacidade 0, no fim ela guarda exatamente o fluxo que passou:

```cpp title="Fluxo na k-ésima aresta adicionada"
ll fluxo_na_aresta(const EdmondsKarp& g, int k) { return g.e[2 * k + 1].cap; }
```

### Erros comuns

#### Tratar aresta não dirigida como uma só

Para uma ligação de mão dupla com capacidade $c$, chame `add(u, v, c)` e `add(v, u, c)`.

#### Esquecer que o fluxo pode passar de `int`

A soma de várias capacidades de até $10^9$ não cabe em 32 bits. O código usa `ll` nas capacidades e no total.

#### Usar Edmonds-Karp em grafos grandes

Com milhares de vértices e arestas, prefira o [Dinic](dinic.md), que tem a mesma interface.

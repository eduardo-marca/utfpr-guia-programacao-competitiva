# Ford-Fulkerson e Edmonds-Karp

<!-- animacao:edmonds-karp antes:cod-edmonds-karp -->

<!-- apostila:inicio -->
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

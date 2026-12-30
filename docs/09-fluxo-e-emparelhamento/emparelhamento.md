# Emparelhamento bipartido

<!-- animacao:kuhn antes:cod-kuhn -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### As trocas da animação

As pessoas são 0, 1, 2 e 3, e os itens, `a`, `b`, `c` e `d`. A pessoa 0 aceita `a` e `b`; a 1, só `a`; a 2, `b`, `c` e `d`; a 3, só `c`.

| Pessoa | Caminho encontrado | Pares depois |
|---|---|---|
| 0 | 0 → a | 0a |
| 1 | 1 → a → 0 → b | 0b, 1a |
| 2 | 2 → c | 0b, 1a, 2c |
| 3 | 3 → c → 2 → d | 0b, 1a, 2d, 3c |

Um algoritmo guloso, que nunca troca, daria `a` para 0 e deixaria 1 sem nada.

### Problema: dominós num tabuleiro com buracos

Quantos dominós $1 \times 2$ cabem, sem sobreposição, nas casas livres? Pinte o tabuleiro como um de xadrez. Todo dominó cobre uma casa preta e uma branca vizinhas, então cada dominó é um par do emparelhamento entre as duas cores.

```text
..#
...
#..
```

Aqui há 3 casas livres com $i + j$ par e 4 com $i + j$ ímpar. A resposta é no máximo 3, e o emparelhamento chega lá.

```cpp title="Maior número de dominós nas casas livres"
int dominos(const vector<string>& g) {
    int n = sz(g), m = sz(g[0]);
    vector<vi> adj(n * m);                  // só as casas com i + j par têm lista
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '#' || (i + j) % 2) continue;
            for (auto [di, dj] : {pii{0, 1}, {1, 0}, {0, -1}, {-1, 0}}) {
                int a = i + di, b = j + dj;
                if (a >= 0 && a < n && b >= 0 && b < m && g[a][b] != '#')
                    adj[i * m + j].push_back(a * m + b);
            }
        }
    return Kuhn(n * m, n * m, adj).resolve();
}
```

### Como reconhecer

- Dois grupos, e cada elemento pode ser usado uma vez só: pessoas e tarefas, linhas e colunas.
- Uma grade em que cada peça cobre duas casas vizinhas.
- O problema pede o maior conjunto sem conflitos, e os conflitos só existem entre grupos diferentes: é o conjunto independente máximo.

### Erros comuns

#### Não limpar `vis` a cada pessoa

Cada busca começa com todos os itens não visitados. Mas dentro da mesma busca o `vis` não é desfeito: um item que falhou uma vez falharia de novo.

#### Usar num grafo que não é bipartido

Com um ciclo ímpar, os caminhos deste algoritmo não bastam. Confira a [bipartição](../07-grafos/dfs.md) antes.

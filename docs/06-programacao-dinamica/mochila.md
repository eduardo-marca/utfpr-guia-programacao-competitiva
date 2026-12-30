# Problemas da mochila

<!-- animacao:mochila antes:cod-mochila -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### A tabela passo a passo

As linhas representam quantos itens já consideramos e as colunas representam a capacidade disponível.

| Itens considerados | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| Nenhum | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| A `(3, 4)` | 0 | 0 | 0 | 4 | 4 | 4 | 4 |
| A, B `(4, 5)` | 0 | 0 | 0 | 4 | 5 | 5 | 5 |
| A, B, C `(2, 3)` | 0 | 0 | 3 | 4 | 5 | 7 | **8** |

Na última célula, `dp[3][6]`, há duas opções:

```text
Não usar C: dp[2][6] = 5
Usar C:     dp[2][4] + 3 = 5 + 3 = 8
```

Escolhemos `8`. Observe que a transição usa a **linha anterior**: por isso o item C não pode ser escolhido duas vezes.

### Versão didática com tabela 2D

```cpp
struct Item {
    int weight, value;
};

int knapsack_01(const vector<Item>& items, int capacity) {
    int n = static_cast<int>(items.size());
    vector dp(n + 1, vector<int>(capacity + 1, 0));

    for (int i = 1; i <= n; i++) {
        int weight = items[i - 1].weight;
        int value = items[i - 1].value;

        for (int b = 0; b <= capacity; b++) {
            dp[i][b] = dp[i - 1][b];

            if (weight <= b) {
                dp[i][b] = max(dp[i][b], dp[i - 1][b - weight] + value);
            }
        }
    }

    return dp[n][capacity];
}
```

Essa versão usa $O(N \cdot C)$ de tempo e memória, em que `C` é a capacidade. Ela é a melhor para aprender, depurar e reconstruir os itens escolhidos.

### Quais itens foram escolhidos

Depois de calcular a tabela, começamos em `i = n`, `b = capacity`.

- Se `dp[i][b] == dp[i-1][b]`, o item `i` não foi usado.
- Caso contrário, ele foi usado; guardamos o item e fazemos `b -= weight[i]`.

```cpp
vector<int> chosen;
for (int i = n, b = capacity; i >= 1; i--) {
    if (dp[i][b] != dp[i - 1][b]) {
        chosen.push_back(i - 1);
        b -= items[i - 1].weight;
    }
}
reverse(chosen.begin(), chosen.end());
```

No exemplo, a reconstrução seleciona B e C.

### Quando a mochila não é viável

A complexidade depende da capacidade, e não apenas da quantidade de itens. Se `C` for da ordem de $10^9$, uma DP de tamanho `C` não cabe. Procure então por outra dimensão de estado, como valor total, soma de valores pequena, meet-in-the-middle ou outra técnica.

# Problemas da mochila

<!-- animacao:mochila antes:cod-mochila -->

<!-- apostila:inicio -->

**Problema.** Há $n$ itens; o item $i$ pesa $w_i$ e vale $v_i$. Qual o maior valor total que cabe numa mochila de capacidade $W$, se cada item pode ser levado no máximo uma vez? É o **problema da mochila 0/1**.

Seja $\mathit{dp}[i][c]$ o maior valor usando apenas os $i$ primeiros itens com capacidade $c$. O item $i$ fica de fora ou entra:

$$
\mathit{dp}[i][c] = \max\big(\mathit{dp}[i-1][c],\
\mathit{dp}[i-1][c - w_i] + v_i\big) \quad (\text{o segundo termo só se } w_i \le c).
$$

São $n \cdot W$ estados com transição $\bigO{1}$.

**Uma linha só.** Cada linha depende apenas da anterior, então um único vetor $\mathit{dp}[c]$ basta, desde que $c$ seja percorrido de **cima para baixo**: assim, quando calculamos $\mathit{dp}[c]$, $\mathit{dp}[c - w_i]$ ainda tem o valor da linha anterior (sem o item $i$). Percorrendo de baixo para cima, $\mathit{dp}[c - w_i]$ já poderia conter o item $i$, e ele seria usado várias vezes; isso é exatamente a **mochila ilimitada**, em que cada item pode ser repetido.

**Mochila limitada.** Se o item $i$ pode ser usado até $q_i$ vezes, tratar cada cópia como um item custa $\bigO{W \sum q_i}$. Melhor: agrupe as cópias em pacotes de $1, 2, 4, \ldots, 2^{k-1}$ e um resto. Qualquer quantidade entre $0$ e $q_i$ é soma de um subconjunto desses pacotes, então basta resolver uma mochila 0/1 com $\bigO{\log q_i}$ pacotes por item.

**Soma de subconjuntos.** Para saber quais somas são possíveis com um subconjunto dos valores $a_1, \ldots, a_n$, use um vetor booleano $\mathit{pode}[s]$ e a mesma transição da mochila 0/1. Com um `bitset` ([Seção 2.7](../02-cpp-e-stl/bits.md)), a transição para todos os $s$ de uma vez é `pode `= pode << a[i]|, o que divide o custo por 64.

<a id="cod-mochila" class="ancora"></a>

```cpp title="Código 6.7 · Mochila 0/1, ilimitada, limitada e soma de subconjuntos"
--8<-- "06-programacao-dinamica/mochila.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n W}$

**Memória:** $\bigO{W}$

</div>

!!! exemplo "Exemplo: Pesos $\{3, 4, 5\}$, valores $\{30, 50, 60\}$, $W = 8$"

    Com o vetor único, após o item 1 temos $\mathit{dp}[3..8] = 30$; após o item 2, $\mathit{dp}[4..6] = 50$ e $\mathit{dp}[7..8] = 80$; após o item 3, $\mathit{dp}[8] = \max(80, \mathit{dp}[3] + 60) = 90$. A resposta é 90 (itens 1 e 3).

!!! cuidado "Cuidado"

    A complexidade $\bigO{nW}$ depende do *valor* de $W$, não do seu número de dígitos (é *pseudopolinomial*). Com $W$ até $10^9$ e valores pequenos, inverta os papéis: $\mathit{dp}[v]$ = menor peso para obter valor exatamente $v$ (AtCoder *Knapsack 2*). Com $n \le 40$ e tudo grande, use *meet in the middle* ([Seção 4.3](../04-paradigmas/meet-in-the-middle.md)).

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

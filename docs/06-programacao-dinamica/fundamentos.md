# Fundamentos

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### O roteiro para criar uma DP

#### Defina o estado

Escreva uma frase completa para `dp[...]`.

- `dp[x]` = menor número de moedas para formar a soma `x`;
- `dp[i][j]` = quantidade de caminhos até a célula `(i, j)`;
- `dp[i][b]` = maior valor usando os primeiros `i` itens com orçamento `b`;
- `dp[mask][last]` = menor custo para visitar `mask` e terminar em `last`.

#### Encontre a transição

Pergunte quais estados menores podem produzir o atual. Para cada possibilidade, combine a resposta anterior com a escolha feita agora.

#### Escolha os casos base

Estados sem predecessores precisam de valores iniciais corretos. Eles podem representar uma solução vazia, a origem de um grid ou uma situação impossível.

#### Determine a ordem de cálculo

Todo estado precisa ser calculado depois dos estados dos quais depende. Isso exige atenção em grids, intervalos, grafos e máscaras.

#### Extraia a resposta

A resposta pode estar em `dp[target]` ou ser o máximo/mínimo entre estados finais.

### Padrões de estado frequentes

| Padrão | Estado típico | Exemplo |
|---|---|---|
| Prefixo | `dp[i]` | melhor resposta nos primeiros `i` elementos |
| Grid | `dp[i][j]` | caminhos até a célula `(i, j)` |
| Mochila | `dp[i][b]` ou `dp[b]` | itens considerados e orçamento |
| Intervalo | `dp[l][r]` | resposta para o subvetor `[l, r]` |
| Subconjunto | `dp[mask]` | elementos já escolhidos |
| Árvore | `dp[v][state]` | resposta na subárvore de `v` |
| DAG | `dp[v]` | melhor resposta ao chegar em `v` |

#### Exemplo curto: caminhos em um grid

```cpp
dp[0][0] = 1;
for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
        if (blocked[i][j]) {
            continue;
        }
        if (i > 0) dp[i][j] += dp[i - 1][j];
        if (j > 0) dp[i][j] += dp[i][j - 1];
    }
}
```

O estado `dp[i][j]` guarda apenas a quantidade de rotas até a célula; não importa qual rota específica foi usada.

### Erros comuns

1. **Estado insuficiente:** duas situações com futuros diferentes não podem compartilhar estado.
2. **Caso base incorreto:** a solução vazia pode valer `0`, `1`, `-INF` ou `INF`, conforme o problema.
3. **Zero para impossível:** em minimização, use `INF` e só faça transições de estados alcançáveis.
4. **Ordem errada:** verifique que toda leitura vem de uma versão válida do estado.
5. **Estados demais:** se existem $N \cdot M$ estados e cada um faz $K$ transições, a complexidade é $O(NMK)$.

### Antes de submeter

1. Consigo definir `dp[...]` em uma frase?
2. Cada transição usa estados já calculados?
3. Casos base e impossíveis foram inicializados?
4. A ordem dos laços respeita as dependências?
5. A resposta está no estado certo ou exige máximo/mínimo final?
6. O tipo numérico suporta os valores da DP?

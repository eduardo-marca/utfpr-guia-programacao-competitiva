# Árvore de Fenwick (BIT)

<!-- animacao:fenwick antes:cod-fenwick -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Por que `i & -i` funciona

A estrutura interna usa índices de `1` até `N`. Cada `bit[i]` guarda a soma de um bloco que termina em `i`; o tamanho desse bloco é o último bit ligado de `i`:

```cpp
int lowbit = i & -i;
```

| `i` | Binário | `i & -i` | Intervalo guardado em `bit[i]` |
|---:|---|---:|---|
| 1 | `0001` | 1 | `[1, 1]` |
| 2 | `0010` | 2 | `[1, 2]` |
| 3 | `0011` | 1 | `[3, 3]` |
| 4 | `0100` | 4 | `[1, 4]` |
| 6 | `0110` | 2 | `[5, 6]` |
| 8 | `1000` | 8 | `[1, 8]` |

Para o vetor abaixo, os nós da BIT representam estes blocos:

```text
Índice:  1  2  3  4  5  6  7  8
Valor:  [2, 1, 3, 4, 5, 2, 6, 1]

bit[1]=2, bit[2]=3, bit[3]=3, bit[4]=10,
bit[5]=5, bit[6]=7, bit[7]=6, bit[8]=24
```

### Frequências e o k-ésimo elemento

Se a BIT guarda frequências, a soma de prefixo informa quantos elementos existem até uma posição. O método `kth` desce diretamente pelos blocos e localiza o k-ésimo elemento ativo em $O(\log N)$. Ele é útil em remoções por ordem, rankings e multiconjuntos.

### Erros comuns

1. Usar o índice `0` nos laços internos: ele nunca avança.
2. Confundir soma de `delta` com atribuição de um novo valor.
3. Misturar prefixos inclusivos com a API `[0, end)`.
4. Usar `kth` quando as frequências podem ser negativas, pois os prefixos deixam de ser monotônicos.

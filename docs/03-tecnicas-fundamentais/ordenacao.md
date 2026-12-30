# Ordenação e aplicações

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### Exemplo: compressão com Fenwick

Suponha consultas que perguntam quantos valores estão entre `L` e `R`. Depois de comprimir os valores de todas as atualizações e limites de consulta, uma Fenwick Tree pode armazenar frequências por rank.

Para um limite qualquer `x`:

```cpp
int count_less_than_or_equal(long long x) {
    int end = upper_bound(coordinates.begin(), coordinates.end(), x)
            - coordinates.begin();
    return fenwick.prefix_sum(end);
}
```

Então a quantidade em `[L, R]` é:

```cpp
count_less_than_or_equal(R) - count_less_than_or_equal(L - 1)
```

O uso de `upper_bound` é importante: ele retorna o primeiro valor estritamente maior que `x`, incluindo todos os valores iguais a `x` no prefixo.

### Adaptações da compressão

| Objetivo | Busca em `coordinates` |
|---|---|
| Rank exato de um valor existente | `lower_bound(x)` |
| Quantidade de valores `< x` | `lower_bound(x)` |
| Quantidade de valores `<= x` | `upper_bound(x)` |
| Valores no intervalo `[L, R]` | prefixo em `upper_bound(R)` menos prefixo em `lower_bound(L)` |

#### Compressão em duas dimensões

Para pontos `(x, y)`, muitas soluções comprimem apenas uma dimensão e ordenam a outra. Isso é comum em sweep line: ordene por `x`, comprima `y` e use uma Fenwick Tree sobre os ranks de `y`.

### Erros comuns na compressão

1. Esquecer valores que aparecem apenas em atualizações futuras.
2. Usar `lower_bound` quando a consulta exige incluir valores iguais ao limite superior.
3. Esperar que a compressão preserve distâncias; ela preserva ordem e igualdade, não diferenças numéricas.
4. Atribuir ranks diferentes para valores repetidos.
5. Misturar ranks 0-based com estruturas internas 1-based, como Fenwick Tree.

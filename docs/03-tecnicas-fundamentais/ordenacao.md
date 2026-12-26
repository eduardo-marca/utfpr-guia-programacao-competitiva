# Ordenação e aplicações

<!-- apostila:inicio -->

Ordenar é a etapa inicial de muitas soluções: depois de ordenar, elementos iguais ficam juntos, o menor e o maior estão nas pontas e podemos usar busca binária e dois ponteiros. Na prática usamos `sort` da STL, que roda em $\bigO{n \log n}$ ([Seção 2.6](../02-cpp-e-stl/algoritmos.md)). Mesmo assim, vale conhecer como algoritmos de ordenação funcionam, pois as suas ideias reaparecem em outros problemas.

## Ordenação por inserção

A **ordenação por inserção** (*insertion sort*) mantém o prefixo $a[0..i-1]$ ordenado e, a cada passo, insere $a[i]$ na posição correta desse prefixo, deslocando para a direita os elementos maiores.

<a id="cod-insertion-sort" class="ancora"></a>

```cpp title="Código 3.2 · Ordenação por inserção"
--8<-- "03-tecnicas-fundamentais/insertion-sort.cpp"
```

No pior caso (vetor em ordem decrescente) ela faz $\bigO{n^2}$ deslocamentos. Mais precisamente, cada deslocamento desfaz exatamente uma **inversão**, isto é, um par $i < j$ com $a[i] > a[j]$; logo o custo é $\bigO{n + I}$, em que $I$ é o número de inversões. Ela é rápida para vetores quase ordenados. Ordenações por comparação eficientes, como o *merge sort* ([Seção 4.5](../04-paradigmas/divisao-conquista.md)), atingem $\bigO{n \log n}$, e é possível provar que nenhum algoritmo que só compara elementos pode fazer menos que $\bigOmega{n \log n}$ comparações no pior caso.

## Ordenação por contagem

Quando os valores são inteiros pequenos, em $[0, M]$, a **ordenação por contagem** (*counting sort*) escapa do limite $\bigOmega{n \log n}$: conta quantas vezes cada valor aparece e reescreve o vetor em ordem.

<a id="cod-counting-sort" class="ancora"></a>

```cpp title="Código 3.3 · Ordenação por contagem"
--8<-- "03-tecnicas-fundamentais/counting-sort.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + M}$

**Memória:** $\bigO{M}$

</div>

## Ordenação por vários critérios

Para ordenar por vários critérios, há duas opções: um comparador que compara o primeiro critério e, em caso de empate, o seguinte ([Código 2.8](../02-cpp-e-stl/algoritmos.md#cod-algoritmos)); ou montar pares e tuplas, que já são comparados lexicograficamente. Para ordem decrescente em um critério, negue o valor. Muitas vezes também é útil ordenar os *índices* em vez dos valores, para não perder a posição original:

```cpp title="Ordenar índices por valor (e por índice no empate)"
vector<int> idx(n);
iota(all(idx), 0);                          // 0, 1, ..., n-1
sort(all(idx), [&](int i, int j) {
    return make_pair(a[i], i) < make_pair(a[j], j);
});
```

## Compressão de coordenadas

Muitas técnicas indexam vetores pelos *valores* da entrada, o que é impossível se eles vão até $10^9$. Se só a *ordem relativa* dos valores importa, podemos trocar cada valor pela sua posição entre os valores distintos ordenados: $[1000, -5, 42, -5, 7]$ vira $[3, 0, 2, 0, 1]$. Essa é a **compressão de coordenadas**: os valores passam a estar em $[0, k)$, com $k \le n$ distintos.

<a id="cod-compressao" class="ancora"></a>

```cpp title="Código 3.4 · Compressão de coordenadas"
--8<-- "03-tecnicas-fundamentais/compressao.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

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

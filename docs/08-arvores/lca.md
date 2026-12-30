# Menor ancestral comum (LCA)

<!-- animacao:lca antes:cod-lca -->

<!-- apostila:inicio -->
<!-- apostila:fim -->

## Exemplos e detalhes

### A tabela `up` da animação

A árvore da animação tem 13 vértices e raiz 0. A linha `up[0]` é o pai de cada vértice. As outras saem da anterior: dar $2^j$ passos é dar $2^{j-1}$ passos duas vezes.

| Vértice | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Profundidade | 0 | 1 | 1 | 2 | 2 | 3 | 3 | 2 | 4 | 4 | 5 | 6 | 7 |
| `up[0]` (1 passo) | 0 | 0 | 0 | 1 | 1 | 3 | 4 | 2 | 5 | 6 | 8 | 10 | 11 |
| `up[1]` (2 passos) | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 3 | 4 | 5 | 8 | 10 |
| `up[2]` (4 passos) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 3 | 5 |
| `up[3]` (8 passos) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

Por exemplo, `up[1][12] = up[0][up[0][12]] = up[0][11] = 10` e `up[2][12] = up[1][up[1][12]] = up[1][10] = 5`. Um salto que passaria da raiz fica nela, porque `up[0][0] = 0`.

Para calcular `lca(12, 9)`:

1. As profundidades são 7 e 4. A diferença é $3 = 1 + 2$: o vértice 12 sobe 1 passo, até 11, e depois 2, até 8.
2. Com `a = 8` e `b = 9`, os saltos de 8 e de 4 levariam os dois à raiz 0, e são recusados.
3. O salto de 2 leva a 3 e 4, que são diferentes: os dois sobem.
4. O salto de 1 levaria os dois a 1, e é recusado. O LCA é `up[0][3] = 1`.

A distância é $7 + 4 - 2 \cdot 1 = 9$ arestas.

!!! dica "Por que recusar um ancestral comum?"
    Se os dois saltos caem no mesmo vértice, ele é um ancestral comum, mas pode haver outro mais embaixo. Subir só quando os destinos são diferentes garante que `a` e `b` nunca passam do LCA. No fim, falta exatamente um passo.

### Perguntas que viram LCA

Com `lca`, `kth` e `dist` do [Código 8.3](#cod-lca), várias perguntas sobre caminhos ficam curtas. Os exemplos usam a árvore da animação.

| Pergunta | Como responder | Exemplo |
|---|---|---|
| `x` é ancestral de `y`? | `lca(x, y) == x` | 3 é ancestral de 12: `lca(3, 12) = 3` |
| `x` está no caminho entre `a` e `b`? | `dist(a, x) + dist(x, b) == dist(a, b)` | 5 está entre 12 e 9: $4 + 5 = 9$ |
| Qual é o LCA de `a` e `b` se a raiz for `r`? | o mais profundo entre `lca(a, b)`, `lca(a, r)` e `lca(b, r)` | `a = 12`, `b = 9`, `r = 10`: entre 1, 10 e 1, é 10 |
| Qual vértice está a `k` passos de `a`, indo para `b`? | subir de `a` ou de `b`, como no código abaixo | a 7 passos de 12, indo para 9: 4 |

Na última pergunta, o caminho sobe de `a` até o LCA e depois desce até `b`. Se `k` cai na descida, contamos a partir de `b`, porque `kth` só sabe subir:

```cpp title="Vértice a k passos de a, no caminho até b"
int no_caminho(LCA& t, int a, int b, int k) {   // 0 <= k <= dist(a, b)
    int c = t.lca(a, b);
    int sobe = t.prof[a] - t.prof[c];           // passos de a até o LCA
    if (k <= sobe) return t.kth(a, k);
    return t.kth(b, t.dist(a, b) - k);
}
```

No exemplo, o LCA é 1 e a subida tem 6 passos. Como $7 > 6$, subimos $9 - 7 = 2$ passos a partir de 9 e chegamos a 4.

### Erros comuns

#### Não parar quando os vértices ficam iguais

Se um vértice é ancestral do outro, eles se igualam já no passo 1. Sem o `if (a == b) return a`, a função devolveria o pai do LCA.

#### Tentar os saltos do menor para o maior

Na subida conjunta, a ordem importa: do maior para o menor, cada salto é tentado uma vez. No `kth`, qualquer ordem serve, porque a soma dos saltos é sempre `k`.

#### Usar `-1` como pai da raiz

`up[j - 1][-1]` acessa fora do vetor. Faça a raiz ser pai de si mesma.

#### Consultar vértices de árvores diferentes

Numa floresta, `lca` devolveria um vértice sem sentido. Confira antes se os dois estão na mesma componente, ou ligue todas as raízes a um vértice extra.

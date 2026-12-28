# Árvore de Fenwick (BIT)

<!-- animacao:fenwick antes:cod-fenwick -->

<!-- apostila:inicio -->

**Problema.** Um vetor sofre atualizações pontuais (“some $v$ a $a[i]$”) intercaladas com consultas de soma em intervalos. Com prefixos, cada atualização custa $\bigO{n}$; sem eles, cada consulta custa $\bigO{n}$.

A **árvore de Fenwick**, ou **BIT** (*Binary Indexed Tree*), faz as duas operações em $\bigO{\log n}$ com um vetor $t$ do mesmo tamanho que $a$ e um código de poucas linhas.

!!! ideia "Ideia principal"

    Com índices a partir de 1, a posição $t[i]$ guarda a soma de um bloco de $a$ que termina em $i$ e cujo tamanho é o *menor bit ligado* de $i$, `i & -i`. Um prefixo qualquer é a união de $\bigO{\log n}$ desses blocos, e cada posição de $a$ pertence a $\bigO{\log n}$ blocos.

| $i$ | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|
| $i$ em binário | 0001 | 0010 | 0011 | 0100 | 0101 | 0110 | 0111 | 1000 |
| `i & -i` | 1 | 2 | 1 | 4 | 1 | 2 | 1 | 8 |
| $t[i]$ guarda | $a_1$ | $a_{1..2}$ | $a_3$ | $a_{1..4}$ | $a_5$ | $a_{5..6}$ | $a_7$ | $a_{1..8}$ |

<figure class="figura" markdown="span" id="fig-fenwick">
![Blocos da árvore de Fenwick com 8 elementos: t(i) guarda a soma das posições sob o seu bloco. Os destacados, t(4), t(6) e t(7), formam o prefixo até 7.](../assets/figuras/05-estruturas-de-dados/fenwick.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 5.1.</strong> Blocos da árvore de Fenwick com 8 elementos: $t[i]$ guarda a soma das posições sob o seu bloco. Os destacados, $t[4]$, $t[6]$ e $t[7]$, formam o prefixo até 7.</figcaption>
</figure>

-   **Soma do prefixo** $a_1 + \cdots + a_i$: some $t[i]$ e passe para o bloco anterior, `i -= i & -i`, que desliga o menor bit de $i$. Por exemplo, o prefixo até 7 é $t[7] + t[6] + t[4]$.

-   **Atualização** de $a_i$: some $v$ em $t[i]$ e em todos os blocos que contêm $i$, visitados com `i += i & -i`. Por exemplo, alterar $a_5$ atualiza $t[5]$, $t[6]$ e $t[8]$.

Os dois laços mudam um bit por passo, então fazem $\bigO{\log n}$ iterações. O [Código 5.7](#cod-fenwick) oferece índices a partir de 0 na interface e converte internamente.

<a id="cod-fenwick" class="ancora"></a>

```cpp title="Código 5.7 · Árvore de Fenwick"
--8<-- "05-estruturas-de-dados/fenwick.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ por operação}$

**Memória:** $\bigO{n}$

</div>

**Busca do $k$-ésimo elemento.** Se o vetor guarda contagens (por exemplo, $a[x] = 1$ se o valor $x$ está num conjunto), a busca pelo menor $i$ com prefixo $\ge k$ encontra o $k$-ésimo menor elemento do conjunto. Em vez de uma busca binária sobre `soma` ($\bigO{\log^2 n}$), a função `lower_bound` desce pelos bits, do mais alto ao mais baixo: se o bloco seguinte ainda não alcança $k$, ele é inteiramente pulado. Isso custa $\bigO{\log n}$ e funciona como um `ordered_set` ([Seção 2.8](../02-cpp-e-stl/pbds.md)) para valores pequenos ou comprimidos ([Seção 3.2](../03-tecnicas-fundamentais/ordenacao.md)).

!!! exemplo "Exemplo: Contagem de inversões com Fenwick"

    Percorra o vetor da esquerda para a direita; para cada $a[j]$, conte quantos valores já vistos são maiores que ele (`j - f.soma(a[j] + 1)`) e depois faça `f.add(a[j], 1)`. Com valores comprimidos em $[0, n)$, isso conta as inversões em $\bigO{n \log n}$, como o merge sort do [Código 4.7](../04-paradigmas/divisao-conquista.md#cod-merge-sort).

**Atualização em intervalo.** Para “some $v$ a $a[l..r]$” com consultas *pontuais*, use uma BIT sobre o vetor de diferenças ([Seção 3.3](../03-tecnicas-fundamentais/prefixos.md)): `add(l, v)`, `add(r + 1, -v)`, e o valor de $a[i]$ é a soma do prefixo até $i$. Para atualizações *e* consultas em intervalo, note que, depois de somar $v$ em $[l, r]$, o prefixo $p(i) = a_0 + \cdots + a_{i-1}$ aumenta $v \cdot (i - l)$ para $l \le i \le r+1$ e $v \cdot (r + 1 - l)$ depois. Isso é uma função linear de $i$, e guardamos os seus coeficientes em duas BITs.

<a id="cod-fenwick-intervalo" class="ancora"></a>

```cpp title="Código 5.8 · Fenwick com atualização e consulta em intervalo"
--8<-- "05-estruturas-de-dados/fenwick-intervalo.cpp"
```

**Fenwick 2D.** A mesma estrutura funciona em duas dimensões, com um laço dentro do outro: soma em retângulos com atualização pontual em $\bigO{\log n \log m}$.

<a id="cod-fenwick-2d" class="ancora"></a>

```cpp title="Código 5.9 · Fenwick 2D"
--8<-- "05-estruturas-de-dados/fenwick-2d.cpp"
```

!!! dica "Dica"

    Prefira a Fenwick quando a operação tem inversa (soma, XOR) e o problema não pede mais do que soma de prefixo e atualização pontual: é mais curta e mais rápida que a segment tree. Para mínimo, máximo ou operações mais complexas, use a segment tree.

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

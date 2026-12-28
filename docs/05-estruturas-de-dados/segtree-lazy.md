# Propagação preguiçosa (lazy propagation)

<!-- animacao:lazy antes:cod-segtree-lazy -->

<!-- apostila:inicio -->

**Problema.** Somar $v$ a todos os elementos de $a[l..r]$ (ou atribuir $v$ a todos eles), intercalado com consultas de soma ou mínimo em intervalos. Atualizar cada folha custaria $\bigO{n}$ por operação.

!!! ideia "Ideia principal"

    Uma atualização em intervalo atinge os mesmos $\bigO{\log n}$ nós que uma consulta. Em cada um deles, atualizamos o valor do nó e deixamos uma *marca* dizendo “os seus filhos ainda precisam receber esta operação”. A marca só é empurrada para baixo quando alguém precisar descer por aquele nó.

Para isso, cada nó guarda, além do valor, uma marca pendente. Duas funções resumem tudo:

-   `aplica(no, marca)`: aplica a operação ao nó *inteiro* (sem descer) e compõe a marca com a que ele já tinha. Para somar $v$ num nó com $k$ elementos, a soma aumenta $k v$ e o mínimo aumenta $v$.

-   `desce(no)`: aplica a marca do nó aos dois filhos e a zera. É chamada antes de descer, tanto na atualização quanto na consulta.

**Composição de operações.** O ponto delicado é compor uma marca nova com uma marca antiga. Para somas, basta somar os valores. Com atribuição *e* soma, representamos a marca como “atribua $x$ (se houver atribuição) e depois some $d$”: uma atribuição nova apaga tudo o que havia (vira “atribua $x'$, some 0”), e uma soma nova só aumenta $d$. Em geral, a marca precisa ser uma família de funções *fechada por composição* (a composição de duas marcas é outra marca) e que possa ser aplicada ao valor agregado de um nó sem conhecer os elementos individuais.

<a id="cod-segtree-lazy" class="ancora"></a>

```cpp title="Código 5.13 · Segment tree com lazy: soma e atribuição em intervalo"
--8<-- "05-estruturas-de-dados/segtree-lazy.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ por operação}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Polynomial Queries, CSES"

    A atualização soma $1, 2, \ldots, r - l + 1$ a $a[l..r]$ (uma progressão aritmética). A marca guarda o primeiro termo e a razão, $(p, d)$; aplicada a um nó com $k$ elementos, a soma aumenta $kp + d\,k(k-1)/2$. Ao descer, o filho direito recebe $(p + d \cdot k_{\text{esq}},\ d)$. Duas progressões se compõem somando primeiros termos e razões.

!!! cuidado "Cuidado"

    -   Esquecer `desce` na consulta dá respostas erradas só depois de certas sequências de operações: teste contra força bruta.

    -   A ordem importa na composição: “some e depois atribua” é diferente de “atribua e depois some”.

    -   Os vetores de nós e de marcas têm tamanho $4n$; com marcas grandes, a memória pode pesar.

<!-- apostila:fim -->

## Exemplos e detalhes

### Simulação passo a passo

Use novamente o vetor:

```text
A = [2, 1, 3, 4, 5, 2, 6, 1]
```

Vamos adicionar `5` ao intervalo `[2, 6]`.

```text
[0, 7] cruza a atualização                  → dividir
├─ [0, 3] cruza a atualização               → dividir
│  ├─ [0, 1] está fora                      → ignorar
│  └─ [2, 3] está totalmente dentro         → aplica(+5)
│      soma: 7 → 17, lazy: +5
└─ [4, 7] cruza a atualização               → dividir
   ├─ [4, 5] está totalmente dentro         → aplica(+5)
   │   soma: 7 → 17, lazy: +5
   └─ [6, 7] cruza a atualização            → dividir
      ├─ [6, 6] está totalmente dentro      → aplica(+5)
      └─ [7, 7] está fora                   → ignorar
```

Foram alterados poucos nós, independentemente de `[2, 6]` possuir cinco elementos. A raiz é recalculada com as somas atualizadas e passa de `24` para `49`.

Se depois consultarmos `[2, 5]`, os nós `[2, 3]` e `[4, 5]` já estão totalmente cobertos e retornam `17` cada um. Nem precisamos propagar suas marcas para as folhas:

$$
17 + 17 = 34
$$

### Quando a marca desce

Continue do estado anterior e consulte `[3, 4]`. Agora a consulta corta ao meio os dois nós que têm marca, e as folhas embaixo deles ainda guardam os valores antigos.

| Nó | Relação com `[3, 4]` | O que acontece |
|---|---|---|
| `[0, 7]`, `[0, 3]`, `[4, 7]` | parcial, sem marca | desce para os filhos |
| `[2, 3]` | parcial, com marca `+5` | `desce`: a folha 2 vai de 3 para 8, e a folha 3, de 4 para 9 |
| `[3, 3]` | dentro | usa `9` |
| `[4, 5]` | parcial, com marca `+5` | `desce`: a folha 4 vai de 5 para 10, e a folha 5, de 2 para 7 |
| `[4, 4]` | dentro | usa `10` |

A resposta é $9 + 10 = 19$. Sem o `desce`, a consulta leria os valores antigos das folhas e responderia $4 + 5 = 9$.

### Atribuição e soma no mesmo nó

No [Código 5.13](#cod-segtree-lazy), a marca significa “atribua `atr`, se `tem_atr`, e depois some `ad`”. Acompanhe um nó que cobre os elementos `[1, 2, 3, 4]` e recebe três operações seguidas, sem que nenhuma marca desça:

| Operação | Elementos, se descesse | `soma` | `mn` | Marca do nó |
|---|---|---:|---:|---|
| início | `[1, 2, 3, 4]` | 10 | 1 | vazia |
| somar 3 | `[4, 5, 6, 7]` | 22 | 4 | some 3 |
| atribuir 4 | `[4, 4, 4, 4]` | 16 | 4 | atribua 4 |
| somar 2 | `[6, 6, 6, 6]` | 24 | 6 | atribua 4, depois some 2 |

A atribuição apagou o “some 3”, porque o valor anterior deixou de importar. Já a soma que veio depois foi guardada ao lado da atribuição. Com três operações pendentes, o nó continua com uma única marca, de tamanho constante.

### Compor atualizações na ordem correta

O ponto mais delicado de uma lazy segtree é que duas marcas podem atingir o mesmo nó antes de serem propagadas.

Para adições, a composição é simples:

```text
+3 seguido de +5  =  +8
```

Para transformações afins, em que cada atualização é `x ← a*x + b`, a ordem importa. Se uma marca antiga é `(a1, b1)` e depois chega `(a2, b2)`, a marca combinada deve representar:

$$
x \leftarrow a_2(a_1x+b_1)+b_2
$$

Logo:

$$
a = a_2a_1, \qquad b = a_2b_1+b_2
$$

!!! dica "Modelo mental"
    Leia uma tag lazy como uma função que ainda será aplicada aos descendentes. Quando uma nova tag chega, componha as funções na mesma ordem em que as atualizações ocorreram.

### Erros comuns

#### Atualizar `lz` sem atualizar `t`

Uma consulta que cobre totalmente o nó retorna `t[p]` sem descer. Portanto, `t[p]` precisa refletir a atualização imediatamente.

#### Esquecer de chamar `desce` antes de uma operação parcial

Se o pai tem uma marca pendente e a operação desce a apenas um filho, os dois filhos precisam receber a marca antes de a árvore ser dividida novamente.

#### Limpar a marca antes de aplicá-la aos dois filhos

Guarde o valor de `lz[p]` até chamar `aplica` nos dois filhos; só depois faça `lz[p] = Marca()`.

#### Usar a fórmula de soma em uma árvore de máximo

Para soma, adicionar `delta` em um segmento de tamanho `len` muda o nó em `delta * len`. Para mínimo ou máximo, a mudança é apenas `delta`.

#### Compor atribuição e adição como se fossem iguais

`set(4)` seguido de `add(3)` é diferente de `add(3)` seguido de `set(4)`. Em operações não comutativas, a ordem das tags é parte da solução.

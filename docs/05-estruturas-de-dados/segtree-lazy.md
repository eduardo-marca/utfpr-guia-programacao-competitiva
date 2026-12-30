# Propagação preguiçosa (lazy propagation)

<!-- animacao:lazy antes:cod-segtree-lazy -->

<!-- apostila:inicio -->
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

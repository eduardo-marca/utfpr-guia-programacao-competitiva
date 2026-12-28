# Árvore de segmentos (segment tree)

<!-- animacao:segtree antes:cod-segtree -->

<!-- apostila:inicio -->

**Problema.** Um vetor sofre atribuições pontuais (“$a[i] \gets v$”) intercaladas com consultas sobre intervalos: soma, mínimo, máximo, ou combinações mais elaboradas.

!!! ideia "Ideia principal"

    Organize o vetor numa árvore binária: cada nó representa um intervalo e guarda a resposta para ele; os filhos dividem o intervalo do pai ao meio, e as folhas são os elementos. Qualquer intervalo é a união de $\bigO{\log n}$ nós, e alterar um elemento muda apenas os $\bigO{\log n}$ nós no caminho até a raiz.

<figure class="figura" markdown="span" id="fig-segtree">
![Segment tree de soma para a = (5, -1, 3, 2, 4, 6, 1, 4). Cada nó mostra o seu intervalo e a soma. A consulta (2, 6) usa os três nós destacados: 5 + 10 + 1 = 16.](../assets/figuras/05-estruturas-de-dados/segtree.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 5.2.</strong> Segment tree de soma para $a = [5, -1, 3, 2, 4, 6, 1, 4]$. Cada nó mostra o seu intervalo e a soma. A consulta $[2, 6]$ usa os três nós destacados: $5 + 10 + 1 = 16$.</figcaption>
</figure>

**Consulta.** Para consultar $[q_l, q_r]$ a partir de um nó com intervalo $[l, r]$: se os intervalos são disjuntos, devolva o elemento neutro (0 para soma); se $[l, r]$ está contido na consulta, devolva o valor do nó; senão, desça para os dois filhos e combine as respostas. Em cada nível da árvore, no máximo dois nós são “parcialmente cobertos” e continuam descendo, então a consulta visita $\bigO{\log n}$ nós.

**Atualização.** Desça até a folha $i$, troque o valor e, na volta da recursão, recalcule cada nó a partir dos filhos.

**Armazenamento.** A raiz é o nó 1, e os filhos do nó $x$ são $2x$ e $2x + 1$. Com $n$ folhas, índices até $4n$ bastam.

<a id="cod-segtree" class="ancora"></a>

```cpp title="Código 5.10 · Segment tree recursiva"
--8<-- "05-estruturas-de-dados/segtree.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ de construção}, \bigO{\log n} \text{ por operação}$

**Memória:** $\bigO{n}$

</div>

A segment tree funciona com qualquer operação **associativa**, isto é, com $(x \circ y) \circ z = x \circ (y \circ z)$, e um elemento neutro: soma, mínimo, máximo, MDC, produto de matrizes, e também nós com várias informações. Por exemplo, para a maior soma de subvetor de um intervalo (CSES *Subarray Sum Queries*), cada nó guarda a soma total, o melhor prefixo, o melhor sufixo e a melhor resposta; a combinação de dois nós calcula os quatro valores do pai. A [Seção 5.7](segtree-adaptar.md) mostra como montar nós assim para cada problema.

**Versão iterativa.** Uma implementação sem recursão guarda as folhas em $t[n..2n-1]$ e os nós internos em $t[1..n-1]$, com os filhos de $i$ em $2i$ e $2i+1$; funciona para qualquer $n$, não só potências de 2. A atualização sobe da folha até a raiz. A consulta em $[l, r)$ sobe com dois ponteiros: quando $l$ é filho direito (ímpar), o nó $l$ entra na resposta e $l$ passa para a direita; simetricamente para $r$. O [Código 5.11](#cod-segtree-iterativa) é genérico: recebe o tipo, o neutro e a operação, e mantém a ordem dos operandos, o que permite operações não comutativas.

<a id="cod-segtree-iterativa" class="ancora"></a>

```cpp title="Código 5.11 · Segment tree iterativa e genérica"
--8<-- "05-estruturas-de-dados/segtree-iterativa.cpp"
```

```cpp title="Uso da segment tree iterativa para máximo"
SegIt<ll> s(n, LLONG_MIN, [](ll a, ll b) { return max(a, b); });
for (int i = 0; i < n; i++) s.t[n + i] = a[i];
s.build();
s.update(3, 10);              // a[3] = 10
ll m = s.query(2, 6);         // máximo de a[2..5]
```

!!! cuidado "Cuidado"

    -   A versão iterativa usa intervalo *semiaberto* $[l, r)$; a recursiva, fechado $[l, r]$. Misturar as convenções é fonte comum de erro.

    -   O elemento neutro precisa ser neutro de verdade: para mínimo, `LLONG_MAX` (ou um valor maior que qualquer elemento), não $0$.

    -   O `function` da versão genérica tem um custo pequeno por chamada; se o tempo estiver apertado, troque-o pela operação escrita diretamente.

## Descida na segment tree

Perguntas como “qual a primeira posição $i \ge l$ com $a[i] \ge x$?” poderiam ser respondidas com busca binária sobre consultas de máximo, em $\bigO{\log^2 n}$. A própria árvore permite fazer melhor: descendo a partir da raiz, um nó cujo máximo é menor que $x$ (ou que está todo antes de $l$) é descartado inteiro; caso contrário, tentamos primeiro o filho esquerdo e só depois o direito. Só os nós no caminho até a resposta e os $\bigO{\log n}$ nós da borda esquerda da consulta são explorados até o fim, então o custo é $\bigO{\log n}$.

<a id="cod-segtree-descida" class="ancora"></a>

```cpp title="Código 5.12 · Descida na segment tree de máximo"
--8<-- "05-estruturas-de-dados/segtree-descida.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Hotel Queries, CSES"

    Cada grupo de turistas ocupa o primeiro hotel com pelo menos $r$ quartos livres. Com `primeiro(0, r)` encontramos o hotel e com `update` diminuímos os quartos livres: $\bigO{\log n}$ por grupo. A mesma ideia, numa árvore de somas, encontra a $k$-ésima posição com valor 1 (como `lower_bound` da Fenwick, [Código 5.7](fenwick.md#cod-fenwick)).

<!-- apostila:fim -->

## Exemplos e detalhes

### Uma consulta passo a passo

Vamos calcular a soma no intervalo `[2, 6]` do vetor `[2, 1, 3, 4, 5, 2, 6, 1]`. Não precisamos visitar todas as folhas; basta decompor a consulta em nós cujos segmentos já estão completamente dentro do intervalo.

```text
Consulta: [2, 6]

[0, 7]  cruza a consulta                 → dividir
├─ [0, 3] cruza a consulta                → dividir
│  ├─ [0, 1] está fora                    → ignorar
│  └─ [2, 3] está totalmente dentro       → usar 7
└─ [4, 7] cruza a consulta                → dividir
   ├─ [4, 5] está totalmente dentro       → usar 7
   └─ [6, 7] cruza a consulta             → dividir
      ├─ [6, 6] está totalmente dentro    → usar 6
      └─ [7, 7] está fora                 → ignorar

Resposta: 7 + 7 + 6 = 20
```

Em cada nó, há três casos:

| Relação entre o nó `[l, r]` e a consulta `[ql, qr]` | Ação |
|---|---|
| Sem interseção | Retornar o elemento neutro. |
| Intervalo do nó inteiramente contido | Usar o valor já armazenado no nó. |
| Interseção parcial | Consultar os dois filhos e combinar as respostas. |

Para soma, o elemento neutro é `0`, pois `x + 0 = x`. Essa escolha é essencial: segmentos fora da consulta não podem alterar a resposta.

### Roteiro de implementação e depuração

Antes de submeter, confira este roteiro:

1. Defina claramente se os intervalos do enunciado são inclusivos ou semiabertos.
2. Escreva a função `merge` e o elemento neutro antes da recursão.
3. Verifique se cada folha recebe a informação correta.
4. Após uma atualização, recalcule todos os ancestrais no caminho até a raiz.
5. Teste consultas de um único elemento, do vetor inteiro e fora do intervalo relevante.
6. Teste `n = 1`, valores repetidos e valores negativos quando o problema permitir.

Para depurar, um vetor pequeno é melhor que uma entrada aleatória grande. Por exemplo, após cada atualização, compare algumas consultas com a resposta calculada por um laço simples.

### Erros comuns

#### Escolher o neutro errado

O caso de “sem interseção” participa da combinação. Para mínimo, use `+INF`; para máximo, `-INF`; para soma e XOR, `0`.

#### Misturar intervalos inclusivos e semiabertos

Este capítulo usa `[left, right]`. Se você preferir `[left, right)`, ajuste consistentemente a construção, as consultas e os testes de sobreposição.

#### Esquecer de recalcular o pai

Depois de mudar uma folha, todo ancestral precisa receber novamente o resultado de `merge(filho_esquerdo, filho_direito)`.

#### Usar segtree quando uma solução simples basta

Se não há atualizações, prefix sums, sparse table ou uma solução offline podem ser mais simples. A árvore de segmentos é poderosa, mas não deve ser automática.

#### Não provar o que o nó guarda

Em uma adaptação, escreva uma frase como: “`tree[p]` guarda o máximo subvetor do segmento `[l, r]`”. Se não for possível explicar como dois filhos produzem essa informação, o `merge` provavelmente está incompleto.

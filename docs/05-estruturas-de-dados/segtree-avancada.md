# Variações da segment tree

<!-- apostila:inicio -->

A estrutura recursiva da [Seção 5.5](segtree.md) se adapta a situações em que o vetor é grande demais para caber na memória, em que precisamos consultar versões antigas dos dados ou em que cada nó deve guardar mais do que um número. Esta seção mostra as variações mais comuns.

## Segment tree dinâmica

**Problema.** Somar valores em posições de $0$ a $10^9$ e consultar somas em intervalos, *online* (sem conhecer as operações antes). Um vetor de $4 \cdot 10^9$ nós não cabe na memória, e a compressão de coordenadas ([Código 3.4](../03-tecnicas-fundamentais/ordenacao.md#cod-compressao)) exige conhecer todas as posições de antemão.

!!! ideia "Ideia principal"

    Só os nós no caminho até uma posição atualizada têm valor diferente de zero. Criamos cada nó apenas quando uma atualização passa por ele; um filho inexistente representa um intervalo todo de zeros.

Cada nó guarda os índices dos filhos num vetor de nós (0 é o nó nulo), em vez de usar a numeração $2i$, $2i+1$. Uma atualização cria no máximo $\lceil \log_2(\mathit{hi} - \mathit{lo} + 1) \rceil + 1$ nós, então $q$ operações usam $\bigO{q \log C}$ nós, em que $C$ é o tamanho do intervalo de posições.

<a id="cod-segtree-dinamica" class="ancora"></a>

```cpp title="Código 5.20 · Segment tree dinâmica (posições até 10⁹)"
--8<-- "05-estruturas-de-dados/segtree-dinamica.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log C} \text{ por operação}$

**Memória:** $\bigO{q \log C}$

</div>

!!! cuidado "Cuidado"

    -   Com o vetor `t` crescendo durante a recursão, referências como `t[no]` podem ficar inválidas depois de um `push_back`. Por isso o código guarda o novo índice numa variável antes de atribuí-lo (ou chame `t.reserve` no início).

    -   Se todas as posições forem conhecidas antes (problema *offline*), a compressão de coordenadas com uma segment tree comum é mais simples e mais rápida.

## Segment tree persistente

**Problema.** Uma estrutura é **persistente** quando, após cada atualização, a versão anterior continua disponível para consultas (e até para novas atualizações). Exemplo: Range Queries and Copies (CSES) pede para copiar um vetor inteiro e alterar a cópia, mantendo todas as versões.

!!! ideia "Ideia principal"

    Uma atualização pontual muda só os $\bigO{\log n}$ nós do caminho da raiz até a folha. Em vez de alterá-los, criamos cópias deles; as cópias apontam para os filhos antigos que não mudaram. A nova raiz representa a nova versão, e as raízes antigas continuam válidas.

Assim, cada versão é identificada pelo índice da sua raiz, e versões diferentes compartilham a maior parte dos nós. A versão vazia é o nó 0, cujos filhos são ele mesmo: ele representa uma árvore inteira de zeros sem gastar memória.

<a id="cod-segtree-persistente" class="ancora"></a>

```cpp title="Código 5.21 · Segment tree persistente (com k-ésimo menor)"
--8<-- "05-estruturas-de-dados/segtree-persistente.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ por operação}$

**Memória:** $\bigO{n + q\log n}$

</div>

**$k$-ésimo menor em um intervalo.** A aplicação mais conhecida: dado um vetor fixo, responder “qual o $k$-ésimo menor valor de $a[l..r]$?”. Comprima os valores para $0..m-1$ e crie as versões de *prefixo*: a versão $i$ conta, para cada valor, quantas vezes ele aparece em $a[0..i-1]$ (a versão $i+1$ é a versão $i$ com um `add(c, 1)` no valor comprimido $c$ de $a[i]$). A diferença entre as versões $r+1$ e $l$ conta os valores de $a[l..r]$, nó a nó. Descendo pelas duas árvores ao mesmo tempo, como na descida da [Seção 5.5](segtree.md), vamos para a esquerda se a diferença no filho esquerdo for maior que $k$, e para a direita (descontando-a de $k$) caso contrário.

```cpp title="k-ésimo menor de a[l..r] com versões de prefixo"
vll vals = a;                      // compressão de coordenadas
sort(all(vals)), vals.erase(unique(all(vals)), vals.end());
SegPersistente st(sz(vals));
vi raiz = {0};                     // raiz[i]: versão com a[0..i-1]
for (int i = 0; i < n; i++) {
    int c = lower_bound(all(vals), a[i]) - vals.begin();
    raiz.push_back(st.add(raiz[i], c, 1));
}
ll kesimo = vals[st.kth(raiz[l], raiz[r + 1], k)];  // k a partir de 0
```

!!! dica "Dica"

    O mesmo truque das versões de prefixo responde “quantos valores de $a[l..r]$ estão em $[x, y]$?” em $\bigO{\log n}$, *online*: `query(raiz[r+1], x, y) - query(raiz[l], x, y)` (com $x, y$ comprimidos).

## Merge de segment trees { #segtree-merge }

**Problema.** Cada vértice de uma árvore tem um valor. Para cada vértice, qual é o $k$-ésimo menor valor da sua subárvore? Precisamos juntar os conjuntos dos filhos, e o conjunto junto ainda tem de responder a consultas de ordem.

!!! ideia "Ideia principal"

    Represente cada conjunto por uma segment tree dinâmica *sobre os valores*, com a contagem em cada nó. Para juntar duas, percorra-as ao mesmo tempo: onde só uma tem nó, aproveite a subárvore dela inteira, sem copiar.

A função `junta(a, b)` tem três casos: se um dos nós não existe, devolve o outro; se os dois existem, soma as contagens em $a$ e junta os filhos dois a dois. As duas árvores precisam cobrir o mesmo intervalo de valores, para que os nós correspondam.

<figure class="figura" markdown="span" id="fig-segtree-merge">
![Junção de 0, 2 com 2, 3, sobre os valores de 0 a 3. Só os nós destacados existiam nas duas árvores e deram trabalho; os outros foram aproveitados.](../assets/figuras/05-estruturas-de-dados/segtree-merge.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 5.3.</strong> Junção de $\{0, 2\}$ com $\{2, 3\}$, sobre os valores de 0 a 3. Só os nós destacados existiam nas duas árvores e deram trabalho; os outros foram aproveitados.</figcaption>
</figure>

!!! teorema "Teorema 5.2"

    Começando com $m$ conjuntos de um elemento, qualquer sequência de junções custa, no total, $\bigO{m \log C}$, em que $C$ é o número de valores.

??? prova "Demonstração"

    As $m$ árvores iniciais têm, juntas, $\bigO{m \log C}$ nós. Cada chamada em que os dois nós existem elimina um deles (o de $b$ nunca mais é usado), e cada uma dessas faz no máximo duas chamadas que param na hora.

<a id="cod-segtree-merge" class="ancora"></a>

```cpp title="Código 5.22 · Merge de segment trees e k-ésimo menor da subárvore"
--8<-- "05-estruturas-de-dados/segtree-merge.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{m \log C} \text{ para todas as junções}$

**Memória:** $\bigO{m \log C}$

</div>

!!! dica "Dica"

    -   Compare com o *small to large* ([Seção 8.8](../08-arvores/small-to-large.md)): lá, cada elemento é reinserido até $\log n$ vezes, com custo total $\bigO{n \log^2 n}$. O merge tira um logaritmo e mantém a segment tree pronta para consultas.

    -   O nó pode guardar qualquer resumo que se combine a partir dos filhos: depois das duas chamadas, recalcule-o. Só a folha precisa de uma regra própria para juntar dois valores.

!!! cuidado "Cuidado"

    A junção *destrói* $a$ e $b$. Responda às consultas sobre um filho antes de juntá-lo ao pai. Para manter as versões antigas, crie um nó novo em vez de alterar $a$, como na versão persistente.

## Merge sort tree

**Problema.** Para um vetor fixo, responder muitas consultas “quantos elementos de $a[l..r]$ são $\le x$?”.

!!! ideia "Ideia principal"

    Cada nó da segment tree guarda o seu intervalo *ordenado*. Os vetores dos nós são exatamente os passos do merge sort ([Código 4.7](../04-paradigmas/divisao-conquista.md#cod-merge-sort)): o de um nó é a intercalação dos vetores dos filhos. Uma consulta se decompõe nos $\bigO{\log n}$ nós de sempre e, em cada um, uma busca binária conta os elementos $\le x$.

Cada nível da árvore guarda os $n$ elementos uma vez, então a memória é $\bigO{n \log n}$. A consulta custa $\bigO{\log^2 n}$: $\bigO{\log n}$ nós, cada um com uma busca binária.

<a id="cod-merge-sort-tree" class="ancora"></a>

```cpp title="Código 5.23 · Merge sort tree"
--8<-- "05-estruturas-de-dados/merge-sort-tree.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log^2 n} \text{ por consulta}$

**Memória:** $\bigO{n \log n}$

</div>

!!! nota "Observação"

    A merge sort tree é mais simples de escrever que a versão persistente, e responde também “quantos valores em $[x, y]$” (duas contagens). Para o $k$-ésimo menor ela precisa de uma busca binária no valor por fora, em $\bigO{\log^3 n}$; aí a persistente é melhor. Se as consultas puderem ser respondidas *offline*, ordenar consultas e valores e usar uma Fenwick ([Seção 5.4](fenwick.md)) costuma ser a solução mais rápida.

## Segment tree beats

**Problema.** Operações `chmin(l, r, x)` (fazer $a[i] \gets \min(a[i], x)$ para $l \le i \le r$) intercaladas com consultas de soma. A lazy propagation não funciona diretamente: para atualizar a soma de um nó, precisaríamos saber quantos elementos dele são maiores que $x$.

!!! ideia "Ideia principal"

    Cada nó guarda o máximo $\mathit{mx}_1$, o segundo maior valor *distinto* $\mathit{mx}_2$ e quantas vezes o máximo aparece. Se $\mathit{mx}_2 < x < \mathit{mx}_1$, o `chmin` só altera as cópias do máximo, e a soma diminui $(\mathit{mx}_1 - x) \cdot \mathit{cnt}$: o nó é atualizado inteiro, como na lazy. Se $x \le \mathit{mx}_2$, continuamos descendo.

A marca pendente de um nó é o próprio $\mathit{mx}_1$: ao descer, cada filho cujo máximo é maior que o do pai recebe um `chmin` com o máximo do pai. Descer quando $x \le \mathit{mx}_2$ parece caro, mas cada descida dessas diminui o número de valores distintos no nó; uma análise amortizada (com o número total de valores distintos nos nós como potencial) mostra que o custo total é $\bigO{(n + q)\log n}$. Essa técnica, chamada de *segment tree beats*, foi apresentada por Ji Ruyi e generaliza-se para outras operações (com somas em intervalo, por exemplo, a análise dá $\bigO{\log^2 n}$ amortizado).

<a id="cod-segtree-beats" class="ancora"></a>

```cpp title="Código 5.24 · Segment tree beats (chmin, soma e máximo)"
--8<-- "05-estruturas-de-dados/segtree-beats.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ amortizado por operação}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    A mesma ideia (“desça só enquanto a operação não puder ser aplicada ao nó inteiro”) resolve operações como $a[i] \gets a[i] \bmod x$ ou $a[i] \gets \floor{\sqrt{a[i]}}$ em intervalos: guarde o máximo e pare de descer quando ele for menor que $x$ (ou $\le 1$). Cada elemento só pode ser reduzido $\bigO{\log a[i]}$ vezes.

<!-- apostila:fim -->

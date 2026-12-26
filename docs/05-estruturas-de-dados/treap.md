# Treap

<!-- apostila:inicio -->

Uma **árvore binária de busca** (ABB) guarda chaves de forma que, em cada nó, as chaves da subárvore esquerda são menores e as da direita são maiores. Buscas, inserções e remoções custam a altura da árvore, que pode chegar a $n$ se as chaves chegarem em ordem. O `set` da STL é uma ABB balanceada (rubro-negra), mas não permite consultas como “qual a $k$-ésima menor chave?” (para isso há o `ordered_set`, [Seção 2.8](../02-cpp-e-stl/pbds.md)) nem operações em sequências, como inverter ou recortar um trecho. A **treap** é uma ABB balanceada curta o bastante para ser escrita na prova e fácil de adaptar.

!!! ideia "Ideia principal"

    Cada nó recebe, além da chave, uma *prioridade* aleatória. A árvore é uma ABB nas chaves e um *heap* nas prioridades (o pai tem prioridade maior que os filhos). Para um conjunto de pares (chave, prioridade) há uma única árvore assim: a mesma que inserir as chaves em ordem decrescente de prioridade numa ABB comum. Como essa ordem é aleatória, a altura é $\bigO{\log n}$ esperada.

**Split e merge.** Todas as operações são feitas com duas funções recursivas:

-   `split(u, x)` separa a árvore $u$ em duas: as chaves $< x$ e as chaves $\ge x$. Se a chave da raiz é $< x$, a raiz e sua subárvore esquerda ficam na primeira parte, e separamos recursivamente a subárvore direita; o caso contrário é simétrico.

-   `merge(a, b)` junta duas árvores, supondo que todas as chaves de $a$ são menores que as de $b$. A raiz com maior prioridade vira a raiz do resultado, e a outra árvore é juntada recursivamente ao filho adequado.

Ambas descem um caminho da árvore, então custam $\bigO{\log n}$ esperado. Com elas, inserir $x$ é separar em $< x$ e $\ge x$ e juntar as três partes com o novo nó no meio; apagar é separar as cópias de $x$ (as chaves em $[x, x+1)$) e juntar o resto. Cada nó guarda o tamanho da sua subárvore, o que permite contar as chaves menores que $x$ e achar a $k$-ésima menor descendo pela árvore.

<a id="cod-treap" class="ancora"></a>

```cpp title="Código 5.27 · Treap (multiconjunto com k-ésimo e contagem)"
--8<-- "05-estruturas-de-dados/treap.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ esperado por operação}$

**Memória:** $\bigO{n}$

</div>

## Treap implícita

**Problema.** Manter uma sequência com operações como “recorte o trecho $a[l..r]$ e cole-o no fim” (Cut and Paste, CSES), “inverta $a[l..r]$” ou “some $v$ a $a[l..r]$”, além de inserções e remoções em qualquer posição, todas em $\bigO{\log n}$.

!!! ideia "Ideia principal"

    Use a *posição* do elemento como chave. Ela não é guardada (mudaria a cada inserção): é *implícita*, igual ao número de nós à esquerda do nó no percurso em ordem, que sai dos tamanhos das subárvores. `split(u, k)` separa os $k$ primeiros elementos do resto.

Para operar num trecho $[l, r]$, separamos a sequência em três partes (antes, trecho, depois), operamos na raiz do trecho e juntamos de novo. Operações em todo o trecho usam marcas preguiçosas, como na lazy propagation ([Seção 5.6](segtree-lazy.md)): para *inverter*, trocamos os filhos da raiz e marcamos que os filhos ainda precisam ser invertidos; a marca desce (`desce`) sempre que `split` ou `merge` passam pelo nó. Recortar e colar é só separar e juntar em outra ordem.

<a id="cod-treap-implicita" class="ancora"></a>

```cpp title="Código 5.28 · Treap implícita (inserir, apagar, inverter, somar)"
--8<-- "05-estruturas-de-dados/treap-implicita.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n} \text{ esperado por operação}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Cut and Paste, CSES"

    Para recortar $a[l..r]$ e colá-lo no fim: `split` em $(A, B)$ com os $l$ primeiros, `split` de $B$ em $(M, C)$ com $r - l + 1$ elementos, e `raiz = merge(A, merge(C, M))`.

!!! cuidado "Cuidado"

    -   Toda função que olha os filhos de um nó (`split`, `merge`, percursos) precisa chamar `desce` antes, e toda função que muda os filhos precisa chamar `atualiza` depois.

    -   A treap é rápida assintoticamente, mas tem constante alta (recursão, acessos aleatórios à memória). Para $n$ e $q$ até $2 \cdot 10^5$ ela costuma passar; se só houver consultas de ordem num conjunto, prefira o `ordered_set` ou uma Fenwick com compressão.

<!-- apostila:fim -->

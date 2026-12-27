# Palíndromos

<!-- apostila:inicio -->

**Problema.** Encontrar a maior substring palíndroma de $s$ (CSES *Longest Palindrome*) e, mais geralmente, para cada centro, o maior palíndromo centrado ali. Expandir a partir de cada centro custa $\bigO{n^2}$.

**Uma só paridade.** Palíndromos de tamanho par têm centro entre duas letras. Para tratar os dois casos juntos, intercalamos um separador: $t = \texttt{#}s_0\texttt{#}s_1\texttt{#}\cdots\texttt{#}$. Em $t$, todo palíndromo tem tamanho ímpar e centro numa posição.

!!! ideia "Ideia principal"

    Mantenha o palíndromo $[l, r]$ que termina mais à direita. Para um centro $i \le r$, o *espelho* $j = l + r - i$ já foi calculado, e o palíndromo em $i$ é pelo menos o de $j$ (limitado à borda $r$). Só então tente expandir.

Toda expansão que passa de $r$ empurra $r$ para a direita, e $r$ só cresce, então o total de comparações é $\bigO{n}$.

Com $d[i]$ = raio em $t$ (contando o centro), o palíndromo correspondente em $s$ tem $d[i] - 1$ letras e começa em $(i - d[i] + 1)/2$.

<a id="cod-manacher" class="ancora"></a>

```cpp title="Código 14.10 · Algoritmo de Manacher"
--8<-- "14-strings/manacher.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Com o vetor $d$, “$s[l..r]$ é palíndromo?” responde em $\bigO{1}$: olhe o raio no centro de $[l, r]$ em $t$ (posição $l + r + 1$) e confira se ele cobre o intervalo. Com hashing ([Seção 14.2](hashing.md)) da string e da reversa, o mesmo teste sai com atualizações (CSES *Palindrome Queries*, com uma Fenwick de hashes).

## Árvore de palíndromos

Manacher encontra os palíndromos por centro, mas não os palíndromos *distintos*: quantos são, quantas vezes cada um aparece, quantos terminam em cada posição. A **árvore de palíndromos** (*eertree*) guarda exatamente os palíndromos distintos de $s$.

!!! teorema "Teorema 14.9"

    Acrescentar uma letra ao fim de uma string cria no máximo um palíndromo distinto novo: o maior sufixo palíndromo da nova string. Logo $s$ tem no máximo $|s|$ palíndromos distintos não vazios.

??? prova "Demonstração"

    Se $P$ é o maior sufixo palíndromo e $Q$ é um sufixo palíndromo mais curto, então $Q$ é sufixo de $P$ e, por simetria, também prefixo de $P$: ele já aparecia antes, terminando numa posição anterior.

**Estrutura.** Cada nó é um palíndromo $P$, com aresta por $c$ para o palíndromo $cPc$ e um link para o maior sufixo palíndromo próprio de $P$. Há duas raízes: uma de tamanho $-1$ (de onde a aresta por $c$ leva ao palíndromo $c$, de tamanho 1) e uma de tamanho 0 (a string vazia). Ao acrescentar $s_i$, descemos pelos links a partir do maior sufixo palíndromo atual até achar um $P$ com $s_{i - |P| - 1} = s_i$; então $s_i P s_i$ é o novo maior sufixo palíndromo. Se ele ainda não existe, criamos o nó, e o seu link é encontrado da mesma forma, continuando a descida a partir do link de $P$. O total de passos é $\bigO{n}$ amortizado, pelo mesmo argumento do KMP: a profundidade do nó atual na árvore de links sobe no máximo 1 por letra.

<a id="cod-eertree" class="ancora"></a>

```cpp title="Código 14.11 · Árvore de palíndromos (eertree)"
--8<-- "14-strings/eertree.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n \cdot \Sigma}$

</div>

!!! dica "Dica"

    Contando quantas vezes cada nó é o maior sufixo palíndromo e somando ao longo dos links (dos nós mais novos para os mais antigos), obtemos o número de ocorrências de cada palíndromo distinto. A profundidade de um nó na árvore de links é o número de sufixos palíndromos que terminam naquela posição (All Palindromes, CSES).

<!-- apostila:fim -->

# Aho-Corasick

<!-- apostila:inicio -->

**Problema.** Dados $k$ padrões e um texto, quantas vezes cada padrão aparece no texto (CSES *Counting Patterns*)? Rodar o KMP para cada padrão custa $\bigO{k \cdot |\text{texto}|}$.

!!! ideia "Ideia principal"

    Generalize o autômato do KMP ([Seção 14.3](kmp.md)) para uma trie de padrões: lendo o texto, mantenha o nó da trie que corresponde ao *maior sufixo do texto lido que é prefixo de algum padrão*.

!!! definicao "Definição 14.5"

    O **link de sufixo** de um nó $v$ (que representa a string $w$) é o nó que representa o maior sufixo próprio de $w$ que também está na trie. É o análogo da função de prefixo.

Os links são calculados por BFS (nós mais rasos primeiro): o link do filho $u = v + c$ é a transição por $c$ a partir do link de $v$. Na mesma BFS, completamos o autômato: quando $v$ não tem filho pela letra $c$, a transição $go[v][c]$ copia $go[link(v)][c]$. Assim, cada letra do texto é processada com uma única consulta à tabela.

<figure class="figura" markdown="span" id="fig-aho">
![Trie dos padrões ar, arma, ma e mar; os nós destacados terminam um padrão. As setas tracejadas são os links de sufixo (os que faltam vão para a raiz): arma (4) aponta para ma (6), que aponta para a (1).](../assets/figuras/14-strings/aho.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 14.2.</strong> Trie dos padrões `ar`, `arma`, `ma` e `mar`; os nós destacados terminam um padrão. As setas tracejadas são os links de sufixo (os que faltam vão para a raiz): `arma` (4) aponta para `ma` (6), que aponta para `a` (1).</figcaption>
</figure>

**Contando ocorrências.** Se o estado atual é $v$, terminam nesta posição do texto todos os padrões que são sufixos de $v$: os que terminam em $v$, em $link(v)$, em $link(link(v))$…Os links formam uma árvore (com raiz no nó 0). Basta marcar quantas vezes cada estado foi visitado e somar as marcas de cada subárvore dessa árvore, percorrendo a ordem da BFS de trás para frente.

<a id="cod-aho-corasick" class="ancora"></a>

```cpp title="Código 14.7 · Aho-Corasick com contagem de ocorrências"
--8<-- "14-strings/aho-corasick.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{L \Sigma + |\text{texto}|}$

**Memória:** $\bigO{L \Sigma}$

</div>

!!! exemplo "Exemplo: DP sobre o autômato"

    Quantas strings de tamanho $n$ não contêm nenhum padrão proibido? Os estados do Aho-Corasick resumem tudo o que importa do que já foi escrito: faça $dp[i][v]$ = número de strings de tamanho $i$ que levam ao estado $v$, proibindo estados que são (ou têm pelo link) fim de padrão. Com $n$ grande, a transição é uma matriz e entra a exponenciação ([Seção 12.1](../12-matrizes-e-polinomios/matrizes.md)).

!!! cuidado "Cuidado"

    -   Percorrer a cadeia de links a cada posição do texto, para listar os padrões, pode custar $\bigO{|\text{texto}| \cdot k}$ (padrões `a`, `aa`, `aaa`, …). Some pela árvore de links, como no código.

    -   Padrões repetidos são inseridos no mesmo nó: o código guarda uma lista de identificadores por nó.

<!-- apostila:fim -->

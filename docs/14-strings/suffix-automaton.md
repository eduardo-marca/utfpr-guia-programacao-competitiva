# Autômato de sufixos

<!-- apostila:inicio -->

**Problema.** Responder perguntas sobre *todas* as substrings de $s$: quantas são distintas, quantas vezes cada padrão aparece, qual a maior substring comum com outra string. O suffix array responde várias delas; o **autômato de sufixos** responde todas com uma construção *online* (letra a letra) e percursos simples.

!!! definicao "Definição 14.7"

    O autômato de sufixos de $s$ é o menor autômato finito determinístico que aceita exatamente os sufixos de $s$. Cada caminho a partir do estado inicial soletra uma substring de $s$, e cada substring corresponde a exatamente um caminho.

**Estados.** Para uma substring $u$, seja $\mathrm{fim}(u)$ o conjunto de posições de $s$ em que $u$ termina. Substrings com o mesmo conjunto $\mathrm{fim}$ levam ao mesmo estado (o autômato não consegue distingui-las, nem precisa). Num estado, as substrings são sufixos umas das outras e têm todos os tamanhos de um intervalo $(\mathit{len}(\mathit{link}(v)), \mathit{len}(v)]$: $\mathit{len}(v)$ é o tamanho da maior, e o **link de sufixo** aponta para o estado do maior sufixo dela que tem um conjunto $\mathrm{fim}$ *maior*. Os links formam uma árvore enraizada no estado inicial.

!!! teorema "Teorema 14.8"

    Para $|s| = n \ge 2$, o autômato de sufixos tem no máximo $2n - 1$ estados; para $n \ge 3$, no máximo $3n - 4$ transições.

**Construção.** Ao acrescentar a letra $c$, criamos o estado *cur* da string inteira e percorremos, pelos links, os estados dos sufixos da string antiga (a partir do último): enquanto um estado $p$ não tem transição por $c$, ganha uma para *cur*. Se chegarmos ao início, o link de *cur* é o estado inicial. Senão, seja $q$ o destino de $p$ por $c$:

-   se $\mathit{len}(q) = \mathit{len}(p) + 1$, todas as strings de $q$ são sufixos da nova string, e $q$ é o link de *cur*;

-   senão, $q$ mistura strings que agora terminam na nova posição (as de tamanho $\le \mathit{len}(p) + 1$) com outras que não; criamos um *clone* de $q$ com $\mathit{len} = \mathit{len}(p) + 1$ e as mesmas transições, redirecionamos para ele as transições por $c$ que iam para $q$ ao longo dos links de $p$, e o clone vira o link de $q$ e de *cur*.

Uma análise amortizada mostra que o total de passos é $\bigO{n}$ (vezes o alfabeto, para copiar as transições num `array`).

<a id="cod-suffix-automaton" class="ancora"></a>

```cpp title="Código 14.9 · Autômato de sufixos com aplicações"
--8<-- "14-strings/suffix-automaton.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \cdot \Sigma}$

**Memória:** $\bigO{n \cdot \Sigma}$

</div>

**Aplicações.**

-   **Substrings distintas:** cada estado $v$ representa $\mathit{len}(v) - \mathit{len}(\mathit{link}(v))$ substrings, e cada substring está em um único estado: some isso para todos os estados (Distinct Substrings, CSES).

-   **Ocorrências de um padrão:** $|\mathrm{fim}(v)|$ é o número de ocorrências das strings de $v$. Cada estado criado como *cur* contribui uma posição final, que vale também para todos os estados acima dele na árvore de links; somando dos estados mais longos para os mais curtos, obtemos $|\mathrm{fim}|$ de todos. Depois, basta seguir o padrão pelas transições (Counting Patterns, CSES).

-   **Maior substring comum com $t$:** percorra $t$ no autômato de $s$ mantendo o estado e o tamanho casado; sem transição, suba pelos links (encurtando o trecho casado) até haver uma.

-   **$k$-ésima substring em ordem lexicográfica:** o número de caminhos que saem de cada estado (uma DP no DAG das transições, [Seção 7.4](../07-grafos/topologica.md)) permite descer escolhendo a letra certa, como na descida da trie (Substring Order I, CSES).

!!! cuidado "Cuidado"

    Com `array<int, 26>` por estado, $2n$ estados com $n = 10^6$ ocupam cerca de 200 MB: para alfabetos grandes ou $n$ grande, troque por `map<char, int>` (mais lento, $\bigO{n \log \Sigma}$).

<!-- apostila:fim -->

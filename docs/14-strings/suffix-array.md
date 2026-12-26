# Suffix array e LCP

<!-- apostila:inicio -->

**Problema.** Quantas substrings distintas tem uma string (CSES *Distinct Substrings*)? Qual a maior substring que aparece pelo menos duas vezes (CSES *Repeating Substring*)?

!!! definicao "Definição 14.6"

    O **suffix array** de $s$ é a lista das posições iniciais dos sufixos de $s$, em ordem lexicográfica. O **array LCP** guarda, para cada par de sufixos vizinhos nessa ordem, o tamanho do maior prefixo comum.

Para `banana`, os sufixos ordenados são `a`, `ana`, `anana`, `banana`, `na`, `nana`; o suffix array é $[5, 3, 1, 0, 4, 2]$ e o LCP é $[1, 3, 0, 0, 2]$.

**Construção por duplicação.** Ordenamos os sufixos pelos primeiros $1, 2, 4, \ldots$ caracteres. Depois da rodada $k$, cada posição tem uma *classe*: o posto do seu bloco de $k$ caracteres. O bloco de $2k$ caracteres que começa em $i$ é o par $(c[i], c[i + k])$, e ordenar pares de inteiros pequenos é rápido: a ordenação por contagem pela segunda coordenada já vem pronta da rodada anterior (basta deslocar o vetor em $k$), e uma ordenação estável pela primeira completa o serviço. São $\bigO{\log n}$ rodadas de $\bigO{n}$. Um caractere sentinela, menor que todos, no fim da string, faz a ordenação dos deslocamentos cíclicos coincidir com a dos sufixos.

**LCP (Kasai).** Calculamos o LCP de cada sufixo com o seguinte na ordem, visitando os sufixos por posição inicial ($0, 1, 2, \ldots$). Se o sufixo $i$ tem LCP $h$ com o seu vizinho, o sufixo $i + 1$ tem LCP pelo menos $h - 1$ com o seu (tire a primeira letra dos dois). Então $h$ diminui no máximo 1 por passo e o total de comparações é $\bigO{n}$.

<a id="cod-suffix-array" class="ancora"></a>

```cpp title="Código 14.7 · Suffix array, LCP (Kasai) e substrings distintas"
--8<-- "14-strings/suffix-array.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n}$

**Memória:** $\bigO{n}$

</div>

**Aplicações.**

-   **Substrings distintas:** toda substring é prefixo de um sufixo. O sufixo $sa[i]$ contribui com $n - sa[i]$ prefixos, dos quais os primeiros $lcp[i-1]$ já apareceram no sufixo anterior. O total é $\frac{n(n+1)}{2} - \sum lcp$.

-   **Maior substring repetida:** o maior valor do LCP.

-   **Busca de padrão:** as ocorrências de $p$ formam um intervalo contíguo do suffix array, encontrado por busca binária em $\bigO{|p| \log n}$.

-   **LCP de dois sufixos quaisquer:** o mínimo do array LCP entre suas posições no suffix array (RMQ com sparse table, [Seção 5.3](../05-estruturas-de-dados/sparse-table.md)).

-   **Maior substring comum de $s$ e $t$:** construa o suffix array de $s + \texttt{#} + t$ e procure o maior LCP entre vizinhos vindos de strings diferentes.

!!! cuidado "Cuidado"

    O código usa `'\0'` como sentinela: a string não pode conter esse caractere. Para vetores de inteiros, comprima os valores para $1..n$ e use 0 como sentinela.

<!-- apostila:fim -->

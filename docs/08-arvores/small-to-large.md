# Small to large (DSU em árvores)

<!-- apostila:inicio -->

**Problema.** Cada vértice tem uma cor. Para cada vértice, quantas cores distintas há na sua subárvore (CSES *Distinct Colors*)? Montar um `set` por vértice copiando os dos filhos custa $\bigO{n^2}$ numa árvore em forma de caminho.

!!! ideia "Ideia principal"

    Para juntar dois conjuntos, insira os elementos do *menor* no *maior*. O vértice herda o conjunto do maior filho sem copiar (com `swap`, em $\bigO{1}$) e só os menores são percorridos.

!!! teorema "Teorema 8.4"

    Com a mesclagem do menor no maior, cada elemento é movido no máximo $\log_2 n$ vezes.

??? prova "Demonstração"

    Quando um elemento é movido, ele estava no conjunto menor, então o conjunto que o contém passa a ter pelo menos o dobro do tamanho anterior. Como nenhum conjunto passa de $n$ elementos, isso acontece no máximo $\log_2 n$ vezes.

São $\bigO{n \log n}$ movimentos no total, cada um custando $\bigO{\log n}$ num `set` (ou $\bigO{1}$ esperado num `unordered_set` ou num vetor de contagens).

<a id="cod-small-to-large" class="ancora"></a>

```cpp title="Código 8.12 · Small to large: cores distintas por subárvore"
--8<-- "08-arvores/small-to-large.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log^2 n}$

**Memória:** $\bigO{n}$

</div>

!!! cuidado "Cuidado"

    -   A resposta de um vértice deve ser lida *antes* de seu conjunto ser mesclado no do pai (depois, ele fica vazio ou passa a ser o do pai).

    -   O `swap` de dois `set` é $\bigO{1}$; copiar (`s[p] = s[v]`) é linear e destrói a complexidade.

A mesma análise vale para `map` de frequências (“cor mais frequente da subárvore”, CF *Lomsat gelral*) e explica por que a união por tamanho no DSU ([Seção 5.2](../05-estruturas-de-dados/dsu.md)) dá árvores de altura $\bigO{\log n}$.

<!-- apostila:fim -->

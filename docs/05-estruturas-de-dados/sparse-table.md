# Sparse table

<!-- apostila:inicio -->

**Problema.** Dado um vetor *fixo*, responda muitas consultas “qual o mínimo de $a[l..r]$?” (**RMQ**, *range minimum query*). Prefixos não funcionam, pois o mínimo não tem operação inversa ([Seção 3.3](../03-tecnicas-fundamentais/prefixos.md)).

!!! ideia "Ideia principal"

    Pré-calcule o mínimo de todos os intervalos cujo tamanho é uma potência de 2. Qualquer intervalo $[l, r]$ é coberto por *dois* desses blocos, que podem se sobrepor: o que começa em $l$ e o que termina em $r$, ambos de tamanho $2^k$ com $k = \floor{\log_2(r - l + 1)}$.

Seja $t[k][i]$ o mínimo de $a[i .. i + 2^k - 1]$. Então $t[0][i] = a[i]$ e $t[k][i] = \min(t[k-1][i],\ t[k-1][i + 2^{k-1}])$: um bloco de tamanho $2^k$ é a união de dois blocos de tamanho $2^{k-1}$. A tabela tem $\bigO{n \log n}$ posições, cada uma calculada em $\bigO{1}$. A consulta usa dois blocos sobrepostos, o que não altera o mínimo: uma operação com $x \circ x = x$ é chamada **idempotente**.

<a id="cod-sparse-table" class="ancora"></a>

```cpp title="Código 5.6 · Sparse table para mínimo em intervalo"
--8<-- "05-estruturas-de-dados/sparse-table.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log n} \text{ de construção}, \bigO{1} \text{ por consulta}$

**Memória:** $\bigO{n \log n}$

</div>

!!! exemplo "Exemplo: Consulta $l = 2$, $r = 8$"

    O intervalo tem $7$ elementos; $k = \floor{\log_2 7} = 2$. Os blocos são $[2, 5]$ e $[5, 8]$, ambos de tamanho 4, que cobrem $[2, 8]$ (o elemento 5 aparece nos dois). A resposta é $\min(t[2][2], t[2][5])$.

!!! cuidado "Cuidado"

    A sparse table só serve para vetores *estáticos*: uma alteração pode invalidar $\bigO{n}$ posições da tabela. Para somas (que não são idempotentes), os dois blocos sobrepostos contariam elementos duas vezes; use prefixos ou, com atualizações, Fenwick e segment tree.

<!-- apostila:fim -->

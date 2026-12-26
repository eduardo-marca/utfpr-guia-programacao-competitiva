# Dois ponteiros

<!-- apostila:inicio -->

**Problema.** Dado um vetor *ordenado* e um valor $x$, existem dois elementos em posições diferentes com soma $x$? Testar todos os pares é $\bigO{n^2}$.

!!! ideia "Ideia principal"

    Mantenha um ponteiro $i$ no início e outro $j$ no fim. Se $a[i] + a[j] < x$, a soma precisa crescer: avance $i$. Se for maior, recue $j$. Cada passo descarta um elemento para sempre, então há no máximo $n$ passos.

**Correção.** Suponha que $a[i] + a[j] < x$. Como o vetor está ordenado, $a[i] + a[k] \le a[i] + a[j] < x$ para todo $k \le j$ ainda disponível, então $a[i]$ não faz parte de nenhum par válido e pode ser descartado. O caso simétrico descarta $a[j]$. Logo, se existe um par, o algoritmo o encontra.

A técnica de **dois ponteiros** (*two pointers*) aparece em duas formas. Na primeira, como acima, os ponteiros vêm das duas pontas em direção ao centro. Na segunda, os dois ponteiros andam na mesma direção, delimitando um intervalo $[l, r]$: para cada $r$, o menor $l$ válido nunca diminui quando $r$ aumenta. Isso acontece sempre que a propriedade é *monótona*: se $[l, r]$ é válido, todo intervalo dentro dele também é. Por exemplo, com valores não negativos, “soma $\le S$” é monótona: tirar elementos só diminui a soma.

<a id="cod-dois-ponteiros" class="ancora"></a>

```cpp title="Código 3.6 · Dois ponteiros: par com soma x, maior subvetor com soma ≤ S e 3SUM"
--8<-- "03-tecnicas-fundamentais/dois-ponteiros.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ (par e subvetor)}, \bigO{n^2} \text{ (3SUM)}$

**Memória:** $\bigO{1}$

</div>

**Complexidade.** Na função `maior_subvetor_soma_ate`, o laço `while` está dentro do `for`, mas $l$ só aumenta e nunca passa de $n$: no total, o `while` executa no máximo $n$ vezes. O custo é $\bigO{n}$ (análise amortizada).

**3SUM.** Para decidir se existem três elementos com soma $x$, fixamos o primeiro elemento $a[i]$ e procuramos, com dois ponteiros, um par com soma $x - a[i]$ no restante do vetor ordenado: $\bigO{n^2}$ no total, em vez de $\bigO{n^3}$.

!!! exemplo "Exemplo: Par com soma $x = 10$ em $a = [1, 3, 4, 6, 8, 11]$"

    $(i, j) = (0, 5)$: $1 + 11 = 12 > 10$, recua $j$. $(0, 4)$: $1 + 8 = 9 < 10$, avança $i$. $(1, 4)$: $3 + 8 = 11 > 10$, recua $j$. $(1, 3)$: $3 + 6 = 9 < 10$, avança $i$. $(2, 3)$: $4 + 6 = 10$. Encontrado.

!!! cuidado "Cuidado"

    A versão com o intervalo $[l, r]$ só funciona se a propriedade é monótona. Com valores negativos, “soma $\le S$” deixa de ser monótona (tirar um elemento negativo aumenta a soma) e a técnica falha; nesse caso, use prefixos ([Seção 3.3](prefixos.md)).

<!-- apostila:fim -->

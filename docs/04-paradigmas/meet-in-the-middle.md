# Meet in the middle

<!-- apostila:inicio -->

**Problema.** Dados $n \le 40$ inteiros e um valor $x$, quantos subconjuntos têm soma exatamente $x$? Testar os $2^{40} \approx 10^{12}$ subconjuntos é inviável.

!!! ideia "Ideia principal"

    Divida os elementos em duas metades de tamanho $n/2$. Liste as $2^{n/2}$ somas de subconjuntos de cada metade. Um subconjunto do vetor todo é a união de um subconjunto da esquerda com um da direita, então basta contar os pares de somas $(s_E, s_D)$ com $s_E + s_D = x$.

Com $n = 40$, cada metade tem $2^{20} \approx 10^6$ somas. Ordenadas as duas listas, os pares com soma $x$ são contados com dois ponteiros ([Seção 3.4](../03-tecnicas-fundamentais/dois-ponteiros.md)): como a lista da esquerda é crescente, o valor procurado $x - s_E$ na direita é decrescente, e um ponteiro que só recua basta. O **meet in the middle** troca $\bigO{2^n}$ por $\bigO{2^{n/2}}$, ao custo de $\bigO{2^{n/2}}$ de memória.

<a id="cod-meet-in-the-middle" class="ancora"></a>

```cpp title="Código 4.4 · Meet in the middle: subconjuntos com soma x"
--8<-- "04-paradigmas/meet-in-the-middle.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^{n/2} \cdot n}$

**Memória:** $\bigO{2^{n/2}}$

</div>

A geração das somas evita o `sort`: começando da lista $\{0\}$, cada novo elemento $a_i$ cria uma cópia da lista com $a_i$ somado a todos; como as duas listas já estão ordenadas, basta intercalá-las com `merge` em tempo linear. O custo total é $1 + 2 + 4 + \cdots + 2^{n/2} = \bigO{2^{n/2}}$ por metade.

!!! dica "Dica"

    A técnica funciona sempre que a solução se decompõe em duas metades independentes que podem ser combinadas de forma eficiente: somas, produtos, XOR (com um `map` ou `unordered_map` das somas de uma metade), caminhos em grafos com profundidade limitada, etc. Para “maior soma $\le x$”, em vez de igualdade, use busca binária na lista da direita para cada soma da esquerda.

<!-- apostila:fim -->

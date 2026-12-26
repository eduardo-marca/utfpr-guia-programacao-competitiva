# Contagem de árvores geradoras (Kirchhoff)

<!-- apostila:inicio -->

**Problema.** Quantas árvores geradoras tem um grafo? Por exemplo, de quantas formas podemos escolher estradas de uma rede de modo que todas as cidades fiquem ligadas sem nenhum ciclo (SPOJ *HIGH*)? Enumerar subconjuntos de arestas é exponencial.

!!! ideia "Ideia principal"

    A resposta é um determinante. Monte a **matriz laplaciana** do grafo, apague uma linha e a coluna correspondente e calcule o determinante com a eliminação gaussiana módulo primo ([Código 12.3](gauss.md#cod-gauss-mod)).

!!! definicao "Definição 12.1"

    A matriz laplaciana de um multigrafo não dirigido com $n$ vértices é $L = D - A$: $L_{ii}$ é o grau de $i$ (sem contar laços) e, para $i \ne j$, $L_{ij}$ é menos o número de arestas entre $i$ e $j$.

!!! teorema "Teorema 12.2 (Kirchhoff, da matriz-árvore)"

    O número de árvores geradoras de um multigrafo é igual ao determinante de $L$ sem a linha $i$ e a coluna $i$, para qualquer $i$.

??? prova "Ideia da prova"

    Oriente cada aresta de forma arbitrária e seja $B$ a matriz de incidência $n \times m$ (na coluna da aresta $u \to v$, $+1$ na linha $u$ e $-1$ na linha $v$). Então $L = B B^{\mathsf T}$. Apagando a linha $i$ de $B$ (matriz $B'$), a fórmula de Cauchy-Binet dá $\det(B' B'^{\mathsf T}) = \sum_S \det(B'_S)^2$, somando sobre os conjuntos $S$ de $n - 1$ arestas. Por indução nas folhas, $\det(B'_S) = \pm 1$ se $S$ forma uma árvore geradora e $0$ caso contrário (um ciclo dá colunas linearmente dependentes; um conjunto desconexo tem uma componente sem o vértice $i$, cujas linhas somam zero).

!!! exemplo "Exemplo: Ciclo com 4 vértices"

    No ciclo $0 - 1 - 2 - 3 - 0$, todo vértice tem grau 2. Apagando a linha e a coluna de 3,

    $$
    \det \begin{pmatrix} 2 & -1 & 0 \\ -1 & 2 & -1 \\ 0 & -1 & 2
    \end{pmatrix} = 2 \cdot 3 - (-1)(-2) = 4,
    $$

    e de fato há 4 árvores geradoras: basta retirar qualquer uma das quatro arestas. No grafo completo $K_n$, o mesmo cálculo dá a *fórmula de Cayley*, $n^{n-2}$ ([Seção 11.5](../11-combinatoria-e-probabilidade/sequencias.md)).

<a id="cod-kirchhoff" class="ancora"></a>

```cpp title="Código 12.4 · Teorema de Kirchhoff: árvores geradoras e arborescências"
--8<-- "12-matrizes-e-polinomios/kirchhoff.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^3}$

**Memória:** $\bigO{n^2}$

</div>

**Variações.**

-   **Pesos:** usando em $L$ a soma dos pesos em vez do número de arestas, o determinante é a soma, sobre as árvores geradoras, do *produto* dos pesos das suas arestas.

-   **Grafos dirigidos:** com $L_{vv}$ igual ao grau de *entrada* de $v$ e $L_{uv}$ igual a menos o número de arcos $u \to v$, apagar a linha e a coluna de $r$ conta as arborescências com raiz $r$, isto é, as árvores geradoras em que todo arco aponta para longe de $r$ (função `arborescencias`).

!!! cuidado "Cuidado"

    O número de árvores cresce muito rápido ($K_{12}$ já tem $12^{10} \approx 6 \cdot 10^{10}$). Se o problema pede o valor exato e ele cabe em 64 bits, calcule o determinante módulo dois primos de cerca de $10^9$ e combine com o teorema chinês do resto ([Seção 10.7](../10-teoria-dos-numeros/crt.md)), ou, para $n$ pequeno, use a eliminação em `long double` ([Código 12.2](gauss.md#cod-gauss)) e arredonde.

<!-- apostila:fim -->

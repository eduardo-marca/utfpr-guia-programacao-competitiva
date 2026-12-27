# Base XOR (eliminação em GF(2))

<!-- apostila:inicio -->

**Problema.** Dado um conjunto de números, qual o maior valor de XOR de um subconjunto? E quantos valores distintos podem ser obtidos como XOR de subconjuntos?

!!! ideia "Ideia principal"

    Veja cada número de $B$ bits como um vetor de $B$ coordenadas em $\{0, 1\}$, com o XOR como soma. Os XORs de subconjuntos são o *espaço gerado* pelos vetores, e uma eliminação gaussiana em GF(2) encontra uma base desse espaço.

A base guarda no máximo um vetor para cada posição de bit mais alto: $base[i]$ é um vetor cujo bit mais alto é $i$. Para inserir $x$, percorremos os bits de cima para baixo; se o bit $i$ está ligado e já existe $base[i]$, fazemos $x \gets x \oplus base[i]$ (eliminamos o bit $i$); se não existe, $x$ vira $base[i]$. Se $x$ chega a 0, ele já era gerado pelos anteriores.

-   Com uma base de tamanho $r$ (o *posto*), são exatamente $2^r$ valores de XOR distintos, e cada um é obtido por $2^{n - r}$ subconjuntos dos $n$ números.

-   O **máximo XOR**: começando de 0, para $i$ do maior para o menor, aplique $base[i]$ se isso aumentar o valor. Como $base[i]$ controla o bit $i$ sem afetar os mais altos que ele, a escolha gulosa é ótima.

-   $x$ é gerado se a redução de $x$ pela base chega a 0.

<a id="cod-base-xor" class="ancora"></a>

```cpp title="Código 12.6 · Base XOR (eliminação em GF(2))"
--8<-- "12-matrizes-e-polinomios/base-xor.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{B} \text{ por operação}$

**Memória:** $\bigO{B}$

</div>

!!! exemplo "Exemplo: Ciclos e XOR"

    Num grafo com pesos nas arestas, o XOR de um caminho de $u$ a $v$ é o XOR de um caminho fixo (por exemplo, o da árvore da DFS) combinado com XORs de ciclos. Inserindo na base o XOR de cada ciclo fundamental (uma aresta fora da árvore mais o caminho na árvore), o menor XOR de um caminho $1$–$n$ é o valor do caminho da árvore reduzido pela base de forma gulosa para *diminuir* (CF *Shortest Path Problem?*).

<!-- apostila:fim -->

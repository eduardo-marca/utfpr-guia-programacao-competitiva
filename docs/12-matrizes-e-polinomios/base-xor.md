# Base XOR (eliminação em GF(2))

<!-- animacao:base-xor antes:cod-base-xor -->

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

## Exemplos e detalhes

### A base depois de cada inserção

| Insere | Redução | `base[3]` | `base[2]` | `base[1]` | `base[0]` |
|---|---|---:|---:|---:|---:|
| 6 | 6 | – | 6 | – | – |
| 10 | 10 | 10 | 6 | – | – |
| 12 | $12 \oplus 10 \oplus 6 = 0$ | 10 | 6 | – | – |
| 13 | $13 \oplus 10 \oplus 6 = 1$ | 10 | 6 | – | 1 |

O 12 não entra porque $12 = 10 \oplus 6$. O 13 entra como 1: o que a base ganha é a parte de 13 que os outros não explicam.

### Responder com a base pronta

O posto é 3, então os XORs possíveis são $2^3 = 8$: 0, 1, 6, 7, 10, 11, 12 e 13. Os quatro números têm $2^4 = 16$ subconjuntos, e cada valor sai de $16 / 8 = 2$ deles.

| Pergunta | Conta | Resposta |
|---|---|---|
| 7 é possível? | $7 \oplus 6 = 1$, $1 \oplus 1 = 0$ | sim |
| 8 é possível? | $8 \oplus 10 = 2$, e `base[1]` está vazia | não |
| Qual é o maior? | $0 \to 10 \to 12 \to 13$ | 13 |

### Problema: o maior XOR com um número fixo

Dado $x$, qual é o maior $x \oplus y$, com $y$ um XOR de subconjunto? É o mesmo laço do máximo, começando de $x$ em vez de 0:

```cpp title="Maior XOR de x com um valor gerado pela base"
ll maximo_com(const BaseXor& b, ll x) {
    for (int i = BaseXor::B - 1; i >= 0; i--) x = max(x, x ^ b.base[i]);
    return x;
}
```

Trocando `max` por `min`, temos o menor XOR, usado no exemplo dos ciclos.

### Erros comuns

#### Escrever `1 << i` com `i` grande

Para bits a partir de 31, use `1LL << i`. O código evita o problema com `x >> i & 1`.

#### Esquecer o subconjunto vazio

O valor 0 conta como XOR do conjunto vazio. Se o problema exige um subconjunto não vazio, o 0 só é possível quando algum número não entrou na base.

#### Confundir com o par de maior XOR

Se só podem ser usados **dois** números, a base não serve. Use a [trie binária](../14-strings/trie.md).

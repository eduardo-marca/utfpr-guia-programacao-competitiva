# Constantes e otimizações de baixo nível

<!-- apostila:inicio -->

A complexidade assintótica decide quase tudo, mas não tudo: dois códigos $\bigO{n \log n}$ podem ter tempos que diferem por um fator 10. Na prova, só vale a pena mexer na constante quando a solução está *correta* e a complexidade é a esperada, mas o tempo está perto do limite (estime: cerca de $10^8$ a $10^9$ operações simples por segundo, [Seção 3.1](../03-tecnicas-fundamentais/complexidade.md)).

**Entrada e saída.** É o primeiro suspeito com entradas grandes. O template já desliga a sincronização com a `stdio` e desamarra o `cin` do `cout` ([Seção A.1](../a-ambiente-de-prova/template.md)); use `'\n'` em vez de `endl` (que força um flush a cada linha, exceto em interativos). Com milhões de números, uma leitura manual por blocos é várias vezes mais rápida.

<a id="cod-rapido" class="ancora"></a>

```cpp title="Código 16.14 · Leitura rápida de inteiros com fread"
--8<-- "16-topicos-adicionais/rapido.cpp"
```

**Memória e cache.** Um acesso à memória fora do cache custa dezenas de vezes mais que uma operação aritmética. Por isso:

-   percorra matrizes na ordem em que estão na memória (linha a linha em C++): em `for i, for j, a[i][j]`, nunca `a[j][i]`; na multiplicação de matrizes, a ordem `i, k, j` é muito mais rápida que `i, j, k`;

-   prefira vetores contíguos a estruturas com ponteiros (`vector` a `list`, vetores de adjacência a `set`, um vetor ordenado com busca binária a um `map` estático);

-   `vector<vector<int>>` com muitos vetores pequenos espalha os dados; com o grafo estático, a representação em vetor único (CSR: `inicio[v]` e `vizinhos[]`) é mais compacta;

-   use o menor tipo que cabe: `int` em vez de `long long` em vetores enormes dobra o que cabe no cache.

**Alocações.** Criar e destruir vetores dentro de laços (ou em cada chamada recursiva) custa caro. Declare-os fora e reutilize-os com `clear()` (que mantém a capacidade), ou use `reserve` quando o tamanho final for conhecido. Num problema com vários casos de teste, limpe só o que foi usado (os primeiros $n$ elementos), não o vetor inteiro do tamanho máximo.

**Estruturas da STL.** `unordered_map` tem constante alta e é vulnerável a entradas adversárias ([Seção 2.5](../02-cpp-e-stl/associativos.md)); quando as chaves são pequenas, um vetor indexado é muito mais rápido. `set` e `map` fazem uma alocação por elemento. A recursão profunda (DFS em $10^6$ vértices) pode estourar a pilha; as versões iterativas ([Código 7.5](../07-grafos/dfs.md#cod-dfs)) evitam isso.

**Pragmas.** As linhas abaixo, no topo do arquivo (antes dos `#include`), pedem ao compilador otimizações agressivas e instruções vetoriais:

```cpp title="Pragmas de otimização"
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")
```

Elas ajudam em laços simples sobre vetores (somas, mínimos, contagens), que o compilador transforma em operações sobre vários elementos de uma vez. Mas o `target` depende do processador do juiz: se ele não tiver AVX2, o programa termina com erro de instrução inválida (**RE**). Use só se souber que o juiz aceita, e teste antes.

!!! cuidado "Cuidado"

    Otimizar a constante raramente transforma uma complexidade errada em certa: $\bigO{n^2}$ com $n = 2 \cdot 10^5$ continua lento. Antes de micro-otimizar, confira se não há um $\log$ ou um fator a mais evitável.

<!-- apostila:fim -->

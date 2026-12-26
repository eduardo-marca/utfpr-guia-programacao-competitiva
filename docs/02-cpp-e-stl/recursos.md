# Recursos essenciais de C++ moderno

<!-- apostila:inicio -->

Os recursos abaixo, disponíveis a partir de C++11 e C++17, deixam o código mais curto e mais seguro.

-   `auto` deixa o compilador deduzir o tipo de uma variável a partir do valor inicial. Cuidado: `auto x = 5;` é `int`; para `long long`, escreva `5LL`.

-   O **for baseado em intervalo** percorre um contêiner: `for (int x : v)` trabalha com *cópias*, e `for (int& x : v)` com *referências*, permitindo alterar os elementos.

-   **structured bindings** desempacotam pares, tuplas e structs: `auto [a, b] = par;`. Muito usados para percorrer um `map`.

-   **lambdas** são funções definidas no meio do código, úteis como comparadores de ordenação. A lista entre colchetes diz o que a lambda captura do escopo externo: `[&]` captura tudo por referência. Uma lambda recursiva recebe a si mesma como parâmetro.

<a id="cod-recursos" class="ancora"></a>

```cpp title="Código 2.1 · Recursos de C++ moderno"
--8<-- "02-cpp-e-stl/recursos.cpp"
```

**Passagem por referência.** Passar um `vector` *por valor* para uma função copia o vetor inteiro a cada chamada: $\bigO{n}$ escondido, que transforma uma solução $\bigO{n}$ em $\bigO{n^2}$ se a função for chamada $n$ vezes. Passe contêineres por referência (`vector<int>& v`) ou por referência constante (`const vector<int>& v`) quando a função não altera o vetor, como em `soma` no [Código 2.1](#cod-recursos).

**Recursão e tamanho da pilha.** Cada chamada recursiva ocupa espaço na **pilha de execução**, que tem tamanho limitado (no Linux, 8 MB por padrão). Recursões com profundidade da ordem de $10^5$ costumam funcionar, mas uma DFS em um grafo em forma de caminho com $10^6$ vértices pode estourar a pilha e causar **RE**. Alguns juízes aumentam esse limite, outros não. Quando a profundidade pode ser muito grande, prefira versões iterativas (com uma pilha explícita) ou diminua o que cada chamada guarda.

!!! cuidado "Cuidado"

    Evite variáveis grandes declaradas *dentro* de funções recursivas (como um vetor local de $10^5$ elementos): elas são criadas a cada chamada. Vetores grandes devem ser globais ou alocados uma vez fora da recursão.

<!-- apostila:fim -->

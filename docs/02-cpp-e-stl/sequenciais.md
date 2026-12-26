# Contêineres sequenciais

<!-- apostila:inicio -->

Os contêineres sequenciais guardam elementos em ordem de posição.

| **Contêiner** | **Operações e complexidades** |
|---|---|
| `vector<T>` | acesso `v[i]` em $\bigO{1}$; `push_back` e `pop_back` em $\bigO{1}$ amortizado; `insert`/`erase` no meio em $\bigO{n}$ |
| `array<T, N>` | tamanho fixo em tempo de compilação; pode ser comparado com `<` e `==` e usado como chave de `map` |
| `deque<T>` | como `vector`, mas também insere e remove no início em $\bigO{1}$ (`push_front`, `pop_front`) |
| `string` | um `vector<char>` com operações de texto: `+=` (concatenação), `substr(i, k)` em $\bigO{k}$, `find` em $\bigO{n \cdot m}$ no pior caso |

<a id="cod-sequenciais" class="ancora"></a>

```cpp title="Código 2.4 · Contêineres sequenciais"
--8<-- "02-cpp-e-stl/sequenciais.cpp"
```

**Como o `push_back` é $\bigO{1}$.** O `vector` reserva mais memória do que usa. Quando a capacidade acaba, ele aloca um bloco com o dobro do tamanho e copia os elementos. Uma cópia custa $\bigO{n}$, mas acontece cada vez mais raramente: inserindo $n$ elementos, o total copiado é $1 + 2 + 4 + \cdots + n < 2n$, ou seja, $\bigO{1}$ por inserção em média (**custo amortizado**, [Seção 3.1](../03-tecnicas-fundamentais/complexidade.md)). Se o tamanho final é conhecido, `v.reserve(n)` evita as realocações.

!!! cuidado "Cuidado"

    -   Um `push_back` pode realocar o vetor e **invalidar** todos os iteradores, ponteiros e referências para os seus elementos. Não guarde `int& x = v[0]` e depois insira em `v`.

    -   `v.size()` é sem sinal: com `v` vazio, `v.size() - 1` é um número enorme. Use `sz(v)`.

    -   `vector<bool>` é uma especialização compactada (um bit por elemento), mais lenta e com comportamento estranho para referências. Para flags, `vector<char>` ou `bitset` costumam ser melhores.

    -   `s = s + c` copia a string inteira; use `s += c`, que é $\bigO{1}$ amortizado.

<!-- apostila:fim -->

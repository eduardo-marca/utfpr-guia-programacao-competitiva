# Entrada e saída eficientes

<!-- apostila:inicio -->

Por padrão, `cin` e `cout` são mais lentos que `scanf` e `printf`. Com entradas grandes (centenas de milhares de números), isso sozinho pode causar **TLE**. Duas linhas, já presentes no template, resolvem o problema:

```cpp
ios::sync_with_stdio(false);  // desliga a sincronização com stdio
cin.tie(nullptr);             // cin não esvazia o cout antes de cada leitura
```

-   `sync_with_stdio(false)` desliga a sincronização entre os fluxos do C++ e as funções de C. Depois disso, **não misture** `cin`/`cout` com `scanf`/`printf`.

-   `cin.tie(nullptr)` impede que cada leitura force a escrita do que está pendente no `cout`. Em problemas interativos isso precisa ser revisto ([Seção 16.1](../16-topicos-adicionais/interativos.md)).

**`endl` versus `' n'`.** `endl` quebra a linha *e* esvazia o buffer de saída (*flush*), uma operação cara. Imprimir $10^5$ linhas com `endl` pode ser várias vezes mais lento que com `'\n'`. Use sempre `'\n'`.

**Ler até o fim da entrada.** Alguns problemas não dizem quantos dados virão: é preciso ler até o fim do arquivo (EOF). A expressão `cin >> x` vale `false` quando a leitura falha, o que acontece no fim da entrada:

<a id="cod-soma-eof" class="ancora"></a>

```cpp title="Código 1.1 · Leitura até o fim da entrada"
--8<-- "01-introducao/soma-ate-eof.cpp"
```

**Ler linhas inteiras.** `cin >> s` lê uma *palavra* (para no primeiro espaço). Para ler a linha inteira, use `getline(cin, s)`. Cuidado ao combinar os dois: depois de `cin >> n`, o `'\n'` do fim da linha continua na entrada, e o próximo `getline` devolveria uma linha vazia. `cin >> ws` descarta esses espaços e quebras de linha. Para separar uma linha em palavras, use um `stringstream`:

<a id="cod-linhas" class="ancora"></a>

```cpp title="Código 1.2 · Leitura de linhas com espaços"
--8<-- "01-introducao/linhas.cpp"
```

**Números reais.** Para imprimir um número real com uma quantidade fixa de casas decimais, use `fixed` e `setprecision`, ou `printf("%.2f")`:

<a id="cod-precisao" class="ancora"></a>

```cpp title="Código 1.3 · Saída com casas decimais fixas"
--8<-- "01-introducao/precisao.cpp"
```

!!! cuidado "Cuidado"

    O arredondamento de um valor exatamente no meio, como $2{,}5$ com zero casas, segue a regra “para o par mais próximo” e imprime `2`, não `3`. Além disso, a maioria dos números reais não tem representação exata em ponto flutuante ([Seção 2.2](../02-cpp-e-stl/tipos.md)). Se o problema exige arredondamento específico, faça a conta com inteiros.

**Vários casos de teste.** Muitos problemas trazem vários casos na mesma entrada. Resolva cada caso numa função `solve()`: as variáveis do caso nascem limpas a cada chamada, o que evita o erro clássico de não reinicializar um vetor ou contador entre casos.

<a id="cod-casos" class="ancora"></a>

```cpp title="Código 1.4 · Padrão para vários casos de teste"
--8<-- "01-introducao/casos-de-teste.cpp"
```

<!-- apostila:fim -->

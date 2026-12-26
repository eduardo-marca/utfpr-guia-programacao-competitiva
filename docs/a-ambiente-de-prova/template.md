# Template

<!-- apostila:inicio -->

Todas as implementações deste guia assumem o *template* abaixo. Os arquivos de código de cada capítulo **não** repetem essas linhas: para usar um código do guia, copie-o para dentro de um arquivo que já comece com o template.

<a id="cod-template" class="ancora"></a>

```cpp title="Código A.1 · Template base para competições"
--8<-- "A-ambiente-de-prova/template.cpp"
```

Linha a linha:

-   `#include <bits/stdc++.h>` inclui de uma vez toda a biblioteca padrão. É um cabeçalho específico do GCC (o compilador usado na Maratona); não é C++ padrão, mas economiza tempo e evita erros de **CE** por esquecer um `#include`.

-   `using namespace std;` permite escrever `vector` em vez de `std::vector`. Em código de competição isso é aceitável; evite apenas dar a variáveis nomes que coincidam com funções da biblioteca (como `count`, `max` ou `y1`).

-   As linhas `using` criam apelidos curtos para tipos usados o tempo todo: `ll` (inteiro de 64 bits), `ld` (`long double`), `pii` (par de inteiros), `vi` (vetor de inteiros) etc.

-   `all(x)` expande para `x.begin(), x.end()`, o par de iteradores que quase todo algoritmo da STL recebe: `sort(all(v))`. `sz(x)` devolve o tamanho como `int`, o que evita avisos e erros com o tipo sem sinal de `size()` (por exemplo, `v.size() - 1` é um número enorme quando `v` está vazio).

-   As duas primeiras linhas do `main` deixam `cin` e `cout` tão rápidos quanto `scanf` e `printf`. A explicação está na [Seção 1.6](../01-introducao/io-rapido.md).

!!! dica "problemas com vários casos de teste"

    Muitos problemas começam com o número $t$ de casos de teste. Escreva a solução de um caso numa função `solve()` e chame-a $t$ vezes: `int t; cin >> t; while (t--) solve();`. Isso evita esquecer de reinicializar variáveis, pois tudo o que pertence a um caso fica local à função.

!!! cuidado "Cuidado"

    Ao usar o template com entrada e saída rápidas, **não misture** `cin`/`cout` com `scanf`/`printf` no mesmo programa: com a sincronização desligada, a ordem da saída pode ficar trocada.

<!-- apostila:fim -->

# Compilação e execução

<!-- apostila:inicio -->

O comando básico para compilar uma solução `A.cpp` e rodá-la com a entrada de um arquivo é:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Wshadow A.cpp -o A
./A < A1.in
```

-   `-std=c++17` fixa o padrão da linguagem usado no guia;

-   `-O2` liga as otimizações, como nos juízes: sem ela o programa pode ficar várias vezes mais lento;

-   `-Wall -Wextra -Wshadow` ligam avisos que apontam erros comuns: variável não inicializada, comparação entre inteiros com e sem sinal, variável local que esconde outra de mesmo nome…Leia os avisos: muitos **WA** são avisos ignorados.

Quando o programa trava ou dá resposta errada sem motivo aparente, compile em **modo de depuração**:

```bash
g++ -std=c++17 -g -Wall -Wextra -Wshadow -fsanitize=address,undefined -D_GLIBCXX_DEBUG A.cpp -o A
```

A opção `-fsanitize=address,\allowbreak undefined` faz o programa parar com uma mensagem clara (incluindo a linha do código) em acessos fora do vetor, uso de memória já liberada e *overflow* de inteiros com sinal. `-D_GLIBCXX_DEBUG` faz a STL verificar índices de `vector`, iteradores inválidos e comparadores mal definidos. O programa fica bem mais lento, então use esse modo só para depurar.

Para não digitar tudo isso a cada problema, o script abaixo compila a solução e roda todos os exemplos salvos como `A1.in`, `A2.in`, …, comparando a saída com `A1.out`, `A2.out`, …(ignorando diferenças de espaços). Ele também acusa erro de execução e tempo esgotado (5 segundos).

<a id="cod-testar-sh" class="ancora"></a>

```bash title="Código A.2 · Compila e confere os exemplos de um problema"
--8<-- "A-ambiente-de-prova/testar.sh"
```

```bash
chmod +x testar.sh      # só uma vez
./testar.sh A           # compila A.cpp e roda A1.in, A2.in, ...
DEBUG=1 ./testar.sh A   # o mesmo, em modo de depuração
```

!!! dica "Dica"

    Copie os exemplos do enunciado para arquivos assim que começar um problema. Rodar todos os exemplos com um comando, antes de cada submissão, evita muitos **WA** bobos e penalidades.

<!-- apostila:fim -->

# Depuração e testes

<!-- apostila:inicio -->

Antes de enviar uma solução, e principalmente depois de um **WA**, teste o programa além dos exemplos do enunciado. Os exemplos quase nunca cobrem os casos difíceis.

**Casos de borda.** Confira sempre:

-   os **menores casos**: $n = 0$ ou $n = 1$, vetor vazio, string de um caractere;

-   os **maiores casos**: valores no limite (testa *overflow*) e $n$ máximo (testa o tempo; gere a entrada com um programa);

-   **valores especiais**: zero, negativos, todos os elementos iguais, vetor já ordenado ou em ordem decrescente;

-   **estruturas degeneradas**: grafo desconexo, árvore em forma de caminho (recursão profunda), pontos colineares em geometria;

-   **vários casos de teste**: variáveis globais reinicializadas entre um caso e outro?

**Imprimindo valores intermediários.** Mensagens de depuração devem ir para `cerr` (a saída de erro), que o juiz ignora; mesmo assim, é bom removê-las antes de enviar, pois imprimir muito deixa o programa lento. A macro abaixo faz isso automaticamente: ela só imprime quando o código é compilado com `-DLOCAL`; no juiz, as chamadas de `dbg` desaparecem.

<a id="cod-debug" class="ancora"></a>

```cpp title="Código 1.5 · Macro de depuração"
--8<-- "01-introducao/debug.cpp"
```

```bash
g++ -std=c++17 -DLOCAL A.cpp -o A   # com as mensagens de dbg
```

**Verificações automáticas.** `assert(condição)` interrompe o programa se a condição for falsa: use-o para conferir hipóteses (“este índice nunca é negativo”). Compilar em modo de depuração ([Seção A.2](../a-ambiente-de-prova/compilacao.md)) faz o compilador inserir verificações de acessos fora do vetor, *overflow* e outros erros que normalmente passariam despercebidos.

**Stress testing.** Quando nada disso encontra o erro, compare a solução com uma força bruta em milhares de entradas aleatórias pequenas: é o *stress testing*, descrito na [Seção A.4](../a-ambiente-de-prova/stress.md).

!!! cuidado "Cuidado"

    Os erros mais comuns em maratona, em ordem aproximada de frequência: *overflow* de `int`; vetor com tamanho insuficiente (o limite é $n$, mas o código acessa a posição $n$); variáveis não reinicializadas entre casos de teste; condição de parada errada em laços (`<` versus `<=`); e formato de saída diferente do pedido.

<!-- apostila:fim -->

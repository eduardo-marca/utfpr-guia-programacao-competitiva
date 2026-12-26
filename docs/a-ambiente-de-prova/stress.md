# Stress testing

<!-- apostila:inicio -->

Quando a solução passa nos exemplos mas recebe **WA**, o **stress testing** é a forma mais eficiente de achar o erro. A ideia é comparar a solução com uma *força bruta* (lenta, mas obviamente correta) em milhares de entradas pequenas e aleatórias, até encontrar uma entrada em que as duas respostas diferem. Como a entrada é pequena, fica fácil simular a solução à mão e achar o defeito.

São necessários três programas:

1.  **a solução** que está sendo testada;

2.  **a força bruta**, a implementação mais simples possível (testar todas as possibilidades), sem se preocupar com eficiência;

3.  **o gerador**, que recebe uma semente pela linha de comando e imprime uma entrada aleatória válida.

<a id="cod-gerador" class="ancora"></a>

```cpp title="Código A.4 · Gerador de testes aleatórios"
--8<-- "A-ambiente-de-prova/gerador.cpp"
```

O gerador usa `mt19937`, o gerador de números pseudoaleatórios recomendado em C++ ([Seção 16.3](../16-topicos-adicionais/aleatorizacao.md)), inicializado com a semente recebida. Assim, cada semente produz sempre o mesmo teste, e um caso que falhou pode ser reproduzido. O script a seguir compila os três programas e executa os testes até achar uma diferença.

<a id="cod-stress-sh" class="ancora"></a>

```bash title="Código A.5 · Stress testing: solução contra força bruta"
--8<-- "A-ambiente-de-prova/stress.sh"
```

```bash
./stress.sh A.cpp bruta.cpp gerador.cpp        # 1000 testes
./stress.sh A.cpp bruta.cpp gerador.cpp 50000  # mais testes
```

!!! dica "Dica"

    Gere testes **pequenos** ($n \le 10$, valores pequenos, incluindo negativos e zero quando permitidos). A maioria dos erros aparece em casos pequenos, e um contraexemplo com 5 números é muito mais fácil de analisar que um com mil. Se nada for encontrado, aumente os limites aos poucos.

!!! nota "Observação"

    Na prova, o stress testing compete com o tempo de computador do time. Ele compensa quando já houve um **WA** e a força bruta é curta de escrever, o que é comum: muitas vezes ela é só um laço triplo ou uma busca completa ([Seção 4.1](../04-paradigmas/busca-completa.md)).

<!-- apostila:fim -->

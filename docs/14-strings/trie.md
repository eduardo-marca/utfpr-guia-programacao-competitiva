# Trie

<!-- apostila:inicio -->

**Problema.** Guardar um dicionário de palavras e responder rapidamente “quantas palavras começam com $p$?” ou “$w$ está no dicionário?”.

!!! ideia "Ideia principal"

    Uma **trie** é uma árvore enraizada em que cada aresta tem uma letra e cada nó representa o prefixo lido da raiz até ele. Palavras com o mesmo prefixo compartilham o caminho.

Inserir ou buscar uma palavra de tamanho $L$ é descer $L$ arestas: $\bigO{L}$, independentemente do tamanho do dicionário. Em cada nó guardamos quantas palavras passam por ele (o número de palavras com aquele prefixo) e quantas terminam nele. Com alfabeto pequeno, os filhos ficam num vetor de tamanho fixo (`array<int, 26>`); com alfabeto grande, num `map`.

A trie é a base do Aho-Corasick (a seguir) e aparece em DPs sobre prefixos: em CSES *Word Combinations*, $dp[i]$ (formas de escrever o sufixo que começa em $i$) percorre a trie a partir da posição $i$, somando $dp[j]$ sempre que um nó termina uma palavra.

## Trie binária e XOR máximo

Inteiros escritos em binário, do bit mais alto ao mais baixo, também formam uma trie, com 2 filhos por nó. Para maximizar $x \oplus y$ com $y$ no conjunto, descemos tentando sempre o bit *oposto* ao de $x$: um bit 1 mais alto vale mais que todos os mais baixos juntos, então a escolha gulosa é ótima. Com contadores nos nós, remover também é fácil (CF *Vasiliy’s Multiset*).

<a id="cod-trie" class="ancora"></a>

```cpp title="Código 14.6 · Trie de strings e trie binária para XOR"
--8<-- "14-strings/trie.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{L} \text{ ou } \bigO{B} \text{ por operação}$

**Memória:** $\bigO{\text{total de caracteres} \cdot \Sigma}$

</div>

!!! exemplo "Exemplo: Maximum Xor Subarray, CSES"

    O XOR de $a[l..r]$ é $p_{r+1} \oplus p_l$, com $p$ o XOR de prefixo ([Seção 3.3](../03-tecnicas-fundamentais/prefixos.md)). Para cada $r$, a melhor escolha de $l$ é o `max_xor` de $p_{r+1}$ na trie com $p_0, \ldots, p_r$.

<!-- apostila:fim -->

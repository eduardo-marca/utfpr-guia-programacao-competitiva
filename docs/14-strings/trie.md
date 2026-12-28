# Trie

<!-- animacao:trie antes:"## Trie binária" -->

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

## Exemplos e detalhes

### Consultas na trie da animação

Depois de inserir `casa`, `caso`, `cama` e `co`, a trie tem 9 nós, contando a raiz, para 14 letras no total.

| Consulta | Caminho | Resposta |
|---|---|---|
| `com_prefixo("ca")` | c, a | 3 |
| `com_prefixo("cas")` | c, a, s | 2 |
| `conta("cas")` | c, a, s | 0: o caminho existe, mas nenhuma palavra termina ali |
| `conta("co")` | c, o | 1 |
| `com_prefixo("cb")` | c, e não há aresta b | 0 |

### Problema: menor prefixo que identifica cada palavra

Para cada palavra, qual é o menor prefixo que nenhuma outra tem? Desça a trie até o primeiro nó por onde passa uma palavra só:

```cpp title="Menor prefixo que identifica a palavra"
string prefixo_unico(const Trie& t, const string& s) {
    int v = 0;
    for (int i = 0; i < sz(s); i++) {
        v = t.nxt[v][s[i] - 'a'];
        if (t.passa[v] == 1) return s.substr(0, i + 1);
    }
    return "";                              // s é prefixo de outra palavra
}
```

Para `casa`, `caso`, `cama` e `co`, as respostas são `casa`, `caso`, `cam` e `co`.

### Erros comuns

#### Confundir "existe o caminho" com "existe a palavra"

O caminho de `cas` existe por causa de `casa`. Para saber se a palavra está no dicionário, olhe `fim`, e não só se o nó foi encontrado.

#### Não calcular a memória

Cada nó tem 26 inteiros, ou 104 bytes. Com $10^6$ letras no total, são até 104 MB só de filhos.

#### Guardar uma referência antes de criar um nó

Criar um nó pode mover o vetor inteiro na memória. Por isso o código guarda o índice novo antes de escrever em `nxt[v][c]`.

# Trie

<!-- animacao:trie antes:"## Trie binária" -->

<!-- apostila:inicio -->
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

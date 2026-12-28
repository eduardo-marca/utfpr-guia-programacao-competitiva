# Emparelhamento bipartido

<!-- animacao:kuhn antes:cod-kuhn -->

<!-- apostila:inicio -->

**Problema.** Há $n_L$ meninos e $n_R$ meninas, e uma lista de pares que aceitam dançar juntos. Quantos pares podem dançar ao mesmo tempo, sem ninguém em dois pares (CSES *School Dance*)?

!!! definicao "Definição 9.5"

    Num grafo, um **emparelhamento** é um conjunto de arestas sem vértices em comum. Num grafo **bipartido** (vértices divididos em esquerda e direita, arestas só entre os lados), o emparelhamento máximo é um fluxo máximo: $s$ liga-se a cada vértice da esquerda e cada vértice da direita a $t$, tudo com capacidade 1.

Dinic resolve isso em $\bigO{E \sqrt V}$, mas há algoritmos específicos, mais curtos e com constante menor. Ambos usam **caminhos aumentantes** *alternantes*: começam num vértice livre da esquerda, alternam arestas fora e dentro do emparelhamento e terminam num vértice livre da direita. Trocar o papel das arestas do caminho aumenta o emparelhamento em 1.

!!! teorema "Teorema 9.6 (Berge)"

    Um emparelhamento é máximo se e somente se não há caminho aumentante.

## Algoritmo de Kuhn

Para cada vértice $u$ da esquerda, uma DFS tenta emparelhá-lo: para cada vizinho $v$ ainda não visitado nesta busca, se $v$ está livre, ou se o par atual de $v$ consegue ser realocado (recursivamente), $u$ fica com $v$. São $n_L$ buscas de $\bigO{E}$.

<a id="cod-kuhn" class="ancora"></a>

```cpp title="Código 9.4 · Emparelhamento bipartido (Kuhn)"
--8<-- "09-fluxo-e-emparelhamento/kuhn.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{V E}$

**Memória:** $\bigO{V + E}$

</div>

## Hopcroft-Karp

É o Dinic especializado: em cada fase, uma BFS a partir de todos os livres da esquerda calcula as camadas, e DFSs encontram um conjunto maximal de caminhos aumentantes mínimos e disjuntos. São $\bigO{\sqrt V}$ fases, cada uma em $\bigO{E}$.

<a id="cod-hopcroft-karp" class="ancora"></a>

```cpp title="Código 9.5 · Emparelhamento bipartido (Hopcroft-Karp)"
--8<-- "09-fluxo-e-emparelhamento/hopcroft-karp.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{E \sqrt V}$

**Memória:** $\bigO{V + E}$

</div>

!!! dica "Dica"

    Kuhn costuma bastar para $V \le$ alguns milhares e é o mais rápido de digitar. Embaralhar a ordem dos vértices ou começar com um emparelhamento guloso deixa Kuhn bem mais rápido na prática. Para $V \approx 10^5$, use Hopcroft-Karp ou Dinic.

## Teorema de König, coberturas e conjuntos independentes

Uma **cobertura por vértices** é um conjunto de vértices que toca toda aresta. Cada aresta de um emparelhamento precisa de um vértice próprio na cobertura, então $|\text{cobertura}| \ge |\text{emparelhamento}|$ em qualquer grafo.

!!! teorema "Teorema 9.7 (König)"

    Num grafo bipartido, a cobertura mínima por vértices tem o mesmo tamanho que o emparelhamento máximo.

**Construção.** Depois do emparelhamento máximo, marque os vértices alcançáveis a partir dos livres da esquerda por caminhos alternantes (da esquerda para a direita por arestas livres, da direita para a esquerda pela aresta do emparelhamento). A cobertura é: esquerda *não* marcada $\cup$ direita marcada. Todo vértice da direita marcado está emparelhado (senão haveria caminho aumentante), e cada aresta do emparelhamento contribui com exatamente um vértice; toda aresta é coberta, pois uma aresta de um $u$ marcado leva a um $v$ marcado.

O complemento de uma cobertura é um **conjunto independente** (nenhuma aresta entre seus vértices). Logo, num bipartido, o conjunto independente máximo tem $V - |\text{emparelhamento máximo}|$ vértices.

## Teorema de Hall { #hall }

**Problema.** Há $n$ pessoas e vários presentes, e cada pessoa aceita alguns deles. Dá para agradar a todas, um presente para cada? O emparelhamento máximo responde a um caso dado. O teorema de Hall diz *por que* a resposta é não, e isso permite resolver sem emparelhamento problemas com muita estrutura.

Para um conjunto $S$ de vértices da esquerda, seja $N(S)$ o conjunto dos vértices da direita ligados a alguém de $S$.

!!! teorema "Teorema 9.8 (Hall)"

    Existe um emparelhamento que usa todos os vértices da esquerda se e somente se $\abs{N(S)} \ge \abs{S}$ para todo $S$. Em geral, o emparelhamento máximo deixa de fora exatamente $\max_S \big(\abs{S} - \abs{N(S)}\big)$ vértices da esquerda (o conjunto $S$ vazio conta, com valor $0$).

??? prova "Demonstração"

    Os vértices de $S$ só podem ser emparelhados com $N(S)$, então pelo menos $\abs{S} - \abs{N(S)}$ ficam de fora. Falta um $S$ que atinja a igualdade. Sejam $L$ a esquerda e $C$ uma cobertura mínima por vértices, que tem o tamanho do emparelhamento máximo (König). Tome $S = L \setminus C$. Toda aresta que sai de $S$ precisa ser coberta pelo outro lado, logo $N(S) \subseteq C$. Então $\abs{C} \ge (\abs{L} - \abs{S}) + \abs{N(S)}$, isto é, o número de vértices de fora, $\abs{L} - \abs{C}$, é no máximo $\abs{S} - \abs{N(S)}$.

<figure class="figura" markdown="span" id="fig-hall">
![Três pessoas só aceitam os presentes a e b. Com S = 1, 2, 3, |S| - |N(S)| = 3 - 2 = 1: alguém fica de fora, ainda que haja quatro presentes. O emparelhamento máximo tem 3 arestas.](../assets/figuras/09-fluxo-e-emparelhamento/hall.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 9.2.</strong> Três pessoas só aceitam os presentes $a$ e $b$. Com $S = \{1, 2, 3\}$, $\abs{S} - \abs{N(S)} = 3 - 2 = 1$: alguém fica de fora, ainda que haja quatro presentes. O emparelhamento máximo tem 3 arestas.</figcaption>
</figure>

**Como usar.** Há $2^n$ conjuntos $S$, mas a estrutura do problema costuma reduzir os que importam:

-   **Poucos tipos.** Se os presentes são de $T \le 20$ tipos, basta olhar conjuntos $M$ de *tipos*: as pessoas que só aceitam tipos de $M$ não podem ser mais que os presentes de $M$. A contagem para todos os $M$ é uma soma sobre subconjuntos ([Seção 6.9](../06-programacao-dinamica/sos.md)).

-   **Intervalos.** Se cada pessoa aceita um intervalo de posições, basta testar intervalos: para todo $[l, r]$, as pessoas com intervalo contido em $[l, r]$ são no máximo os presentes que estão lá.

-   **Grafos regulares.** Se todo vértice tem o mesmo grau $k \ge 1$, de $S$ saem $k \abs{S}$ arestas, e $N(S)$ recebe no máximo $k \abs{N(S)}$. Logo $\abs{N(S)} \ge \abs{S}$: sempre há emparelhamento perfeito, sem calcular nada.

<a id="cod-hall" class="ancora"></a>

```cpp title="Código 9.6 · Teorema de Hall: por máscaras e com poucos tipos"
--8<-- "09-fluxo-e-emparelhamento/hall.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^n}; \text{ com } T \text{ tipos, } \bigO{2^T T + \text{pessoas}}$

**Memória:** $\bigO{2^n} \text{ ou } \bigO{2^T}$

</div>

!!! exemplo "Exemplo: Escolha gulosa com teste de Hall"

    Queremos a menor sequência, em ordem lexicográfica, que dá a cada posição uma letra permitida, com quantidades fixas de cada letra (Codeforces *Allowed Letters*, 1009G). Para cada posição, experimente as letras da menor para a maior e fique com a primeira que ainda permite completar o resto. Cada teste “dá para completar?” é a condição de Hall com $T = 6$ tipos, só $2^6 = 64$ conjuntos. Refazer o emparelhamento a cada tentativa seria bem mais trabalhoso.

## Cobertura de DAG por caminhos

Num DAG, quantos caminhos *disjuntos em vértices* são necessários para cobrir todos os vértices? Crie um bipartido com uma cópia de saída $u_{out}$ e uma de entrada $v_{in}$ de cada vértice, e uma aresta $u_{out} \to v_{in}$ para cada aresta $u \to v$. Cada aresta emparelhada “cola” dois vértices num mesmo caminho e diminui em 1 o número de caminhos, então a resposta é $n - |\text{emparelhamento máximo}|$. Se os caminhos podem compartilhar vértices, faça antes o fecho transitivo ($u \to v$ sempre que $v$ é alcançável de $u$); pelo teorema de **Dilworth**, isso dá também a maior *anticadeia* (conjunto de vértices dois a dois incomparáveis) de uma ordem parcial.

<a id="cod-konig" class="ancora"></a>

```cpp title="Código 9.7 · Cobertura mínima por vértices (König) e cobertura de DAG por caminhos"
--8<-- "09-fluxo-e-emparelhamento/konig.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{E \sqrt V}$

**Memória:** $\bigO{V + E}$

</div>

<!-- apostila:fim -->

## Exemplos e detalhes

### As trocas da animação

As pessoas são 0, 1, 2 e 3, e os itens, `a`, `b`, `c` e `d`. A pessoa 0 aceita `a` e `b`; a 1, só `a`; a 2, `b`, `c` e `d`; a 3, só `c`.

| Pessoa | Caminho encontrado | Pares depois |
|---|---|---|
| 0 | 0 → a | 0a |
| 1 | 1 → a → 0 → b | 0b, 1a |
| 2 | 2 → c | 0b, 1a, 2c |
| 3 | 3 → c → 2 → d | 0b, 1a, 2d, 3c |

Um algoritmo guloso, que nunca troca, daria `a` para 0 e deixaria 1 sem nada.

### Problema: dominós num tabuleiro com buracos

Quantos dominós $1 \times 2$ cabem, sem sobreposição, nas casas livres? Pinte o tabuleiro como um de xadrez. Todo dominó cobre uma casa preta e uma branca vizinhas, então cada dominó é um par do emparelhamento entre as duas cores.

```text
..#
...
#..
```

Aqui há 3 casas livres com $i + j$ par e 4 com $i + j$ ímpar. A resposta é no máximo 3, e o emparelhamento chega lá.

```cpp title="Maior número de dominós nas casas livres"
int dominos(const vector<string>& g) {
    int n = sz(g), m = sz(g[0]);
    vector<vi> adj(n * m);                  // só as casas com i + j par têm lista
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (g[i][j] == '#' || (i + j) % 2) continue;
            for (auto [di, dj] : {pii{0, 1}, {1, 0}, {0, -1}, {-1, 0}}) {
                int a = i + di, b = j + dj;
                if (a >= 0 && a < n && b >= 0 && b < m && g[a][b] != '#')
                    adj[i * m + j].push_back(a * m + b);
            }
        }
    return Kuhn(n * m, n * m, adj).resolve();
}
```

### Como reconhecer

- Dois grupos, e cada elemento pode ser usado uma vez só: pessoas e tarefas, linhas e colunas.
- Uma grade em que cada peça cobre duas casas vizinhas.
- O problema pede o maior conjunto sem conflitos, e os conflitos só existem entre grupos diferentes: é o conjunto independente máximo.

### Erros comuns

#### Não limpar `vis` a cada pessoa

Cada busca começa com todos os itens não visitados. Mas dentro da mesma busca o `vis` não é desfeito: um item que falhou uma vez falharia de novo.

#### Usar num grafo que não é bipartido

Com um ciclo ímpar, os caminhos deste algoritmo não bastam. Confira a [bipartição](../07-grafos/dfs.md) antes.

---
title: "Expansion of the road network"
description: "Editorial em português de Expansion of the road network, da Primeira fase de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Expansion of the road network

<!-- editorial:sbc2025/e -->

## Enunciado resumido

Uma rede de estradas era uma árvore. Depois, cada par de cidades cujo caminho tinha exatamente uma cidade intermediária ganhou uma estrada direta. Dado o mapa atual, conexo, com $N$ cidades e $M$ estradas, imprima uma árvore que possa ter dado origem a ele, ou `*` se não houver. **Limites:** $3 \le N \le 10^5$ e $2 \le M \le 4 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    No mapa, dois vértices são vizinhos quando a distância entre eles na árvore é $1$ ou $2$. Se a distância é $3$, quantos vizinhos em comum eles têm no mapa? E se é $4$?

??? dica "Dica 2"

    Suponha que você já conhece um vértice $v$ e todos os vizinhos dele na árvore. Como descobrir os filhos de cada um desses vizinhos só com o mapa?

??? dica "Dica 3"

    Você não precisa provar que o mapa é válido antes de começar: monte a árvore supondo que ele é e confira no fim. Quanto custa conferir?

## Solução

Vamos chamar de *vizinhos* os vértices ligados no mapa, e dizer “vizinhos na árvore” quando for o caso. No mapa, são vizinhos os vértices a distância $1$ ou $2$ na árvore.

**Achar uma aresta.** Tome dois vértices $x$ e $y$ que não são vizinhos, mas têm vizinhos em comum. A distância entre eles na árvore é $3$ ou $4$:

-   se é $3$, o caminho é $x - a - b - y$, e os vizinhos em comum são exatamente $a$ e $b$;

-   se é $4$, o caminho é $x - a - b - c - y$, e só $b$ está a distância no máximo $2$ dos dois.

Então, se $x$ e $y$ têm **exatamente dois** vizinhos em comum, esses dois formam uma aresta da árvore.

**Por onde começar.** Escolha um $x$ que não seja vizinho de todos. Alguém está a distância pelo menos $3$ dele e, no caminho até lá, alguém está a distância $3$: o par existe. Para achá-lo, percorra os vizinhos dos vizinhos de $x$, contando quantas vezes cada um aparece. Se todos os vértices são vizinhos de todos, o mapa é completo, e uma estrela serve.

**Os vizinhos de $a$ na árvore.** Os vizinhos em comum de $a$ e $b$ são os outros vizinhos na árvore de um ou do outro. Eles formam dois grupos: dentro de um grupo todos são vizinhos entre si, e entre os grupos a distância é $3$. O grupo de $x$ é, portanto, o próprio $x$ mais os vizinhos dele nesse conjunto. Falta saber se ele se liga em $a$ ou em $b$, porque o mapa em volta é simétrico. Tentamos os dois casos.

**O resto da árvore.** Sabendo quem são $v$ e todos os vizinhos de $v$ na árvore, os filhos de um vizinho $u$ são os vértices que

-   são vizinhos de $u$ e de $v$ no mapa, e

-   não são $v$ nem vizinhos de $v$ na árvore.

Os netos de $u$ não entram, porque estão a distância $3$ de $v$. Agora $u$ também tem todos os vizinhos conhecidos, e o processo continua como uma BFS.

**Conferir.** Nada disso garante que o mapa é mesmo o quadrado de uma árvore, então o código verifica o resultado:

1.  todos os $N$ vértices foram alcançados;

2.  o quadrado da árvore tem $M$ arestas. São as $N - 1$ da árvore mais $\binom{g}{2}$ para cada vértice de grau $g$, porque cada par a distância $2$ tem um só vértice no meio;

3.  todas essas arestas estão no mapa.

Como as quantidades são iguais, a inclusão basta. A ordem importa: a segunda checagem garante que a terceira percorre $\bigO{M}$ pares.

**No menor caso.** No caminho $1 - 2 - 3 - 4$, o mapa tem todas as estradas, menos a de $1$ com $4$. Os vizinhos em comum de $1$ e $4$ são $2$ e $3$, a aresta do meio. Aqui as duas tentativas dão certo: o caminho $1 - 3 - 2 - 4$ tem o mesmo quadrado.

**Uma tentativa que falha.** Parece natural começar por uma folha, tomando o vértice com menos vizinhos no mapa. Mas uma folha é vizinha de todos os irmãos. Ligue por um caminho duas estrelas de muitas folhas: os vértices do meio do caminho têm só $4$ vizinhos, menos do que qualquer folha.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Expansion of the road network"
--8<-- "editoriais/sbc2025/e.cpp"
```

**No guia:** Seções [8.1](../../08-arvores/propriedades.md) e [7.2](../../07-grafos/bfs.md).

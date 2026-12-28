---
title: "Connecting the Conflicts"
description: "Editorial em português de Connecting the Conflicts, do Codeforces Round 1130 (Div. 2)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Connecting the Conflicts

<!-- editorial:cf2272/d -->

## Enunciado resumido

Um conjunto independente de uma árvore é um conjunto de vértices sem dois ligados por uma aresta. É dada uma floresta com $k$ árvores, e os vértices de cada árvore são numerados a partir de $1$. Acrescente $k - 1$ arestas que transformem a floresta em uma única árvore, de modo que o maior conjunto independente do resultado seja o maior possível.

Imprima as arestas, cada uma no formato $t_1\ v_1\ t_2\ v_2$: o vértice $v_1$ da árvore $t_1$ ligado ao vértice $v_2$ da árvore $t_2$. Qualquer resposta ótima é aceita.

**Limites:** até $10^4$ casos de teste; $k \ge 2$; a soma dos $k$ e a soma dos números de vértices são, cada uma, no máximo $2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Sejam $\alpha_1, \ldots, \alpha_k$ os tamanhos dos maiores conjuntos independentes de cada árvore. Qual é o melhor resultado imaginável? O que uma aresta nova pode estragar?

??? dica "Dica 2"

    Uma aresta nova é inofensiva se uma das pontas não foi escolhida. E se todas as arestas novas usarem a mesma ponta?

??? dica "Dica 3"

    Pense em uma folha e no vizinho dela. Qual dos dois vale mais a pena escolher?

## Solução

**O teto.** A parte de um conjunto independente que cai em cada árvore original é independente nela. Logo, o resultado nunca passa de $\alpha_1 + \cdots + \alpha_k$.

**Como não perder nada.** Fixe um conjunto máximo $S_i$ em cada árvore. A união deles continua independente enquanto nenhuma aresta nova ligar dois vértices escolhidos. Suponha que conhecemos *um* vértice $c$, de qualquer árvore, que ficou fora do conjunto dela. Ligamos $c$ a um vértice qualquer de cada uma das outras árvores. Toda aresta nova tem $c$ como ponta, então nenhuma estraga a união, e o teto é atingido.

**Onde achar $c$.** Tome uma árvore com pelo menos dois vértices, uma folha $f$ e o seu vizinho $c$. *Existe um conjunto máximo sem $c$.* De fato, se um conjunto máximo contém $c$, ele não contém $f$. Troque $c$ por $f$: o único vizinho de $f$ é $c$, que acabou de sair, então o conjunto continua independente e do mesmo tamanho.

**O caso que sobra.** Se todas as árvores têm um só vértice, não há arestas dadas, e o resultado é uma árvore qualquer com $k \ge 2$ vértices. Ela tem alguma aresta, então o conjunto tem no máximo $k - 1$ vértices. A estrela atinge esse valor, e o mesmo código serve, com qualquer vértice como centro.

Não é preciso calcular nenhum $\alpha_i$, nem montar listas de adjacência: bastam os graus. Uma aresta com uma ponta de grau $1$ revela a folha e o vizinho.

**Por que a ideia ingênua falha.** Ligar vértices quaisquer, como os primeiros de cada árvore, pode juntar dois vértices que fazem parte de todos os conjuntos máximos, e aí se perde uma unidade. O exemplo abaixo mostra isso.

!!! exemplo "Exemplo: segundo caso do exemplo oficial"

    A árvore 1 é um caminho $2 - 1 - 3$ e a árvore 2 tem um vértice só. Os tamanhos são $\alpha_1 = 2$ e $\alpha_2 = 1$, e o teto é $3$. O vértice $2$ da árvore 1 é folha, e o vizinho dele é $c = 1$. Na figura, os vértices cinza são os escolhidos, e a aresta tracejada é a nova.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/cf2272/d-1.svg){ .diagrama }
    </figure>

<div class="complexidade" markdown>

**Tempo:** $\bigO{k + \sum n_i}$

**Memória:** $\bigO{k + \max n_i}$

</div>

Aqui, $n_i$ é o número de vértices da árvore $i$.

## Código

```cpp title="Connecting the Conflicts"
--8<-- "editoriais/cf2272/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Escolher como centro a folha, e não o vizinho dela.

    -   Procurar o centro só na primeira árvore, que pode ter um único vértice. Qualquer árvore com aresta serve.

    -   Ligar a árvore do centro a ela mesma. São $k - 1$ arestas, uma para cada *outra* árvore.

    -   Parar de ler a entrada ao encontrar o centro. As árvores seguintes precisam ser lidas até o fim.

**No guia:** [Seção 6.7](../../06-programacao-dinamica/arvores.md) calcula o maior conjunto independente de uma árvore. Aqui a troca de $c$ por $f$ dispensa a DP. O argumento de troca é o mesmo dos gulosos ([Seção 4.4](../../04-paradigmas/gulosos.md)).

**Testes:** o exemplo oficial e 3000 florestas aleatórias com até 6 vértices contra todas as formas de completar a árvore, comparando o tamanho do conjunto. Sem envio ao juiz.

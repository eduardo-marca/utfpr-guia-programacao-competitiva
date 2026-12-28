---
title: "Frequency Query on Tree"
description: "Editorial em português de Frequency Query on Tree, do AtCoder Beginner Contest 477."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Frequency Query on Tree

<!-- editorial:abc477/g -->

## Enunciado resumido

É dada uma árvore de $N$ vértices, com um inteiro $x_i$ escrito em cada vértice $i$. Responda a $Q$ consultas $s, t, a, b$: quantos inteiros diferentes aparecem pelo menos $a$ e no máximo $b$ vezes nos vértices do caminho entre $s$ e $t$, contando as pontas?

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le Q \le 2 \cdot 10^5$; $1 \le x_i \le N$; $1 \le s < t \le N$; $1 \le a \le b \le N$. O tempo limite é de $3$ segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva primeiro num vetor, com trechos em vez de caminhos. Se você conhece as frequências de um trecho, quanto custa passar para o trecho com um elemento a mais ou a menos?

??? dica "Dica 2"

    Quando a frequência de um valor passa de $f$ para $f + 1$, para quais $k$ muda a quantidade de valores com frequência *pelo menos* $k$?

??? dica "Dica 3"

    Escreva cada vértice duas vezes numa lista, ao entrar nele e ao sair dele numa DFS. Num trecho dessa lista, quem aparece exatamente uma vez?

## Solução

**Passo 1: responder em tempo constante.** Suponha conhecido o conjunto de vértices do caminho. Mantemos $\mathit{freq}_y$, a frequência do valor $y$, e $P_k$, a quantidade de valores com frequência *pelo menos* $k$. A resposta da consulta é

$$
P_a - P_{b+1}.
$$

E $P$ é barato de manter. Se a frequência de $y$ sobe de $f$ para $f + 1$, o valor $y$ já contava em $P_1, \ldots, P_f$ e passa a contar também em $P_{f+1}$. Só essa posição muda. Na descida de $f$ para $f - 1$, só $P_f$ muda. Incluir ou retirar um vértice custa $\bigO{1}$.

**Passo 2: num vetor, o algoritmo de Mo.** Todas as consultas são conhecidas, então escolhemos a ordem. Num vetor de tamanho $n$, dividimos as posições em blocos de tamanho $n / \sqrt{Q}$. Ordenamos as consultas pelo bloco da ponta esquerda e, dentro do bloco, pela ponta direita. Passamos de uma consulta à seguinte movendo as pontas de um em um. A ponta esquerda anda no máximo da ordem de um bloco por consulta, e a direita, no máximo $n$ por bloco. O total é $\bigO{n \sqrt{Q}}$.

**Passo 3: do caminho para o trecho.** Fazemos uma DFS e anotamos cada vértice $v$ na entrada, na posição $\mathit{ent}_v$, e na saída, na posição $\mathit{sai}_v$. É uma lista de tamanho $2N$. Sejam $s$ e $t$ as pontas, com $\mathit{ent}_s < \mathit{ent}_t$, e $w$ o menor ancestral comum (LCA) delas.

-   *Se $w = s$*, usamos o trecho de $\mathit{ent}_s$ a $\mathit{ent}_t$. Os vértices do caminho foram abertos e ainda não foram fechados: aparecem uma vez. Um ramo que sai do caminho e já terminou foi aberto e fechado: aparece duas vezes.

-   *Se $w \ne s$*, usamos o trecho de $\mathit{sai}_s$ a $\mathit{ent}_t$. Os vértices de $s$ até logo abaixo de $w$ aparecem só na saída, e os que ficam abaixo de $w$ até $t$, só na entrada. Os ramos entre eles aparecem duas vezes. O próprio $w$ não aparece, e o incluímos à parte.

Portanto, o caminho é formado pelos vértices que aparecem *exatamente uma vez* no trecho, mais $w$ no segundo caso.

**Passo 4: juntar tudo.** Cada vértice tem um estado, ativo ou não. Quando uma ponta do trecho passa por uma posição da lista, para incluir ou para retirar, *invertemos* o estado do vértice que está nela. Quem aparece duas vezes é invertido duas vezes e volta a ficar inativo. Para responder, ligamos $w$ se for preciso, calculamos $P_a - P_{b+1}$ e desligamos $w$.

**Por que ideias mais simples falham.** Andar pelo caminho em cada consulta custa até $N$ passos, ou $4 \cdot 10^{10}$ no total. Outra tentativa é guardar quantos valores têm frequência *exatamente* $k$ e somar de $a$ a $b$. A atualização continua barata, mas a soma pode ter $N$ parcelas. Uma árvore de Fenwick sobre as frequências resolveria a soma, e poria um fator $\log N$ em cada movimento de ponta, que são da ordem de $10^8$. Contar “pelo menos $k$” evita os dois problemas.

!!! exemplo "Exemplo: um caminho com o LCA à parte"

    Nesta árvore, com raiz $1$, a DFS produz a lista à direita:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc477/g-1.svg){ .diagrama }
    </figure>

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc477/g-2.svg){ .diagrama }
    </figure>

    Para o caminho entre $4$ e $3$, o LCA é $1$, e o trecho vai de $\mathit{sai}_4 = 3$ a $\mathit{ent}_3 = 7$: são os vértices $4, 5, 5, 2, 3$. O $5$ aparece duas vezes e sai. Sobram $4$, $2$ e $3$ e, com o LCA, temos o caminho $4, 2, 1, 3$.

!!! exemplo "Exemplo: as frequências no primeiro exemplo do enunciado"

    A árvore é o caminho $1, 2, 3, 4, 5$, com os valores $1, 2, 3, 1, 2$. Na consulta $s = 1$, $t = 5$, os valores $1$ e $2$ têm frequência $2$, e o $3$ tem frequência $1$. Logo, $P_1 = 3$, $P_2 = 2$ e $P_3 = 0$. Com $a = 1$ e $b = 2$, a resposta é $P_1 - P_3 = 3$.

    Na consulta $s = 1$, $t = 4$, os valores são $1, 2, 3, 1$, com $P_1 = 3$, $P_2 = 1$ e $P_3 = P_4 = 0$. Com $a = 2$ e $b = 3$, a resposta é $P_2 - P_4 = 1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \sqrt{Q} + (N + Q) \log N}$

**Memória:** $\bigO{N \log N + Q}$

</div>

A memória $N \log N$ é da tabela usada para calcular o LCA.

## Código

```cpp title="Frequency Query on Tree"
--8<-- "editoriais/abc477/g.cpp"
```

O código não faz a DFS com recursão, porque a árvore pode ter $2 \cdot 10^5$ níveis. Ele calcula os tamanhos das subárvores e dá a cada filho um bloco de $2 \cdot \mathit{tam}$ posições dentro do bloco do pai. O resultado é a mesma lista que a DFS produziria.

!!! cuidado "Erros comuns"

    -   Esquecer o LCA no segundo caso ou incluí-lo também no primeiro, em que ele já está no trecho.

    -   Deixar o LCA ligado depois de responder. A consulta seguinte começaria com um vértice a mais.

    -   Reservar só $N + 1$ posições para $P$. Com $b = N$, a consulta lê $P_{N+1}$.

    -   Atualizar $P$ na posição errada: na subida, muda a posição da frequência *nova*; na descida, a da *antiga*.

**No guia:** [Seção 8.6](../../08-arvores/mo.md), com a versão que conta valores distintos. A base está na [Seção 5.9](../../05-estruturas-de-dados/sqrt.md) e na [Seção 8.3](../../08-arvores/lca.md).

**Testes:** os 2 exemplos oficiais, $20000$ árvores aleatórias com $N \le 12$ contra a contagem direta no caminho e 6 casos com $N = Q = 2 \cdot 10^5$ e resposta conhecida. Em outras 3 entradas desse tamanho, o tempo local ficou em até $1{,}0$ s. Sem envio ao juiz.

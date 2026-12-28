---
title: "Degree Harmony 2"
description: "Editorial em português de Degree Harmony 2, do AtCoder Beginner Contest 482."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Degree Harmony 2

<!-- editorial:abc482/g -->

## Enunciado resumido

É dado um grafo simples com $N$ vértices e $M$ arestas e um limite $A_i$ para cada vértice. Escolha o maior número possível de arestas de modo que, para todo $i$, no máximo $A_i$ das escolhidas toquem o vértice $i$. Há $T$ casos de teste.

**Limites:** $T \le 10$; $2 \le N \le 500$; $1 \le A_i \le N - 1$; $S = \sum A_i \le 500$. Somando todos os casos, $\sum S^3 \le 500^3$ e $\sum M \le 2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se todo $A_i$ vale $1$, que problema clássico é esse? O grafo não precisa ser bipartido.

??? dica "Dica 2"

    O tamanho do emparelhamento máximo de um grafo qualquer pode ser lido no posto de uma matriz com números aleatórios. Procure por *matriz de Tutte*.

??? dica "Dica 3"

    Com $A_i > 1$, divida o vértice $i$ em $A_i$ cópias. Qual é o problema de ligar todas as cópias de $u$ a todas as de $v$? Que tipo de bloco na matriz impede que a aresta seja usada duas vezes?

## Solução

**Passo 1: o caso $A_i = 1$.** Queremos um emparelhamento máximo num grafo geral. A *matriz de Tutte* $K$ tem uma linha e uma coluna por vértice. Para cada aresta $uv$, sorteamos um número $z$ e fazemos $K_{u,v} = z$ e $K_{v,u} = -z$; o resto é zero. Com probabilidade altíssima,

$$
\text{emparelhamento máximo} = \tfrac{1}{2}\,\text{posto}(K).
$$

A razão está no determinante. Para uma matriz antissimétrica como $K$, ele é o quadrado de um polinômio chamado *pfaffiano*: uma soma com um termo para cada forma de dividir as linhas em pares, e cada termo é, a menos do sinal, o produto das entradas dos pares. Um termo só é diferente de zero quando todos os pares são arestas, isto é, quando eles formam um emparelhamento perfeito. Além disso, o posto de uma matriz antissimétrica é o tamanho do maior conjunto $I$ de índices em que a submatriz de linhas $I$ e colunas $I$ tem determinante diferente de zero.

**Passo 2: copiar os vértices.** No caso geral, o vértice $u$ vira $A_u$ cópias, e a matriz fica $S \times S$. A aresta $uv$ agora ocupa um bloco inteiro, de $A_u$ linhas e $A_v$ colunas.

Preencher o bloco com números independentes dá uma resposta errada. A primeira cópia de $u$ poderia ficar com a primeira de $v$, e a segunda com a segunda, e a mesma aresta seria contada duas vezes.

**Passo 3: blocos de posto 1.** Para cada aresta, sorteamos um número $x_i$ para cada cópia de $u$ e um $y_j$ para cada cópia de $v$, e fazemos

$$
K_{u_i, v_j} = x_i \, y_j, \qquad K_{v_j, u_i} = -x_i \, y_j.
$$

Com isso, os usos repetidos se cancelam. Se um termo do pfaffiano usa a aresta $uv$ nos pares $(u_1, v_1)$ e $(u_2, v_2)$, existe outro com os pares $(u_1, v_2)$ e $(u_2, v_1)$ e o resto igual. Os produtos são iguais,

$$
(x_1 y_1)(x_2 y_2) = (x_1 y_2)(x_2 y_1),
$$

e os sinais são opostos, porque trocamos dois índices de lugar. Fazendo sempre a troca na primeira aresta repetida, com as suas duas primeiras cópias de $u$, todos os termos com repetição se cancelam em duplas.

**Passo 4: o que sobra é a resposta.**

-   *O posto não passa de duas vezes a resposta.* Se o pfaffiano de um conjunto $I$ não é zero, sobrou um termo sem repetição. Ele usa $\abs{I}/2$ arestas distintas e cada cópia no máximo uma vez, então toca $u$ em até $A_u$ arestas. É uma escolha válida.

-   *O posto chega lá.* Dada uma escolha válida com $R$ arestas, damos a cada aresta uma cópia própria em cada ponta. As $2R$ cópias usadas formam $I$. O termo correspondente é um produto de $x$ e $y$ que diz exatamente quais arestas e cópias foram usadas. Nenhum outro termo tem as mesmas variáveis, e ele não pode ser cancelado.

Logo, a resposta é $\text{posto}(K)/2$.

**E o azar?** Trabalhamos módulo o primo $p = 998244353$. O pfaffiano do último item é um polinômio não nulo de grau $2R \le 500$. Pelo lema de Schwartz–Zippel, valores aleatórios o anulam com probabilidade de no máximo $500/p$, cerca de $5 \cdot 10^{-7}$ por caso. E o erro só pode ser para menos.

**Custo.** A eliminação gaussiana leva $\bigO{S^3}$, o que explica o limite $\sum S^3 \le 500^3$. Como o grafo é simples, os blocos não se sobrepõem, e montar a matriz custa no máximo $\bigO{S^2 + M}$.

**Por que outras ideias falham.** Escolher arestas de forma gulosa não funciona nem com $A_i = 1$: num caminho de $4$ vértices, pegar a aresta do meio impede as outras duas. Fluxo máximo resolve o caso bipartido, mas aqui há ciclos ímpares. Num triângulo com $A_i = 1$, a relaxação por fluxo aceitaria meia unidade em cada aresta, com total $1{,}5$, e a resposta é $1$.

!!! exemplo "Exemplo: por que o bloco tem posto 1"

    Considere três vértices, uma única aresta entre $1$ e $2$ e $A = (2, 2, 1)$. A resposta é $1$. Com $x = (1, 2)$ e $y = (3, 5)$, a parte da matriz que envolve os vértices $1$ e $2$ é

    $$
    \begin{pmatrix}
    0 & 0 & 3 & 5 \\
    0 & 0 & 6 & 10 \\
    -3 & -6 & 0 & 0 \\
    -5 & -10 & 0 & 0
    \end{pmatrix}.
    $$

    A segunda linha é o dobro da primeira, e a quarta é $5/3$ da terceira. O posto é $2$, e a resposta é $2/2 = 1$. Se o $10$ fosse trocado por outro número, o posto seria $4$, e a aresta contaria duas vezes.

    No primeiro caso do exemplo oficial, $A = (2, 2, 1, 1)$ e $S = 6$. A resposta não passa de $6/2 = 3$, e as arestas $12$, $14$ e $23$ atingem esse valor: a matriz $6 \times 6$ tem posto completo.

<div class="complexidade" markdown>

**Tempo:** $\bigO{S^3 + M}$

**Memória:** $\bigO{S^2}$

</div>

## Código

```cpp title="Degree Harmony 2"
--8<-- "editoriais/abc482/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Sortear um número para cada célula do bloco. O exemplo acima mostra a aresta contada duas vezes.

    -   Sortear um único vetor por vértice e usá-lo em todas as arestas. O vértice inteiro passaria a valer por uma cópia só, como se $A_u = 1$.

    -   Esquecer o sinal negativo na parte de baixo da matriz. Sem ele, a teoria não vale.

    -   Imprimir o posto sem dividir por $2$.

    -   Usar um primo pequeno ou `double`. O primeiro aumenta a chance de erro, e o segundo não distingue bem um pivô nulo de um pequeno.

**No guia:** [Seção 12.2](../../12-matrizes-e-polinomios/gauss.md) (posto módulo um primo), [Seção 16.3](../../16-topicos-adicionais/aleatorizacao.md) e [Seção 9.5](../../09-fluxo-e-emparelhamento/emparelhamento.md), para o caso bipartido. A apostila não traz emparelhamento em grafos gerais nem a matriz de Tutte.

**Testes:** o exemplo oficial, 3000 grafos aleatórios com $N \le 7$ e até $12$ arestas contra todos os subconjuntos de arestas, 20 grafos bipartidos com $N = 120$ contra um fluxo máximo e quatro grafos completos com $S = 500$. Cada um dos completos levou menos de $0{,}1$ s na máquina de teste. Sem envio ao juiz.

# Jogos de soma zero e minimax

<!-- apostila:inicio -->

Até aqui, os jogos terminavam com um vencedor e um perdedor. Em jogos de **soma zero**, cada posição final tem um *valor* (o que o primeiro jogador ganha, que é o que o segundo perde), e cada jogador quer otimizar o seu.

## Minimax

O jogador MAX escolhe a jogada de maior valor; MIN, a de menor. Recursivamente,

$$
\text{valor}(p) = \begin{cases}
\text{resultado}(p) & \text{se } p \text{ é final},\\
\max_{p \to q} \text{valor}(q) & \text{se é a vez de MAX},\\
\min_{p \to q} \text{valor}(q) & \text{se é a vez de MIN}.
\end{cases}
$$

Com estados que se repetem, é uma DP ([Capítulo 6](../06-programacao-dinamica/index.md)): o jogo nas pontas ([Código 6.9](../06-programacao-dinamica/intervalos.md#cod-jogo-pontas)) é um minimax com memoização.

## Poda alfa-beta

Quando o espaço de estados é grande demais para memoizar, busca-se na árvore do jogo com **poda alfa-beta**. Mantemos o intervalo $[\alpha, \beta]$: $\alpha$ é o valor que MAX já garante por outro caminho e $\beta$, o que MIN já garante. Se, num nó de MAX, achamos uma jogada com valor $\ge \beta$, MIN nunca deixará o jogo chegar a esse nó, e os irmãos restantes podem ser ignorados (simétrico para MIN). O resultado na raiz é o mesmo do minimax; com boa ordem de jogadas (as melhores primeiro), o número de nós visitados cai de $b^d$ para cerca de $b^{d/2}$.

<a id="cod-minimax" class="ancora"></a>

```cpp title="Código 13.13 · Minimax com poda alfa-beta (jogo da velha)"
--8<-- "13-teoria-dos-jogos/minimax.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{b^d} \text{ no pior caso}$

**Memória:** $\bigO{d}$

</div>

## Jogos com ciclos: retroanálise

Num jogo em grafo com ciclos, a recursão não termina e o jogo pode durar para sempre (empate). A **retroanálise** resolve isso caminhando *para trás* a partir das posições finais, como uma BFS:

-   posições sem jogada são *derrotas*;

-   uma posição com uma jogada para uma derrota é *vitória*;

-   uma posição em que *todas* as jogadas levam a vitórias é *derrota*: guardamos quantas jogadas ainda não foram classificadas e, quando o contador chega a zero, ela vira derrota;

-   o que nunca é classificado é *empate*: de lá, nenhum dos jogadores consegue forçar o fim do jogo a seu favor.

Cada aresta é examinada uma vez: $\bigO{n + m}$. Quando os dois jogadores têm jogadas diferentes (por exemplo, perseguidor e fugitivo), o vértice do grafo é o par (posição, de quem é a vez), e a mesma ideia se aplica.

<a id="cod-retroanalise" class="ancora"></a>

```cpp title="Código 13.14 · Retroanálise: vitória, derrota ou empate em grafos com ciclos"
--8<-- "13-teoria-dos-jogos/retroanalise.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

!!! cuidado "Cuidado"

    Não use DFS com memoização para jogos com ciclos: um vértice “em processamento” não tem valor conhecido, e tratá-lo como derrota ou vitória dá respostas erradas. A retroanálise é a forma correta.

<!-- apostila:fim -->

## Exemplos e detalhes

### Minimax ou Grundy?

| Objetivo e regra | Técnica principal |
|---|---|
| Última jogada vence, movimentos idênticos | `P/N`, Grundy ou Sprague–Grundy |
| Última jogada perde | Análise misère específica |
| Pontos acumulados | Diferença de pontuação / minimax |
| Jogadores têm movimentos diferentes | Minimax ou DP por turno |
| Há sorte ou informação oculta | Probabilidade, expectativa ou outra modelagem |

!!! dica "Mude a perspectiva no turno"
    Definir o estado como "vantagem do jogador que vai jogar" torna a transição simétrica: cada escolha soma o ganho imediato e subtrai a vantagem que o adversário obterá depois.

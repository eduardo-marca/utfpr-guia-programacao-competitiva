---
title: "Game of CS"
description: "Editorial em português de Game of CS, do LightOJ."
problema: https://lightoj.com/problem/game-of-cs
---

# Game of CS

<!-- editorial:problema -->

## Enunciado resumido

Há uma árvore com raiz no vértice $0$. Cada aresta tem um peso $w$ e começa com $w$ unidades sem pintar. Na sua vez, o jogador pinta **uma unidade** de uma aresta. A aresta precisa ter unidade livre e ser alcançável a partir da raiz sem passar por arestas **totalmente pintadas**. Quem não consegue jogar perde. Emily começa. Quem vence?

**Limites:** $T \le 500$ casos, $2 \le n \le 1000$ e $1 \le w \le 10^9$. A página avisa que a entrada é grande. O PDF da página não mostra o tempo limite nem a memória, que ficam a conferir.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As cores não importam: os dois jogadores têm sempre as mesmas jogadas. Que ferramenta serve para jogos assim, formados por partes independentes?

??? dica "Dica 2"

    Comece com todos os pesos iguais a $1$. Pintar uma aresta corta tudo o que está abaixo dela. Se o que está abaixo vale $g$, quanto vale o ramo inteiro?

??? dica "Dica 3"

    Agora calcule à mão o valor de uma aresta de peso $2$, depois $3$, depois $4$. O que muda com a paridade?

## Solução

**Partes independentes.** Os ramos que saem da raiz não interferem uns nos outros. Pelo teorema de **Sprague-Grundy**, cada parte vale um número, o valor de Grundy, e o jogo inteiro vale o XOR deles. Quem joga vence se o total é diferente de zero. O valor de uma posição é o menor número natural que **não aparece** entre os valores das posições seguintes (o *mex*).

Seja $g(v)$ o valor de tudo o que está abaixo do vértice $v$. Uma folha vale $0$. Falta descobrir quanto vale um **ramo**: uma aresta de peso $w$ com um pedaço de valor $g$ pendurado nela.

**Peso 1.** Pintar a aresta corta o ramo e deixa valor $0$. Também se pode jogar no pedaço de baixo. É o jogo *Green Hackenbush*, e o ramo vale $g + 1$.

**Peso 2.** Pintar uma unidade deixa uma aresta de peso $1$, que vale $g + 1$. Jogar embaixo troca $g$ por outro valor. O ramo vale $g$. Intuição: se alguém pinta uma unidade, o outro pinta a segunda e corta o ramo, ou responde embaixo. Vamos provar com a tabela.

| Peso | Valor do ramo | Pintar uma unidade leva a |
|---|---|---|
| $1$ | $g + 1$ | $0$ |
| $2$ | $g$ | $g + 1$ |
| $3$ | $g \oplus 1$ | $g$ |
| $4$ | $g$ | $g \oplus 1$ |
| $5$ | $g \oplus 1$ | $g$ |

**Por que a tabela está certa.** Vale por indução. As jogadas embaixo levam o pedaço a todos os valores menores que $g$, talvez a alguns maiores, e nunca ao próprio $g$.

- **Peso par.** Os ramos seguintes valem $0, 1, \dots, g - 1$, talvez algo maior que $g$, e o valor da pintura ($g + 1$ ou $g \oplus 1$), que nunca é $g$. O primeiro número que falta é $g$.
- **Peso ímpar, a partir de 3.** A pintura leva a $g$. As jogadas embaixo levam a $g' \oplus 1$, com $g' \ne g$, e nunca a $g \oplus 1$. Todos os números menores que $g \oplus 1$ aparecem. Se $g$ é par, são $0$ a $g - 1$, vindos de baixo, e o próprio $g$, vindo da pintura. Se $g$ é ímpar, são $0$ a $g - 2$, vindos de baixo. O primeiro que falta é $g \oplus 1$.

Um peso enorme, então, vale o mesmo que um pequeno com a mesma paridade. Só o peso $1$ é especial, porque é o único em que uma pintura corta o ramo.

**O algoritmo.** Uma DFS calcula $g(v)$ das folhas para a raiz, com o XOR dos ramos de cada vértice.

!!! exemplo "Exemplo: uma árvore com pesos 1, 2 e 3"

    <figure class="figura" markdown="span">
    ![Árvore com raiz 0. Ramo da esquerda: arestas 0-1 de peso 3, 1-2 de peso 1 e 2-3 de peso 1. Ramo da direita: 0-4 de peso 2 e 4-5 de peso 1. O valor da raiz é 2.](../../assets/figuras/editoriais/problemas/lightoj-game-of-cs.svg){ .diagrama }
    </figure>

    | Vértice | Conta | $g$ |
    |---|---|---|
    | 3 e 5 | folhas | $0$ |
    | 2 | aresta de peso 1: $0 + 1$ | $1$ |
    | 1 | aresta de peso 1: $1 + 1$ | $2$ |
    | 4 | aresta de peso 1: $0 + 1$ | $1$ |
    | 0 | peso 3: $2 \oplus 1 = 3$; peso 2: $1$; $3 \oplus 1$ | $2$ |

    O total é $2$, e Emily vence. Uma jogada boa é pintar a aresta entre $1$ e $2$. O ramo da esquerda passa a valer $0 \oplus 1 = 1$, igual ao da direita, e o XOR fica $0$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

A complexidade é por caso de teste. A recursão chega a no máximo $1000$ níveis.

## Código

```cpp title="Game of CS"
--8<-- "editoriais/problemas/lightoj-game-of-cs.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $g + w$, como se cada unidade fosse uma aresta em sequência. Uma aresta de peso $2$ sem nada abaixo vale $0$, e não $2$.

    -   Olhar só a paridade e tratar o peso $1$ como os outros ímpares.

    -   Trocar $g \oplus 1$ por $g + 1$ nos pesos ímpares maiores que $1$. Os dois só coincidem quando $g$ é par.

    -   Achar que as cores fazem diferença. Elas só marcam quem pintou.

    -   Guardar o grafo de um caso para o outro sem limpar.

**No guia:** [Seção 13.5](../../13-teoria-dos-jogos/classicos.md#hackenbush) (Green Hackenbush) e [Seção 13.3](../../13-teoria-dos-jogos/sprague-grundy.md) (Sprague-Grundy).

**Testes:** os 4 casos oficiais, 500 árvores aleatórias de até 7 vértices com pesos de 1 a 4 contra a busca completa do jogo e uma entrada com 500 caminhos de 1000 vértices (0,06 s). A árvore do exemplo também foi conferida pela busca completa. Sem envio ao juiz.

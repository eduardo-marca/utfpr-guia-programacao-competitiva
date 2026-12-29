---
title: "Left Right"
description: "Editorial em português de Left Right, do LightOJ."
problema: https://lightoj.com/problem/left-right
---

# Left Right

<!-- editorial:problema -->

## Enunciado resumido

Em uma fila de casas numeradas a partir de $0$ há $k$ peças cinza e $k$ brancas, alternadas. A primeira, da esquerda para a direita, é cinza. Na sua vez, Alice move **uma** peça cinza para a **direita**, e Bob move **uma** peça branca para a **esquerda**. A peça anda quantas casas quiser, pelo menos uma, sem pular outra peça. Quem não consegue jogar perde. Alice começa. Quem vence?

**Limites:** $T \le 200$ casos, $1 \le k \le 100$ e posições entre $0$ e $10^9$, em ordem crescente. Sempre há pelo menos uma jogada possível. O PDF da página não mostra o tempo limite nem a memória, que ficam a conferir.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Forme pares: a primeira cinza com a primeira branca, a segunda cinza com a segunda branca, e assim por diante. Uma peça cinza pode andar até onde?

??? dica "Dica 2"

    O que cada jogada, de Alice ou de Bob, faz com a quantidade de casas livres dentro de um par?

??? dica "Dica 3"

    Troque cada par por uma pilha de pedras. Que jogo é esse?

## Solução

**Por que testar as jogadas falha.** Uma peça pode ter até $10^9$ casas para andar, e são até $200$ peças. A quantidade de posições é enorme.

**Olhar para os pares.** Como as cores se alternam e a primeira é cinza, cada peça cinza tem uma branca logo à direita. Junte as duas em um par.

- Alice move a cinza para a direita, em direção à branca do par. Ela pode ir no máximo até a casa ao lado da branca.
- Bob move a branca para a esquerda, em direção à cinza do par.

Nos dois casos, a única coisa que muda é a quantidade de **casas livres dentro do par**, que diminui. As casas entre um par e o seguinte não importam, porque nenhuma peça anda para lá.

**É o Nim.** Um par com $d$ casas livres é uma pilha com $d$ pedras. Uma jogada tira de $1$ a $d$ pedras de uma pilha, e os dois jogadores podem fazer exatamente as mesmas reduções, embora mexam em peças diferentes. Quem não tem mais jogada perde.

No Nim, quem começa vence quando o **XOR** das pilhas é diferente de zero. Então basta calcular o XOR de $\text{branca} - \text{cinza} - 1$ em todos os pares.

!!! exemplo "Exemplo: os dois casos oficiais"

    No primeiro caso, as posições são $0, 3, 7, 9$. Os pares são $(0, 3)$, com $2$ casas livres, e $(7, 9)$, com $1$. Como $2 \oplus 1 = 3$, Alice vence.

    <figure class="figura" markdown="span">
    ![Tabuleiro com peças em 0, 3, 7 e 9. Alice leva a peça cinza de 0 para 1, e os dois pares ficam com uma casa livre cada.](../../assets/figuras/editoriais/problemas/lightoj-left-right.svg){ .diagrama }
    </figure>

    Uma jogada boa é levar a cinza de $0$ para $1$. Os dois pares ficam com $1$ casa livre, e o XOR vira $0$. Essa é exatamente a posição do segundo caso, $1, 3, 7, 9$, em que quem joga perde. Por isso a resposta dele é `Bob`.

**A relação com o jogo de Northcott.** No jogo de Northcott, cada peça anda para os dois lados. Afastar uma peça aumenta a distância, mas o adversário pode desfazer isso se aproximando o mesmo tanto, e a resposta continua sendo o XOR das distâncias. Aqui as peças nem podem se afastar, e a conta é a mesma.

<div class="complexidade" markdown>

**Tempo:** $\bigO{k}$

**Memória:** $\bigO{1}$

</div>

A complexidade é por caso de teste.

## Código

```cpp title="Left Right"
--8<-- "editoriais/problemas/lightoj-left-right.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $\text{branca} - \text{cinza}$ sem tirar $1$. O que conta são as casas **livres**.

    -   Incluir as distâncias entre um par e o seguinte. Nenhuma peça anda para lá.

    -   Somar as distâncias em vez de fazer o XOR.

    -   Esquecer do `Case` com o número do caso.

**No guia:** [Seção 13.2](../../13-teoria-dos-jogos/nim.md) (Nim) e [Seção 13.4](../../13-teoria-dos-jogos/variacoes.md#poker-nim-e-o-jogo-de-northcott) (jogo de Northcott).

**Testes:** os 2 casos oficiais, todas as posições com 1 a 3 pares em um tabuleiro de 10 casas contra a busca completa do jogo e um caso com os limites máximos (menos de 0,1 s). Sem envio ao juiz.

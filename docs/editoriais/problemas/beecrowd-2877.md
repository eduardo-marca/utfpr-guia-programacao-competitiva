---
title: "Bolinhas de Gude"
description: "Editorial em português de Bolinhas de Gude, da primeira fase da Maratona SBC de 2018."
problema: https://judge.beecrowd.com/pt/problems/view/2877
---

# Bolinhas de Gude

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ bolinhas em um tabuleiro. Dois jogadores se alternam, e em cada jogada um deles escolhe uma bolinha, na posição $(l, c)$, e um inteiro $u > 0$, e a leva para $(l - u, c)$, $(l, c - u)$ ou $(l - u, c - u)$, sem sair do tabuleiro. Ganha quem levar **primeiro** uma bolinha para $(0, 0)$. Os dois jogam da melhor forma. Imprima `Y` se quem começa pode ganhar e `N` se não.

**Limites:** $1 \le N \le 1000$ e $1 \le l_i, c_i \le 100$. Tempo de 1 segundo e memória de 1024 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    De quais posições uma bolinha chega a $(0, 0)$ em uma só jogada? O que acontece com quem deixa uma bolinha numa delas?

??? dica "Dica 2"

    Ninguém quer jogar para essas posições. Apague-as do tabuleiro. Quando um jogador fica obrigado a usá-las?

??? dica "Dica 3"

    Sem elas, o jogo vira: perde quem não tem jogada. E as bolinhas são independentes. Que teorema combina jogos independentes?

## Solução

**Por que a ideia ingênua falha.** Analisar todas as configurações é impossível: com $1000$ bolinhas em $10^4$ casas, o número delas é gigantesco. Queremos estudar uma bolinha de cada vez. O problema é que o jogo acaba quando **uma** delas chega ao fim, e não quando acabam as jogadas. O teorema de Sprague-Grundy não vale direto nesse formato.

**As posições proibidas.** Uma bolinha em $(0, c)$, $(l, 0)$ ou $(d, d)$ chega a $(0, 0)$ em uma jogada. Quem deixa uma bolinha ali entrega a vitória. Daí:

- se alguma bolinha **já começa** na diagonal, quem começa ganha na hora: `Y`;
- senão, ninguém joga para uma posição proibida enquanto tiver outra opção.

**Um jogo normal.** Apague as posições proibidas. Se um jogador não tem nenhuma jogada nas que sobraram, terá de usar uma proibida e perde na jogada seguinte. Então o jogo ficou assim: **perde quem não consegue jogar**. Agora as bolinhas são jogos independentes somados, e Sprague-Grundy vale.

**Números de Grundy.** Para cada posição permitida, o número de Grundy é o `mex`, o menor inteiro não negativo que **não** aparece entre os números das posições alcançáveis e permitidas. As posições $(1, 2)$ e $(2, 1)$ só levam a proibidas, então valem $0$. Quem começa ganha exatamente quando o XOR dos números de todas as bolinhas é diferente de zero.

!!! exemplo "Exemplo: primeiro exemplo da prova, com bolinhas em (1, 3) e (2, 3)"

    <figure class="figura" markdown="span">
    ![Tabela dos números de Grundy para linhas e colunas de 0 a 6. A linha 0, a coluna 0 e a diagonal estão em cinza, como proibidas. As casas (1, 3), com valor 1, e (2, 3), com valor 2, estão em destaque.](../../assets/figuras/editoriais/problemas/beecrowd-2877.svg){ .diagrama }
    </figure>

    As casas cinza são as proibidas. As duas bolinhas valem $1$ e $2$, e $1 \oplus 2 = 3 \ne 0$: a resposta é `Y`.

    A jogada vencedora deixa o XOR em zero. Basta levar a de $(2, 3)$ para $(1, 3)$. Agora as duas estão na mesma casa, e tudo o que o adversário fizer com uma pode ser repetido com a outra.

    No segundo exemplo, só há uma bolinha em $(1, 2)$, que vale $0$: a resposta é `N`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M^3}$

**Memória:** $\bigO{M^2}$

</div>

$M = 100$ é a maior coordenada: são $M^2$ posições com até $3M$ jogadas cada.

## Código

```cpp title="Bolinhas de Gude"
--8<-- "editoriais/problemas/beecrowd-2877.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular os números de Grundy com $(0, 0)$ valendo $0$ e fazer o XOR. Isso resolve outro jogo, em que ganha quem faz a **última** jogada de todas.

    -   Dar um valor às posições proibidas no `mex`. Elas devem ser ignoradas.

    -   Esquecer o caso em que uma bolinha começa na diagonal. O XOR das outras não importa.

    -   Supor que o XOR nunca passa de $100$. Os números de Grundy podem ser maiores que a coordenada: na figura, $(5, 6)$ vale $7$.

**No guia:** [Seção 13.3](../../13-teoria-dos-jogos/sprague-grundy.md) (Sprague-Grundy), [Seção 13.5](../../13-teoria-dos-jogos/classicos.md#wythoff) (jogo de Wythoff, com as mesmas jogadas) e [Seção 13.2](../../13-teoria-dos-jogos/nim.md) (Nim e XOR).

**Testes:** os 2 exemplos oficiais e 1563 configurações contra a busca em todas as jogadas do jogo original: uma bolinha em tabuleiros até $9 \times 9$, duas até $6 \times 6$ e três até $4 \times 4$. Sem envio ao juiz.

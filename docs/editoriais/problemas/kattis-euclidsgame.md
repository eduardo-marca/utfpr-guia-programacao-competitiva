---
title: "Euclid's Game"
description: "Editorial em português de Euclid's Game, do Kattis (Waterloo, setembro de 2002)."
problema: https://open.kattis.com/problems/euclidsgame
---

# Euclid's Game

<!-- editorial:problema -->

## Enunciado resumido

Há dois números inteiros positivos. Na sua vez, o jogador tira do **maior** um múltiplo positivo do **menor**, sem deixar o resultado negativo. Quem faz um dos números chegar a **zero vence**. Stan começa, e os dois jogam da melhor forma. Para cada par, diga quem vence. A entrada termina com `0 0`.

**Limites:** os números são menores que $2^{31}$. A quantidade de pares não é informada. Tempo de 1 segundo e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Chame os números de $a \ge b$. Se $b$ divide $a$, o que o jogador da vez faz?

??? dica "Dica 2"

    Se $b < a < 2b$, quantas jogadas existem?

??? dica "Dica 3"

    Se $a > 2b$, compare duas jogadas: chegar a $(a \bmod b, b)$ ou parar um passo antes. O que o adversário pode fazer em cada uma?

## Solução

**Por que simular todas as jogadas falha.** Com $a = 2\,000\,000\,000$ e $b = 1$, há dois bilhões de jogadas possíveis logo no começo. Precisamos de uma regra.

Sejam $a \ge b$ os números. Há três casos.

**1. $b$ divide $a$.** O jogador da vez zera $a$ e vence.

**2. $b < a < 2b$.** Só dá para tirar $b$ uma vez. A jogada é **forçada** e leva ao par $(b, a - b)$. Quem joga vence se esse par é ruim para o adversário.

**3. $a > 2b$, sem divisão exata.** O jogador da vez **sempre vence**. Seja $r = a \bmod b$. Ele pode deixar o par $(r, b)$, ou parar um passo antes, em $(r + b, b)$. Neste último, o número maior é menor que $2b$, e o adversário é obrigado a jogar para $(r, b)$.

<figure class="figura" markdown="span">
![De 25 e 7 se chega a 18 e 7, a 11 e 7 ou a 4 e 7. De 11 e 7, a única jogada leva a 4 e 7.](../../assets/figuras/editoriais/problemas/kattis-euclidsgame.svg){ .diagrama }
</figure>

O par $(r, b)$ é bom ou ruim para quem o recebe:

- se é **ruim**, deixamos $(r, b)$ para o adversário;
- se é **bom**, deixamos $(r + b, b)$. O adversário é forçado a nos entregar $(r, b)$.

No exemplo da figura, $(4, 7)$ é bom para quem recebe, então Stan deixa $(11, 7)$. Mas, para dizer quem vence, nem precisamos saber qual dos dois acontece: em ambos, vencemos. Esse argumento se chama **roubo de estratégia**.

**O algoritmo.** Enquanto a jogada é forçada, faça-a e troque a vez. Quando aparecer o caso 1 ou o caso 3, quem está na vez vence.

!!! exemplo "Exemplo: $(15, 24)$"

    | Vez | Par | Caso | O que acontece |
    |---|---|---|---|
    | Stan | $(24, 15)$ | 2 | forçado: vai para $(15, 9)$ |
    | Ollie | $(15, 9)$ | 2 | forçado: vai para $(9, 6)$ |
    | Stan | $(9, 6)$ | 2 | forçado: vai para $(6, 3)$ |
    | Ollie | $(6, 3)$ | 1 | $3$ divide $6$: Ollie vence |

    Em $(34, 12)$, temos $34 > 24$, e Stan vence logo no começo.

**Por que é rápido.** No caso 2, $a - b$ é o resto da divisão de $a$ por $b$. O laço faz as mesmas contas do algoritmo de Euclides, com cerca de $45$ passos no pior caso para números menores que $2^{31}$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log \min(a, b)}$

**Memória:** $\bigO{1}$

</div>

A complexidade é por par.

## Código

```cpp title="Euclid's Game"
--8<-- "editoriais/problemas/kattis-euclidsgame.cpp"
```

!!! cuidado "Erros comuns"

    -   Simular o jogo tirando $b$ uma vez de cada vez, sem parar no caso 3. O programa daria a vez errada e poderia fazer bilhões de passos.

    -   Testar `a >= 2 * b` com `int`. O dobro pode passar de $2^{31}$. O código usa `long long` e a divisão.

    -   Esquecer de trocar os números quando o primeiro é o menor.

    -   Processar a linha `0 0`, que causa divisão por zero.

**No guia:** [Seção 13.5](../../13-teoria-dos-jogos/classicos.md#jogo-de-euclides) (jogo de Euclides) e [Seção 10.1](../../10-teoria-dos-numeros/divisibilidade.md) (algoritmo de Euclides).

**Testes:** o caso oficial, todos os 22 500 pares de $1$ a $150$ contra a busca completa do jogo e uma entrada com 200 000 pares de números de Fibonacci, os que dão mais passos (menos de 0,5 s). Sem envio ao juiz.

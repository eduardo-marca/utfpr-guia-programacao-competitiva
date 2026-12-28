---
title: "Glitchy Robot"
description: "Editorial em português de Glitchy Robot, do AtCoder Beginner Contest 483."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Glitchy Robot

<!-- editorial:abc483/d -->

## Enunciado resumido

Um robô começa na coordenada $0$ de uma reta e faz $N$ movimentos: no $i$-ésimo, ele se desloca $A_i$, para a direita se $A_i > 0$ e para a esquerda se $A_i < 0$. Antes de ligá-lo, podemos trocar o sinal de no máximo um elemento de $A$. O robô anda de forma contínua e passa por todas as coordenadas inteiras do caminho, incluindo as pontas de cada movimento. Calcule o maior número possível de coordenadas inteiras visitadas pelo menos uma vez.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $1 \le \abs{A_i} \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O robô não pula coordenadas. O que basta saber sobre o caminho para contar as coordenadas visitadas?

??? dica "Dica 2"

    Escreva as posições como somas de prefixo. Se o sinal de $A_i$ muda, o que acontece com as posições antes dele? E com as posições depois?

??? dica "Dica 3"

    Para testar cada $i$ em tempo constante, de quais mínimos e máximos você precisa?

## Solução

**Só os extremos importam.** O caminho é contínuo, então o robô passa por todos os inteiros entre a menor posição $m$ e a maior posição $M$ que alcança. São $M - m + 1$ coordenadas. Além disso, os extremos sempre ocorrem no início ou no fim de algum movimento. Basta olhar as posições $P_0 = 0$ e $P_i = A_1 + \cdots + A_i$.

**Inverter desloca o sufixo em bloco.** Trocar $A_i$ por $-A_i$ não muda $P_0, \ldots, P_{i-1}$. Cada posição a partir de $P_i$ contém a parcela $A_i$, que vira $-A_i$. Logo, todas elas diminuem exatamente $2A_i$:

$$
P'_j = P_j \;\text{ se } j < i, \qquad P'_j = P_j - 2A_i \;\text{ se } j \ge i.
$$

Um deslocamento igual para todos não muda *qual* posição do sufixo é a menor ou a maior.

**Testar todos os $i$.** Os novos extremos são

$$
\begin{aligned}
m_i &= \min\Bigl(\min_{j < i} P_j,\; \min_{j \ge i} P_j - 2A_i\Bigr), \\
M_i &= \max\Bigl(\max_{j < i} P_j,\; \max_{j \ge i} P_j - 2A_i\Bigr).
\end{aligned}
$$

Os mínimos e máximos dos sufixos são calculados antes, da direita para a esquerda. Os dos prefixos são atualizados durante o laço. A resposta é o maior valor entre $M_i - m_i + 1$, para todo $i$, e a opção de não inverter nada. Todas as escolhas permitidas são testadas, então o resultado é ótimo.

**Por que as ideias ingênuas falham.** Simular o caminho inteiro para cada $i$ custa $N^2 = 4 \cdot 10^{10}$ passos. Já inverter sempre o elemento de maior valor absoluto dá resposta errada: em $A = (2, 3)$, isso leva a $0 \to 2 \to -1$, com $4$ coordenadas, e não inverter nada dá $6$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $A = (-2, 3, -2)$, as posições são $P = (0, -2, 1, -1)$. Inverter $A_2 = 3$ desloca $P_2$ e $P_3$ em $-6$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc483/d-1.svg){ .diagrama }
    </figure>

    | Inverter | Posições | $m$ | $M$ | Visitadas |
    |---|---|---|---|---|
    | nada | $0, -2, 1, -1$ | $-2$ | $1$ | 4 |
    | $A_1$ | $0, 2, 5, 3$ | $0$ | $5$ | 6 |
    | $A_2$ | $0, -2, -5, -7$ | $-7$ | $0$ | **8** |
    | $A_3$ | $0, -2, 1, 3$ | $-2$ | $3$ | 6 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Glitchy Robot"
--8<-- "editoriais/abc483/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int`: a resposta chega a $2 \cdot 10^{14} + 1$.

    -   Esquecer a posição inicial $P_0 = 0$ nos extremos do prefixo.

    -   Esquecer a opção de não inverter nada, que é a melhor em $A = (2, 3)$.

    -   Deslocar o sufixo em $A_i$, e não em $2A_i$.

    -   Esquecer o $+1$: entre $m$ e $M$ há $M - m + 1$ inteiros.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) (somas de prefixo).

**Testes:** os 2 exemplos oficiais, 5000 casos aleatórios com $N \le 7$ e $\abs{A_i} \le 6$ contra a simulação de cada escolha e um caso com $N = 2 \cdot 10^5$ e $\abs{A_i} = 10^9$. Sem envio ao juiz.

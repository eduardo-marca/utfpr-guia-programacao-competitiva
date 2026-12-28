---
title: "Wannabe Zombie"
description: "Editorial em português de Wannabe Zombie, do AtCoder Beginner Contest 482."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Wannabe Zombie

<!-- editorial:abc482/d -->

## Enunciado resumido

Há $N$ pessoas numa reta, nas coordenadas pares $X_1 < X_2 < \cdots < X_N$. Para cada $k$, resolva o problema a seguir. No tempo $0$, só a pessoa $k$ é zumbi. Todos podem se mover livremente com velocidade de no máximo $1$, e um humano que está no mesmo ponto que um zumbi também vira zumbi. Se todos colaborarem, qual é o menor tempo para que não reste nenhum humano? A resposta é sempre inteira.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $0 \le X_1 < \cdots < X_N \le 10^9$; cada $X_i$ é par.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva primeiro $k = 1$. Quem demora mais para ser alcançado? Os outros atrapalham?

??? dica "Dica 2"

    Com gente dos dois lados, um zumbi só não consegue ir para os dois. O que muda depois do primeiro encontro?

??? dica "Dica 3"

    O zumbi escolhe para que lado vai primeiro. Quanto essa escolha atrasa o outro lado?

## Solução

Chame de $E = X_k - X_1$ e $D = X_N - X_k$ as distâncias até as duas pontas.

**Caso 1: $k$ está numa ponta.** Se $k = 1$, o zumbi anda para a direita e todos os outros andam para a esquerda. A pessoa $N$ é a última a ser encontrada, no tempo $D/2$, pois os dois se aproximam com velocidade $2$. Não há como ser mais rápido. O caso $k = N$ é simétrico, com $E/2$.

**Caso 2: há gente dos dois lados.** Todos andam em direção ao zumbi. Suponha que ele vá primeiro para a direita, até o vizinho $k + 1$, a uma distância $d = X_{k+1} - X_k$. Eles se encontram no tempo $d/2$. A partir daí há *dois* zumbis no mesmo ponto, e cada um cuida de um lado:

-   o da direita continua como se nada tivesse acontecido e termina no tempo $D/2$;

-   o da esquerda volta. Até o tempo $d/2$, a pessoa $1$ andou na mesma direção que o zumbi, e a distância entre os dois continuou $E$. Faltam mais $E/2$, e ele termina no tempo $(d + E)/2$.

O custo é $\max\bigl(D, E + d\bigr)/2$. Indo primeiro para a esquerda, com $e = X_k - X_{k-1}$, o custo é $\max\bigl(E, D + e\bigr)/2$. A resposta é o **menor dos dois**. Como todas as coordenadas são pares, a divisão é exata.

**Por que não dá para fazer melhor.** O tempo é pelo menos $D/2$ e $E/2$, porque nenhum contágio avança mais rápido que $1$. Falta o atraso. Seja $j$ a primeira pessoa contagiada, no tempo $t$ e no ponto $p$, e suponha que $j$ venha da direita. Então $p \ge X_j - t \ge X_k + d - t$. Até o tempo $t$ o único zumbi era $k$, que também está em $p$. Logo, num tempo final $T$, os zumbis só podem ter chegado até o ponto $p - (T - t)$ à esquerda. A pessoa $1$ está, no máximo, em $X_1 + T$. Para que ela seja alcançada,

$$
X_1 + T \ \ge\ p - (T - t) \ \ge\ X_k + d - T
\quad\Longrightarrow\quad T \ge \frac{E + d}{2}.
$$

Se $j$ vem da esquerda, a conta simétrica dá $T \ge (D + e)/2$. Uma das duas situações acontece, e a estratégia atinge o limite em ambas.

**Por que as ideias gulosas falham.** Ir sempre primeiro ao vizinho mais próximo parece natural, mas o exemplo abaixo mostra um caso em que o vizinho mais distante é melhor.

!!! exemplo "Exemplo: primeiro exemplo do enunciado, com $k = 2$"

    As coordenadas são $2, 4, 10, 14, 18$. Temos $E = 2$, $D = 14$, $e = 2$ e $d = 6$.

    -   Primeiro para a esquerda: $\max(2, 14 + 2)/2 = 8$.

    -   Primeiro para a direita: $\max(14, 2 + 6)/2 = 7$.

    A resposta é $7$, embora a pessoa $1$ esteja mais perto. O gráfico mostra a segunda opção. O tempo cresce para cima, e os traços grossos são os zumbis.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc482/d-1.svg){ .diagrama }
    </figure>

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Wannabe Zombie"
--8<-- "editoriais/abc482/d.cpp"
```

O código divide por $2$ só no fim. Os valores não passam de $2 \cdot 10^9$, que ainda cabe em `int`.

!!! cuidado "Erros comuns"

    -   Responder $\max(E, D)/2$ para todo $k$. Isso ignora que, no começo, há um zumbi só.

    -   Aplicar a fórmula do caso 2 nas pontas, onde falta um vizinho.

    -   Esquecer $N = 1$: a resposta é $0$. No código, a pessoa é as duas pontas ao mesmo tempo, e $\max(0, 0)/2 = 0$.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md). Para provar que uma estratégia é ótima, veja também: [Seção 4.4](../../04-paradigmas/gulosos.md).

**Testes:** os 2 exemplos oficiais, 37 configurações pequenas (todos os $k$) contra uma busca em largura por todos os movimentos de tamanho $1$ e um caso com $N = 2 \cdot 10^5$. Sem envio ao juiz.

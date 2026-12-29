---
title: "Cortador de Pizza"
description: "Editorial em português de Cortador de Pizza, da primeira fase da Maratona SBC de 2018."
problema: https://judge.beecrowd.com/pt/problems/view/2878
---

# Cortador de Pizza

<!-- editorial:problema -->

## Enunciado resumido

Uma pizza retangular recebe $H$ cortes que vão da borda esquerda até a direita e $V$ cortes que vão da borda de baixo até a de cima. Os cortes podem ser curvos. São dados os dois pontos em que cada corte encontra as bordas.

Dois cortes se cruzam no máximo uma vez, três cortes nunca passam pelo mesmo ponto, e não há encontros na borda nem cortes pelos cantos. Conte os pedaços.

**Limites:** dimensões de até $10^9$ e $1 \le H, V \le 10^5$. Tempo de 1 segundo no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Comece com a pizza inteira e faça um corte de cada vez. Quantos pedaços novos um corte cria?

??? dica "Dica 2"

    Então basta contar cruzamentos. Um corte horizontal e um vertical sempre se cruzam. E dois horizontais?

??? dica "Dica 3"

    Dois cortes do mesmo tipo se cruzam quando a ordem deles na chegada é o contrário da ordem na saída. Isso tem um nome conhecido.

## Solução

**Contar pedaços pelos cruzamentos.** Ao fazer um corte novo, cada pedaço atravessado vira dois. Se ele cruza $c$ cortes anteriores, passa por $c + 1$ pedaços e cria $c + 1$ novos. Somando tudo:

$$
\text{pedaços} = 1 + (\text{número de cortes}) + (\text{número de cruzamentos}).
$$

A forma das curvas não importa, só quantas vezes elas se cruzam.

**Cortes de tipos diferentes.** Um corte da esquerda para a direita separa a pizza em cima e embaixo. Um corte de baixo para cima precisa atravessá-lo, e só pode fazer isso uma vez. São $H \cdot V$ cruzamentos.

**Cortes do mesmo tipo.** Dois cortes horizontais que se cruzam uma vez trocam de ordem. Se não se cruzam, mantêm a ordem. Então eles se cruzam exatamente quando um começa abaixo do outro e termina acima.

<figure class="figura" markdown="span">
![À esquerda, dois cortes que mantêm a ordem e não se cruzam. À direita, dois cortes que trocam de ordem e se cruzam uma vez.](../../assets/figuras/editoriais/problemas/beecrowd-2878.svg){ .diagrama }
</figure>

**O nome disso é inversão.** Ordenando os cortes pelo início, queremos contar os pares $i < j$ com fim de $i$ maior que o fim de $j$. Comparar todos os pares daria $5 \cdot 10^9$ passos. Uma árvore de Fenwick faz melhor: percorremos os cortes na ordem do início e, para cada um, perguntamos quantos dos anteriores terminam **depois** dele. Como as coordenadas chegam a $10^9$, trocamos cada fim pela posição dele na lista ordenada de fins.

!!! exemplo "Exemplo: o primeiro caso oficial"

    São $H = 3$ cortes, $(1,2)$, $(2,1)$ e $(3,3)$, e $V = 2$ cortes, $(1,1)$ e $(2,2)$.

    - Começo: $1$ pedaço.
    - Cortes: $3 + 2 = 5$.
    - Cruzamentos entre tipos diferentes: $3 \cdot 2 = 6$.
    - Entre os horizontais, os fins na ordem do início são $2, 1, 3$: uma inversão.
    - Entre os verticais, os fins são $1, 2$: nenhuma.

    Total: $1 + 5 + 6 + 1 = 13$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{H \log H + V \log V}$

**Memória:** $\bigO{H + V}$

</div>

## Código

```cpp title="Cortador de Pizza"
--8<-- "editoriais/problemas/beecrowd-2878.cpp"
```

!!! cuidado "Erros comuns"

    -   Guardar a resposta em `int`. Só $H \cdot V$ já chega a $10^{10}$.

    -   Contar inversões com dois laços. São bilhões de pares.

    -   Usar os fins direto como índice da Fenwick. Eles chegam a $10^9$ e precisam de compressão.

    -   Esquecer de ordenar os cortes pelo início antes de contar.

**No guia:** [Seção 5.4](../../05-estruturas-de-dados/fenwick.md) (árvore de Fenwick) e [Seção 4.5](../../04-paradigmas/divisao-conquista.md#merge-sort-e-contagem-de-inversões) (inversões com *merge sort*).

**Testes:** os 3 casos oficiais, 400 casos aleatórios contra a contagem par a par e um caso com $H = V = 10^5$ e todos os cortes se cruzando (0,04 s). Sem envio ao juiz.

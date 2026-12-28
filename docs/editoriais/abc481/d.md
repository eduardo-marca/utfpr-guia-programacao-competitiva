---
title: "Autopilot"
description: "Editorial em português de Autopilot, do AtCoder Beginner Contest 481."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Autopilot

<!-- editorial:abc481/d -->

## Enunciado resumido

Há $N$ planetas e $M$ rotas de mão única; a rota $i$ vai de $A_i$ a $B_i$. Uma nave no planeta $u$ pode fazer dois tipos de movimento:

-   ir, sem gastar nada, ao planeta de *menor número* entre os que têm rota saindo de $u$;

-   ir a qualquer planeta com rota saindo de $u$, gastando 1 unidade de combustível.

Calcule o menor gasto para ir de $S$ a $T$, ou $-1$ se for impossível.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le M \le 2 \cdot 10^5$; $S \ne T$; $A_i \ne B_i$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escreva o problema como um caminho mínimo. Quanto pesa cada rota?

??? dica "Dica 2"

    Só existem dois pesos possíveis. Como adaptar a BFS para que os planetas continuem saindo da fila em ordem de distância?

## Solução

**Modelagem.** O custo de uma rota só depende dela: a que leva ao menor vizinho de $u$ custa $0$, e as outras custam $1$. Queremos o caminho de menor custo de $S$ a $T$ em um grafo com pesos $0$ e $1$.

**BFS 0-1.** A BFS comum funciona porque a fila está sempre em ordem de distância, com no máximo dois valores diferentes: $d$ e $d + 1$. Com pesos $0$ e $1$ dá para manter essa ordem usando uma fila de duas pontas. Ao sair de um planeta com distância $d$:

-   uma rota de custo $0$ leva à distância $d$, a menor da fila: o vizinho entra na *frente*;

-   uma rota de custo $1$ leva à distância $d + 1$, a maior possível: o vizinho entra *atrás*.

Assim, a frente da fila sempre tem a menor distância, como no algoritmo de Dijkstra, e a primeira vez que um planeta sai da fila é com a distância correta. Ele pode ter entrado antes com um valor pior; essas cópias antigas são ignoradas ao sair.

**Por que as ideias ingênuas falham.** A BFS comum minimiza o número de rotas, e um caminho longo de rotas grátis pode ser melhor que uma única rota paga. Já seguir as rotas grátis enquanto der pode nunca terminar: no exemplo abaixo, a nave ficaria para sempre entre os planetas $2$ e $4$.

!!! exemplo "Exemplo: os dois primeiros exemplos do enunciado"

    O grafo é o mesmo nos dois, com $S = 2$. As rotas grossas são as grátis.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc481/d-1.svg){ .diagrama }
    </figure>

    -   *Distância 0*: o planeta $2$ e, pela rota grátis, o $4$.

    -   *Distância 1*: pagando, $2 \to 5$ e $4 \to 3$. De graça a partir deles, $5 \to 6$ e $3 \to 1$.

    -   *Distância 2*: pagando, $6 \to 7$.

    Para $T = 1$ a resposta é $1$, e para $T = 7$ é $2$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Autopilot"
--8<-- "editoriais/abc481/d.cpp"
```

O menor vizinho é procurado só quando o planeta é processado, o que acontece uma vez. Por isso, o `min_element` percorre cada lista uma vez.

!!! cuidado "Erros comuns"

    -   Marcar o planeta como visitado quando ele *entra* na fila, como na BFS comum. Uma rota paga pode chegar primeiro, e a grátis, que viria depois, seria ignorada.

    -   Achar que a rota grátis é a primeira da entrada. É a que leva ao planeta de menor número.

    -   Procurar o menor elemento de uma lista vazia, quando nenhuma rota sai do planeta.

    -   Ler $T$ antes de $S$, ou tratar as rotas como de mão dupla.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md), que traz a BFS 0-1.

**Testes:** os 3 exemplos oficiais, 5000 grafos aleatórios com $N \le 8$ contra o algoritmo de Floyd-Warshall, um caminho com $N = 10^5$ em que quase todo avanço é pago e um planeta com $199999$ rotas. Sem envio ao juiz.

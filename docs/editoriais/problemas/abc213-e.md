---
title: "Stronger Takahashi"
description: "Editorial em português de Stronger Takahashi, do AtCoder Beginner Contest 213, problema E."
problema: https://atcoder.jp/contests/abc213/tasks/abc213_e
---

# Stronger Takahashi

<!-- editorial:problema -->

## Enunciado resumido

Em uma grade $H \times W$, você vai do canto superior esquerdo ao inferior direito, andando para os 4 vizinhos livres. Um soco destrói todos os blocos de um quadrado $2 \times 2$ à sua escolha. Qual é o menor número de socos para chegar?

**Limites:** $2 \le H, W \le 500$. Os dois cantos são livres. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Andar por células livres custa 0. Dar um soco custa 1. Que tipo de grafo é esse?

??? dica "Dica 2"

    Parado em uma célula, a quais outras você consegue chegar com **um** soco, não importa o que haja nelas?

??? dica "Dica 3"

    Como fazer uma busca em largura com arestas de custo 0 e 1?

## Solução

**Um grafo com custos 0 e 1.** Cada célula é um vértice. Andar para um vizinho livre custa 0. Falta descobrir o que um soco permite.

**O alcance de um soco.** Você está na célula $T$, e um vizinho é bloco. Dê um soco em um quadrado $2 \times 2$ que contenha esse vizinho. Todas as 4 células dele ficam livres, e você pode andar até qualquer uma.

Juntando todos os quadrados que contêm algum dos 4 vizinhos, as células alcançadas formam um quadrado $5 \times 5$ em volta de $T$, **sem os 4 cantos**.

<figure class="figura" markdown="span">
![Quadrado 5 por 5 em volta da posição atual. Todas as células, menos os quatro cantos, são alcançadas com um soco.](../../assets/figuras/editoriais/problemas/abc213-e.svg){ .diagrama }
</figure>

Então cada célula tem até 20 arestas de custo 1. Não é preciso lembrar quais blocos já foram destruídos: um caminho mínimo nunca precisa reaproveitar um soco antigo, porque a aresta já leva direto a qualquer célula que ele abriu.

**BFS 0-1.** É uma busca em largura com `deque`. Ao chegar por uma aresta de custo 0, coloque a célula na frente, porque ela tem a mesma distância da atual. Por uma de custo 1, coloque atrás. Assim as células saem sempre em ordem de distância.

!!! exemplo "Exemplo: o primeiro caso oficial"

    ```text
    ..#..
    #.#.#
    ##.##
    #.#.#
    ..#..
    ```

    1. Sem socos, da posição $(1, 1)$ chega-se a $(1, 2)$ e $(2, 2)$.
    2. De $(2, 2)$, um soco alcança $(4, 3)$ e $(3, 4)$, entre outras. Ele também alcança $(3, 3)$, que é livre, mas não tem vizinho livre.
    3. O soco nas linhas 2 e 3, colunas 3 e 4, abre a passagem para $(2, 4)$ e $(3, 4)$.
    4. De $(3, 4)$, anda-se de graça por $(4, 4)$ e $(5, 4)$ até $(5, 5)$.

    A resposta é 1.

<div class="complexidade" markdown>

**Tempo:** $\bigO{H \cdot W}$

**Memória:** $\bigO{H \cdot W}$

</div>

Cada célula examina 25 posições, então são cerca de $25 \cdot H \cdot W$ passos.

## Código

```cpp title="Stronger Takahashi"
--8<-- "editoriais/problemas/abc213-e.cpp"
```

!!! cuidado "Erros comuns"

    -   Incluir os cantos do quadrado $5 \times 5$. Nenhum soco único abre caminho até eles.

    -   Permitir só os 4 vizinhos no soco. Um soco abre também células mais distantes.

    -   Usar a fila comum da BFS, que não respeita a ordem quando há custo 0.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md#bfs-0-1) (BFS 0-1).

**Testes:** os 3 casos oficiais, 300 grades de até $4 \times 5$ contra uma busca que testa todas as sequências de socos e três casos de $500 \times 500$ (0,02 s). Sem envio ao juiz.

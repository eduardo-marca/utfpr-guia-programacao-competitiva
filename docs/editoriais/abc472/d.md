---
title: "Bomber Mad"
description: "Editorial em português de Bomber Mad, do AtCoder Beginner Contest 472."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Bomber Mad

<!-- editorial:abc472/d -->

## Enunciado resumido

Uma grade $H \times W$ tem células vazias (`.`) e bombas (`#`). Uma célula vazia é *segura* se não há nenhuma bomba na linha dela nem na coluna dela. Em um movimento, vamos a uma célula vazia vizinha (cima, baixo, esquerda ou direita). Conte as células vazias a partir das quais dá para chegar a alguma célula segura em no máximo $K$ movimentos.

**Limites:** $1 \le H, W \le 5 \cdot 10^5$; $H \cdot W \le 5 \cdot 10^5$; $0 \le K \le H \cdot W - 1$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Separe em duas partes. Primeiro: como descobrir todas as células seguras sem percorrer uma linha e uma coluna para cada célula?

??? dica "Dica 2"

    Os movimentos valem nos dois sentidos. O que muda se você sair das células seguras em vez de chegar a elas?

??? dica "Dica 3"

    Uma BFS pode começar com várias células na fila, todas com distância $0$.

## Solução

**Passo 1: achar as células seguras.** Uma única passada pela grade marca as linhas e as colunas que têm bomba. A célula $(i, j)$ é segura quando nem a linha $i$ nem a coluna $j$ está marcada. Não é preciso verificar se ela é vazia: uma bomba marcaria a própria linha.

**Passo 2: inverter a pergunta.** Se há um caminho de $(i, j)$ até uma célula segura, o mesmo caminho serve na volta, com o mesmo número de movimentos. Então basta calcular, para cada célula, a distância até a célula segura *mais próxima*.

**Passo 3: uma BFS só.** Colocamos todas as células seguras na fila, com distância $0$, e fazemos uma BFS comum. É como criar um vértice extra ligado a todas elas e começar por ele. A BFS visita as células em ordem de distância a esse vértice, e por isso a primeira chegada a cada célula vem da segura mais próxima. A resposta é a quantidade de células com distância no máximo $K$. No código, uma célula a distância $K$ não expande os vizinhos, e assim basta contar as que saem da fila.

**Por que as ideias ingênuas falham.** Uma BFS a partir de cada célula vazia pode custar $(HW)^2 = 2{,}5 \cdot 10^{11}$ passos. Usar a distância em linhas e colunas até a segura mais próxima, sem BFS, também não serve: ela ignora as bombas no caminho.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    $K = 2$. As bombas estão nas linhas $1$, $2$, $4$ e $5$ e nas colunas $3$ e $4$. Só a linha $3$ está livre, e nela são seguras as colunas $1$, $2$, $5$, $6$ e $7$. As distâncias, com as seguras em cinza, são:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc472/d-1.svg){ .diagrama }
    </figure>

    São $35 - 4 = 31$ células vazias, e duas delas ficam a distância $3$. A resposta é $29$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{HW}$

**Memória:** $\bigO{HW}$

</div>

## Código

```cpp title="Bomber Mad"
--8<-- "editoriais/abc472/d.cpp"
```

!!! cuidado "Erros comuns"

    -   Declarar uma matriz fixa, como `int dist[5000][5000]`. A grade pode ter $1$ linha e $5 \cdot 10^5$ colunas, ou o contrário.

    -   Percorrer a linha e a coluna inteiras para testar cada célula. Com uma linha só, isso já dá $W^2 = 2{,}5 \cdot 10^{11}$ passos.

    -   Fazer uma BFS separada para cada célula segura. Elas podem ser quase todas as células da grade.

    -   Esquecer que pode não haver nenhuma célula segura. A fila começa vazia, e a resposta é $0$.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md), no trecho sobre várias origens.

**Testes:** os 3 exemplos oficiais, $20000$ grades com $H, W \le 6$ contra uma BFS a partir de cada célula, e 4 grades com $HW = 5 \cdot 10^5$ e resposta conhecida. Sem envio ao juiz.

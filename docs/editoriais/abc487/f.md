---
title: "Uninchet"
description: "Editorial em português de Uninchet, do AtCoder Beginner Contest 487."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Uninchet

<!-- editorial:abc487/f -->

## Enunciado resumido

É dada uma árvore com $N$ vértices e arestas brancas. Uma operação escolhe um vértice $v$, custa $C_v$ e pinta de preto até $K$ arestas ligadas a $v$. As operações podem ser repetidas à vontade, inclusive no mesmo vértice. Qual é o menor custo total para pintar todas as arestas?

**Limites:** $1 \le K < N \le 2 \cdot 10^5$; $1 \le C_v \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Cada aresta só precisa ser pintada por uma das pontas. Se você já soubesse quais arestas $v$ pinta, quanto $v$ gastaria?

??? dica "Dica 2"

    Enraíze a árvore. Vista de fora, a subárvore de $v$ só se comunica com o resto pela aresta de $v$ para o pai. Quantos estados isso dá?

??? dica "Dica 3"

    Fixe *quantas* arestas de filhos o vértice $v$ vai pintar. Quais filhos escolher?

## Solução

**Reformulação.** Cada aresta é *paga* por uma de suas pontas. Se $v$ paga $x$ arestas, ele precisa de $\ceil{x/K}$ operações e gasta $\ceil{x/K} \cdot C_v$. O problema vira escolher quem paga cada aresta.

**Estados.** Enraizamos a árvore no vértice 1. Para cada $v$, calculamos dois custos mínimos, sempre com todas as arestas da subárvore de $v$ pintadas:

-   $\mathit{fica}(v)$: $v$ *não* paga a aresta para o pai;

-   $\mathit{sobe}(v)$: $v$ também paga a aresta para o pai.

A resposta é $\mathit{fica}(1)$, porque a raiz não tem pai.

**Transição.** Para cada filho $f$ de $v$ há duas opções: ou $f$ paga a aresta entre eles, e usamos $\mathit{sobe}(f)$, ou $v$ paga, e usamos $\mathit{fica}(f)$. Comece supondo que todos os filhos pagam. Passar a aresta de $f$ para $v$ economiza

$$
e(f) = \mathit{sobe}(f) - \mathit{fica}(f) \ge 0
$$

dentro da subárvore de $f$. Em troca, aumenta o número de arestas de $v$. O gasto de $v$ depende só de *quantas* arestas ele paga, e não de quais. Logo, se $v$ vai pagar $j$ arestas de filhos, devem ser as $j$ de maior economia. Com $e_1 \ge e_2 \ge \cdots$ em ordem decrescente e $B = \sum_f \mathit{sobe}(f)$,

$$
\begin{aligned}
\mathit{fica}(v) &= \min_j \Bigl( B - (e_1 + \cdots + e_j)
+ \Ceil{\tfrac{j}{K}} C_v \Bigr), \\
\mathit{sobe}(v) &= \min_j \Bigl( B - (e_1 + \cdots + e_j)
+ \Ceil{\tfrac{j + 1}{K}} C_v \Bigr).
\end{aligned}
$$

Percorremos $j$ de $0$ até o número de filhos, atualizando a soma. As ordenações custam $\bigO{N \log N}$ no total, pois cada vértice é filho de um só pai.

**Por que as ideias ingênuas falham.** Decidir filho por filho entre $2^{\text{filhos}}$ combinações é inviável num vértice de grau alto. E fazer cada aresta ser paga pela ponta mais barata está errado, porque uma operação pinta várias arestas. Com $K = 2$ e um centro de custo $3$ ligado a duas folhas de custo $2$, as folhas gastariam $4$, e o centro resolve tudo com $3$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $K = 2$ e $C = (1, 10, 2, 3, 5)$. As setas da figura saem de quem paga a aresta na solução ótima.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc487/f-1.svg){ .diagrama }
    </figure>

    -   *Folhas*: $\mathit{fica} = 0$ e $\mathit{sobe} = C$. Os valores de $\mathit{sobe}$ para 3, 4 e 5 são $2$, $3$ e $5$.

    -   *Vértice 2*, com o filho 5: $B = 5$ e $e_1 = 5$.

        $$
        \mathit{fica}(2) = \min(5 + 0,\ 0 + 10) = 5, \qquad
        \mathit{sobe}(2) = \min(5 + 10,\ 0 + 10) = 10.
        $$

        Em $\mathit{sobe}(2)$, uma única operação pinta as duas arestas.

    -   *Vértice 1*, com os filhos 2, 4 e 3: $B = 10 + 3 + 2 = 15$ e as economias são $5, 3, 2$. Para $j = 0, 1, 2, 3$, os custos são

        $$
        15 + 0, \quad 10 + 1, \quad 7 + 1, \quad 5 + 2.
        $$

    O mínimo é $7$, com $j = 3$: o vértice 1 usa duas operações e o vértice 5, uma.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Uninchet"
--8<-- "editoriais/abc487/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar recursão sem pensar na profundidade: num caminho, ela chega a $2 \cdot 10^5$ níveis. O código percorre os vértices na ordem inversa de uma BFS, em que os filhos vêm sempre antes do pai.

    -   Esquecer a aresta do pai no arredondamento. É $\ceil{(j+1)/K}$, e não $\ceil{j/K} + 1$: se ainda há espaço na última operação, a aresta do pai sai de graça.

    -   Parar no primeiro $j$ em que o custo aumenta. O custo sobe quando começa uma operação nova e pode voltar a cair em seguida.

    -   Usar `int`: o total chega a cerca de $2 \cdot 10^{14}$.

**No guia:** [Seção 6.7](../../06-programacao-dinamica/arvores.md) (DP em árvores) e [Seção 4.4](../../04-paradigmas/gulosos.md) (a troca que justifica pegar as maiores economias).

**Testes:** os 2 exemplos oficiais, 6000 árvores aleatórias com $N \le 7$ contra um Dijkstra que simula as operações do enunciado, e um caminho com $N = 2 \cdot 10^5$. Sem envio ao juiz.

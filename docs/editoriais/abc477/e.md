---
title: "Wheel Distance"
description: "Editorial em português de Wheel Distance, do AtCoder Beginner Contest 477."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Wheel Distance

<!-- editorial:abc477/e -->

## Enunciado resumido

Um grafo em forma de roda tem os vértices $1, \ldots, N$ na borda e o vértice $N + 1$ no centro. Para cada $i \le N$, há uma aresta de peso $A_i$ entre $i$ e o vértice seguinte da borda (depois do $N$ vem o $1$) e uma aresta de peso $B_i$ entre $i$ e o centro. Responda a $Q$ consultas: qual é a menor distância entre $S$ e $T$?

**Limites:** $3 \le N \le 2 \cdot 10^5$; $1 \le Q \le 2 \cdot 10^5$; $1 \le A_i, B_i \le 10^9$; $1 \le S < T \le N + 1$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Separe os caminhos de $S$ a $T$ em dois grupos: os que passam pelo centro e os que não passam. Quantos há no segundo?

??? dica "Dica 2"

    Um caminho mínimo que passa pelo centro é formado por dois pedaços independentes. Quais?

??? dica "Dica 3"

    Falta a menor distância de cada vértice até o centro. Um caminho mínimo até lá só anda pela borda, num mesmo sentido, e depois entra.

## Solução

**Observação 1: só há três candidatos.** Um caminho mínimo não repete vértices. Se ele não usa o centro, anda pela borda em um dos dois sentidos. Se usa, é um caminho mínimo de $S$ até o centro seguido de um do centro até $T$. Chamando de $D_v$ a menor distância de $v$ até o centro, a resposta é

$$
\min(\mathit{arco},\; \mathit{volta} - \mathit{arco},\; D_S + D_T),
$$

em que $\mathit{arco} = A_S + \cdots + A_{T-1}$ e $\mathit{volta}$ é a soma de todos os $A_i$. Com somas de prefixo, o arco sai em tempo constante. Se $T$ é o próprio centro, a resposta é $D_S$.

**Observação 2: $D$ sai de passadas pela borda.** O melhor caminho de $v$ até o centro anda zero ou mais passos pela borda, sempre no mesmo sentido, e entra por alguma aresta $B_u$. Começamos com $D_i = B_i$ e percorremos a borda no sentido crescente, fazendo

$$
D_{i+1} \gets \min(D_{i+1},\; D_i + A_i).
$$

Isso leva o valor de cada vértice para os seguintes. Como a borda é circular, um valor bom perto do fim precisa passar pelo $N$ e continuar a partir do $1$, e por isso damos *duas* voltas. Nenhum caminho útil dá mais de uma volta, então duas bastam, qualquer que seja o ponto de partida. Depois, fazemos o mesmo no sentido contrário.

Um Dijkstra a partir do centro também calcula $D$, em $\bigO{N \log N}$. As passadas são mais curtas de escrever.

**Por que a ideia ingênua falha.** Um Dijkstra por consulta custaria $Q$ vezes $N \log N$, mais de $10^{11}$ passos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $A = (1, 3, 4, 2, 5)$ e $B = (5, 2, 4, 3, 7)$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc477/e-1.svg){ .diagrama }
    </figure>

    As distâncias até o centro são $D = (3, 2, 4, 3, 5)$. O vértice $1$ prefere ir pelo $2$ ($1 + 2 = 3$, contra $5$ direto), e o vértice $5$ prefere ir pelo $4$ ($2 + 3 = 5$, contra $7$). A volta inteira mede $15$.

    | consulta | arco | volta $-$ arco | $D_S + D_T$ | resposta |
    |---|---|---|---|---|
    | $2, 5$ | 9 | 6 | 7 | 6 |
    | $5, 6$ | — | — | — | $D_5 = 5$ |
    | $1, 4$ | 8 | 7 | 6 | 6 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Wheel Distance"
--8<-- "editoriais/abc477/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $B_S + B_T$ no lugar de $D_S + D_T$. Na consulta $1, 4$ do exemplo, isso daria $5 + 3 = 8$, e a resposta sairia $7$ em vez de $6$.

    -   Dar uma volta só ao calcular $D$. O valor que passa do vértice $N$ para o $1$ não chega aos seguintes.

    -   Esquecer o sentido contrário da borda ou o caso em que $T$ é o centro.

    -   Somar em `int`. Um arco pode chegar perto de $2 \cdot 10^{14}$.

**No guia:** [Seção 7.5](../../07-grafos/menor-caminho.md) e [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md).

**Testes:** os 2 exemplos oficiais, $20000$ rodas aleatórias com $N \le 9$, em todos os pares, contra Floyd–Warshall e 3 casos com $N = Q = 2 \cdot 10^5$. Sem envio ao juiz.

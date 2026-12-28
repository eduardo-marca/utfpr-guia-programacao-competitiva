---
title: "Increasing Walk"
description: "Editorial em português de Increasing Walk, do AtCoder Beginner Contest 486."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Increasing Walk

<!-- editorial:abc486/e -->

## Enunciado resumido

É dado um grafo simples não dirigido com $N$ vértices e $M$ arestas; a aresta $i$ liga $U_i$ e $V_i$ e tem peso $C_i$. Um passeio pode repetir vértices. Entre os passeios em que os pesos das arestas são **estritamente crescentes**, ache a maior soma de pesos. São $T$ casos de teste por entrada.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le M \le 2 \cdot 10^5$; $1 \le C_i \le 10^9$. As somas de $N$ e de $M$ em todos os casos não passam de $2 \cdot 10^5$ cada.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O passeio usa as arestas em ordem crescente de peso. Em que ordem vale a pena processá-las?

??? dica "Dica 2"

    Ao acrescentar a aresta $u$–$v$, só importa saber qual é o melhor passeio que termina em $u$ e o melhor que termina em $v$.

??? dica "Dica 3"

    O que dá errado se duas arestas de mesmo peso são processadas uma depois da outra?

## Solução

Achar um caminho de peso máximo em um grafo qualquer é difícil porque é preciso lembrar por onde já passamos. Aqui os pesos crescentes resolvem isso: nenhuma aresta se repete, e a ordem em que elas podem aparecer é conhecida desde o começo.

**Estado.** Processamos as arestas em ordem crescente de peso. Seja $\mathit{melhor}[v]$ a maior soma de um passeio válido que termina em $v$ e usa só arestas já processadas. O passeio vazio vale $0$, então todos começam com $0$.

**Transição.** Suponha, por enquanto, que os pesos são todos diferentes. Uma aresta $u$–$v$ de peso $c$ pode ser a última de um passeio em dois sentidos:

$$
\mathit{melhor}[v] \gets \max(\mathit{melhor}[v],\ \mathit{melhor}[u] + c),
\qquad
\mathit{melhor}[u] \gets \max(\mathit{melhor}[u],\ \mathit{melhor}[v] + c),
$$

os dois calculados com os valores *antigos*. Qualquer passeio que termina em $u$ só com arestas já processadas tem pesos menores que $c$, e por isso pode ser estendido. E todo passeio válido que termina com essa aresta é um passeio menor, com pesos menores, mais ela. Nada fica de fora.

**Pesos iguais.** Duas arestas de mesmo peso não podem estar no mesmo passeio. Por isso, tratamos cada grupo de pesos iguais de uma vez: primeiro calculamos todas as somas novas com os valores de antes do grupo, e só depois atualizamos $\mathit{melhor}$. Um grupo de uma aresta só também precisa disso, porque ela seria usada na ida e na volta.

!!! exemplo "Exemplo: primeiro caso do enunciado"

    Em destaque, o passeio ótimo $1 \to 3 \to 2 \to 5 \to 3 \to 6$. Ele passa duas vezes pelo vértice $3$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc486/e-1.svg){ .diagrama }
    </figure>

    | $\mathit{melhor}[v]$ | 1 | 2 | 3 | 4 | 5 | 6 |
    |---|---|---|---|---|---|---|
    | depois do peso 10 | 10 | 10 | 10 | 0 | 0 | 0 |
    | depois do peso 20 | 10 | 30 | 30 | 0 | 0 | 0 |
    | depois do peso 30 | 10 | 30 | 30 | 0 | 60 | 0 |
    | depois do peso 40 | 10 | 40 | 100 | 70 | 70 | 0 |
    | depois do peso 50 | 10 | 40 | 100 | 120 | 120 | 150 |

    No peso 40, o vértice $3$ recebe $60 + 40 = 100$, vindo do $5$. Ao mesmo tempo, o $5$ recebe $30 + 40 = 70$, vindo do valor *antigo* do $3$. A resposta é o máximo da última linha, $150$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M \log M}$

**Memória:** $\bigO{N + M}$

</div>

O $\log M$ vem da ordenação.

## Código

```cpp title="Increasing Walk"
--8<-- "editoriais/abc486/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Atualizar aresta por aresta, sem agrupar os pesos iguais. No segundo caso do exemplo, todas as arestas têm peso $1$ e a resposta é $1$; sem os grupos, e na ordem da entrada, o resultado seria $4$.

    -   Usar `int`: a soma chega a $2 \cdot 10^5 \cdot 10^9 = 2 \cdot 10^{14}$.

    -   Responder só com $\mathit{melhor}[N]$. O passeio pode começar e terminar em qualquer vértice.

    -   Limpar vetores de tamanho máximo a cada caso. Com muitos casos pequenos, isso estoura o tempo; o vetor deve ter tamanho $N$.

**No guia:** [Seção 6.1](../../06-programacao-dinamica/fundamentos.md), sobre a ordem de cálculo dos estados, e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md).

**Testes:** o exemplo oficial (2 casos), 5000 casos aleatórios com $N \le 6$ e $M \le 9$, com muitos pesos repetidos, contra a enumeração de todos os passeios, e um caminho com $N = 2 \cdot 10^5$. Sem envio ao juiz.

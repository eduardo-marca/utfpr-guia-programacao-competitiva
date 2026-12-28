---
title: "Walk the Line"
description: "Editorial em português de Walk the Line, do AtCoder Beginner Contest 475."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Walk the Line

<!-- editorial:abc475/c -->

## Enunciado resumido

Há $N$ cidades em fila, e uma estrada de comprimento $A_i$ liga as cidades $i$ e $i + 1$. Você começa na cidade $S$ e pode andar pelas estradas nos dois sentidos, quantas vezes quiser. Qual é o maior número de cidades diferentes que dá para visitar andando no máximo $L$ no total? A cidade $S$ também conta.

**Limites:** $2 \le N \le 8000$; $1 \le S \le N$; $0 \le L \le 10^{18}$; $1 \le A_i \le 10^9$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Que forma tem o conjunto das cidades visitadas?

??? dica "Dica 2"

    Fixe a cidade mais à esquerda e a mais à direita. Qual é o caminho mais curto que passa pelas duas?

??? dica "Dica 3"

    Quantos pares de extremos existem, com $N \le 8000$?

## Solução

**Observação 1: o conjunto visitado é um intervalo.** Para ir de uma cidade a outra é preciso passar por todas as que ficam entre elas. Se a mais à esquerda é $e$ e a mais à direita é $d$, as visitadas são exatamente $e, e+1, \ldots, d$, com $e \le S \le d$.

**Observação 2: o custo de um intervalo.** Seja $x$ a distância de $S$ até $e$ e $y$ a distância de $S$ até $d$. É preciso chegar às duas pontas, e uma delas vem primeiro:

-   primeiro a esquerda: andamos $x$, voltamos $x$ e andamos $y$, num total de $2x + y$;

-   primeiro a direita: $x + 2y$.

O menor dos dois é $x + y + \min(x, y)$: repetimos o lado mais curto. Quando um dos lados é vazio, a fórmula dá só a distância do outro.

**Testar todos.** As somas de prefixo $\mathit{pos}[i]$, a distância da cidade $1$ até a $i$, dão $x$ e $y$ em tempo constante. Há $S \cdot (N - S + 1)$ intervalos, no máximo cerca de $4000 \cdot 4000 = 1{,}6 \cdot 10^7$. Testamos todos e guardamos o maior que cabe em $L$.

**Por que a ideia ingênua falha.** Parece natural ir sempre à cidade nova mais próxima. Com $A = (2, 3, 1)$, $S = 2$ e $L = 4$, essa regra vai para a cidade $1$, gasta $2$ e não alcança mais nenhuma: são $2$ cidades. O melhor é ir para a direita e gastar $3 + 1 = 4$, visitando $3$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $S = 3$, $L = 10$ e $A = (5, 2, 4, 1, 6)$. A tabela mostra o custo de cada intervalo $[e, d]$; os que cabem em $L$ estão em negrito.

    |  | $d = 3$ ($y = 0$) | $d = 4$ ($y = 4$) | $d = 5$ ($y = 5$) | $d = 6$ ($y = 11$) |
    |---|---|---|---|---|
    | $e = 3$ ($x = 0$) | **0** | **4** | **5** | 11 |
    | $e = 2$ ($x = 2$) | **2** | **8** | **9** | 15 |
    | $e = 1$ ($x = 7$) | **7** | 15 | 17 | 25 |

    O maior intervalo em negrito é $[2, 5]$, com $4$ cidades.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{N}$

</div>

Dá para chegar a $\bigO{N}$ com dois ponteiros: quando $e$ vai para a esquerda, o maior $d$ possível só pode diminuir.

## Código

```cpp title="Walk the Line"
--8<-- "editoriais/abc475/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `int` para as distâncias ou para $L$. O custo de um intervalo chega a cerca de $1{,}2 \cdot 10^{13}$, e $L$, a $10^{18}$.

    -   Contar a volta ao ponto de partida. O caminho pode terminar em qualquer cidade.

    -   Dobrar sempre o mesmo lado. O lado repetido é o mais curto dos dois.

    -   Esquecer que a resposta é pelo menos $1$, mesmo com $L = 0$.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md) e [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md). A versão linear usa [Seção 3.4](../../03-tecnicas-fundamentais/dois-ponteiros.md).

**Testes:** os 4 exemplos oficiais, 3000 casos aleatórios com $N \le 7$ contra um Dijkstra que guarda o conjunto de cidades visitadas, o caso do texto e 2 casos com $N = 8000$ e resposta conhecida. Sem envio ao juiz.

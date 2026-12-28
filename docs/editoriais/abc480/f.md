---
title: "Cake Cutting"
description: "Editorial em português de Cake Cutting, do AtCoder Beginner Contest 480."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Cake Cutting

<!-- editorial:abc480/f -->

## Enunciado resumido

Há $N$ bolos, de tamanhos $A_1, \ldots, A_N$, para repartir entre $M$ pessoas. Uma operação corta um pedaço em dois, de tamanhos positivos quaisquer, não necessariamente inteiros. Calcule o menor número de operações para que os pedaços possam ser distribuídos de modo que todas as pessoas recebam o mesmo total, $S/M$, em que $S = A_1 + \cdots + A_N$.

**Limites:** $1 \le N \le 20$; $1 \le M \le 100$; $1 \le A_i \le 10^9$; $S$ é múltiplo de $M$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Coloque os bolos em fila, como uma barra só, e corte nos múltiplos de $S/M$. Quantos cortes bastam sempre? Quando dá para economizar um?

??? dica "Dica 2"

    Ligue cada pessoa aos bolos de que ela recebeu algum pedaço. O que as partes separadas desse desenho têm de especial?

??? dica "Dica 3"

    O problema virou: em quantos grupos, no máximo, podemos dividir os bolos, com a soma de cada grupo múltipla de $S/M$? Note que $N \le 20$.

## Solução

Seja $p = S/M$ a parte de cada pessoa.

**Passo 1: uma solução com $M - 1$ cortes.** Enfileire os bolos, formando uma barra de comprimento $S$, e corte-a em $p, 2p, \ldots, (M-1)p$. Cada pessoa leva um trecho de comprimento $p$. São no máximo $M - 1$ cortes, e economizamos um sempre que um desses pontos cai exatamente entre dois bolos.

**Passo 2: economizar é formar grupos.** Um ponto entre dois bolos que não precisa de corte separa a fila em duas partes independentes, cada uma com soma múltipla de $p$. Se os bolos podem ser divididos em $g$ grupos com soma múltipla de $p$, cada grupo atende às suas próprias pessoas. Um grupo de soma $k p$ gasta no máximo $k - 1$ cortes. Somando todos, gastamos no máximo $M - g$.

**Passo 3: não dá para fazer melhor.** Tome uma solução qualquer e desenhe um grafo com um vértice por bolo e um por pessoa. Cada pedaço vira uma aresta entre o bolo de onde saiu e a pessoa que o recebeu.

-   Cada corte aumenta em $1$ o número de pedaços. Com $c$ cortes, há $N + c$ arestas.

-   Um grafo com $N + M$ vértices e $C$ componentes conexas tem pelo menos $N + M - C$ arestas. Logo, $c \ge M - C$.

-   Em cada componente, os bolos são repartidos por inteiro entre as pessoas dela, então a soma dos bolos é múltipla de $p$. As componentes formam uma divisão válida em $C$ grupos.

Se $G$ é o maior número possível de grupos, então $C \le G$ e $c \ge M - G$. Com o passo 2, a resposta é exatamente $M - G$.

**Passo 4: maximizar os grupos.** Imagine os bolos em fila e conte quantas vezes a soma acumulada é múltipla de $p$. Cada uma dessas vezes fecha um grupo. Reciprocamente, uma divisão em grupos vira uma fila, pondo um grupo depois do outro. Então $G$ é o maior número de fechamentos entre todas as filas.

Seja $\mathit{dp}[c]$ o maior número de fechamentos ao enfileirar os bolos do conjunto $c$. Testamos qual deles é o último da fila:

$$
\mathit{dp}[c] = \max_{i \in c} \mathit{dp}[c \setminus \{i\}] +
\begin{cases} 1 & \text{se a soma de } c \text{ é múltipla de } p, \\
0 & \text{caso contrário.} \end{cases}
$$

A soma de $c$ não depende da ordem, e por isso o conjunto basta como estado. São $2^{20} \cdot 20 \approx 2 \cdot 10^7$ passos.

**Por que as ideias ingênuas falham.** Separar o primeiro grupo válido que aparece pode estragar os outros. Com $p = 10$ e bolos $1, 2, 7, 9, 8, 3$, quem fecha $\{1, 2, 7\}$ fica com $\{9, 8, 3\}$, que não se divide mais: $2$ grupos. O melhor são $3$: $\{1, 9\}$, $\{2, 8\}$ e $\{7, 3\}$. E escolher o próximo grupo inteiro, percorrendo os subconjuntos de cada conjunto, custa $3^{20} \approx 3{,}5 \cdot 10^9$. A fila troca isso por um bolo de cada vez.

!!! exemplo "Exemplo: cinco bolos e quatro pessoas"

    Sejam $A = (3, 7, 4, 6, 20)$ e $M = 4$. Então $S = 40$ e $p = 10$. O melhor são três grupos: $\{3, 7\}$, $\{4, 6\}$ e $\{20\}$. Os círculos são os bolos, os quadrados cinza são as pessoas, e cada aresta traz o tamanho do pedaço:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc480/f-1.svg){ .diagrama }
    </figure>

    Há $9$ vértices, $3$ componentes e $9 - 3 = 6$ arestas, isto é, $6$ pedaços. Começamos com $5$ bolos, então foi $1$ corte, que é $M - G = 4 - 3$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $A = (7, 23)$ e $M = 3$, com $p = 10$. Nem $7$ nem $23$ é múltiplo de $10$, então só o conjunto todo fecha um grupo. A resposta é $3 - 1 = 2$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^N N}$

**Memória:** $\bigO{2^N}$

</div>

## Código

```cpp title="Cake Cutting"
--8<-- "editoriais/abc480/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Exigir que a soma do grupo seja *igual* a $p$. Um bolo maior que $p$ atende a várias pessoas, e o grupo precisa apenas ser múltiplo de $p$.

    -   Guardar a soma em `int`: ela chega a $2 \cdot 10^{10}$.

    -   Pôr as pessoas no estado da DP. São até $100$, e elas não são necessárias: a soma do grupo já diz quantas ele atende.

    -   Tentar escolher os pontos de corte. Só o número de grupos importa.

**No guia:** [Seção 6.5](../../06-programacao-dinamica/bitmask.md), [Seção 3.8](../../03-tecnicas-fundamentais/bits.md) (conjuntos como máscaras) e [Seção 7.1](../../07-grafos/conceitos.md) (componentes e número de arestas).

**Testes:** os 2 exemplos oficiais, 400 casos aleatórios com $N, M \le 5$ e $S \le 10$ contra uma BFS em todas as formas de cortar os bolos, de meia em meia unidade, e 4 casos escolhidos à mão, dois deles com $N = 20$. Sem envio ao juiz.

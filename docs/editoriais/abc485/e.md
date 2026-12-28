---
title: "Colorful Route"
description: "Editorial em português de Colorful Route, do AtCoder Beginner Contest 485."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Colorful Route

<!-- editorial:abc485/e -->

## Enunciado resumido

Há $N$ cidades e $M$ estradas de mão única. A estrada $i$ vai de $U_i$ para $V_i$ e tem a cor $C_i$. Queremos ir da cidade $1$ até a cidade $N$ sem usar duas estradas da mesma cor em seguida. Calcule o menor número de estradas percorridas, contando repetições, ou $-1$ se for impossível.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le M \le 2 \cdot 10^5$; $U_i \ne V_i$; $1 \le C_i \le M$. Pode haver várias estradas entre as mesmas cidades.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Por que a BFS comum, que visita cada cidade uma vez, pode errar? O que mais, além da cidade, decide para onde se pode ir?

??? dica "Dica 2"

    A primeira vez que você chega a uma cidade, pela cor $c$, quais estradas de saída continuam proibidas?

??? dica "Dica 3"

    Quantas chegadas em cada cidade realmente trazem algo novo?

## Solução

**Observação 1: o estado é a cidade e a última cor.** As próximas estradas permitidas dependem da cor da última estrada usada. Uma BFS nos pares (cidade, última cor) está correta. São no máximo $M + 1$ pares alcançáveis, porque cada estrada leva a um único par.

**O problema: estados demais na mesma cidade.** Se a cidade $u$ tem muitas entradas de cores diferentes, percorrer todas as saídas para cada uma custa (entradas) $\times$ (saídas). Com $10^5$ de cada, são $10^{10}$ passos.

**Observação 2: bastam duas chegadas.** A BFS processa as chegadas em ordem de distância. Seja $c_1$ a cor da *primeira* chegada em $u$.

-   Na primeira chegada, usamos todas as saídas de cor diferente de $c_1$. Nenhuma chegada futura faz isso mais cedo.

-   Só faltam as saídas de cor $c_1$. Outra chegada pela cor $c_1$ não ajuda. A primeira chegada por uma cor $c_2 \ne c_1$ libera todas elas, e também é a mais cedo possível.

-   Depois disso, cada saída de $u$ já foi usada no melhor momento, e qualquer outra chegada pode ser ignorada.

Assim, cada estrada entra na fila no máximo uma vez, e a lista de saídas de cada cidade é percorrida no máximo duas vezes. No começo, na cidade $1$, a última cor é $0$, que não existe, e todas as saídas são permitidas.

A resposta é a distância da primeira chegada à cidade $N$, com qualquer cor.

!!! exemplo "Exemplo: uma volta necessária"

    O número em cada estrada é a cor dela, e o objetivo é ir de $1$ a $4$:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc485/e-1.svg){ .diagrama }
    </figure>

    | cidade | cor | distância | o que acontece |
    |---|---|---|---|
    | 1 | 0 | 0 | primeira chegada: usa $1 \to 2$ |
    | 2 | 1 | 1 | primeira chegada: usa $2 \to 3$; $2 \to 4$ é da cor $1$ |
    | 3 | 2 | 2 | primeira chegada: usa $3 \to 2$ |
    | 2 | 3 | 3 | segunda chegada, com outra cor: usa $2 \to 4$ |
    | 4 | 1 | 4 | fim: a resposta é $4$ |

    A BFS que visita cada cidade uma vez ignoraria a segunda chegada em $2$ e responderia $-1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Colorful Route"
--8<-- "editoriais/abc485/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Marcar a cidade como visitada na primeira chegada. O caminho ótimo pode passar duas vezes pela mesma cidade.

    -   Aceitar a segunda chegada sem comparar as cores. Se ela vem pela mesma cor $c_1$, não libera nada, e a chegada que importa seria descartada depois.

    -   Guardar os pares (cidade, cor) visitados e, mesmo assim, percorrer todas as saídas em cada par. A resposta está certa, mas o tempo pode ser quadrático.

    -   Na segunda chegada, usar as saídas de cor diferente de $c_2$ em vez das de cor $c_1$. Elas já foram usadas, e a fila cresce à toa.

**No guia:** [Seção 7.2](../../07-grafos/bfs.md). A ideia de aumentar o estado também aparece em [Seção 7.5](../../07-grafos/menor-caminho.md).

**Testes:** os 3 exemplos oficiais, $60000$ grafos aleatórios com $N \le 7$ e $M \le 14$ contra uma BFS que guarda a última estrada usada, e um caso com $M = 2 \cdot 10^5$ em que quase todas as estradas entram ou saem da cidade $2$. Sem envio ao juiz.

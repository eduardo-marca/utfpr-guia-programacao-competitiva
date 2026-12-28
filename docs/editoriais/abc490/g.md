---
title: "Line of 8 Colors"
description: "Editorial em português de Line of 8 Colors, do AtCoder Beginner Contest 490."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Line of 8 Colors

<!-- editorial:abc490/g -->

## Enunciado resumido

Há $N$ pessoas em coordenadas inteiras distintas de uma reta. A pessoa $i$ está em $X_i$ e veste a cor $C_i$, de $1$ a $8$. Cada pessoa pode ir para qualquer coordenada inteira, inclusive negativa, ou ficar onde está. No fim, não pode haver duas pessoas na mesma coordenada, e as pessoas de cada cor devem ocupar coordenadas consecutivas. A ordem das cores é livre. Calcule a menor soma possível das distâncias percorridas.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $0 \le X_i \le 10^9$; $1 \le C_i \le 8$; tempo limite de 6 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva primeiro com uma cor só. Se o bloco começa em $p$, quem vai para onde, e qual é o melhor $p$?

??? dica "Dica 2"

    Com várias cores, os blocos ótimos podem se sobrepor. Em uma solução ótima, o que se pode dizer de um grupo de blocos encostados que tem espaço livre dos dois lados?

??? dica "Dica 3"

    São só $8$ cores. Quantas sequências ordenadas de cores distintas existem? Para cada uma, guarde o melhor lugar do grupo e o custo.

## Solução

**Passo 1: uma cor.** Sejam $x_0 < x_1 < \cdots < x_{m-1}$ as pessoas da cor e $p$ o início do bloco. Cruzar caminhos nunca ajuda, então a pessoa $j$ vai para $p + j$. Com $a_j = x_j - j$, o custo é

$$
\sum_{j} \abs{x_j - (p + j)} = \sum_{j} \abs{a_j - p}.
$$

Essa é a soma das distâncias de $p$ aos valores $a_j$, mínima quando $p$ é uma **mediana** deles. Além disso, ela é convexa em $p$: ao se afastar da mediana, o custo nunca diminui.

**Passo 2: um grupo encostado.** Considere várias cores em uma ordem fixa, cada bloco começando logo depois do anterior. Se o grupo começa em $p$, o bloco de uma cor começa em $p + d$, em que $d$ é o total de pessoas das cores antes dela. O custo dessa cor é $\sum \abs{(a_j - d) - p}$. Logo, o grupo inteiro se comporta como uma cor só, com os valores $a_j - d$ de todas as suas cores, e o melhor $p$ é a mediana deles.

**Passo 3: a solução ótima é feita de grupos na mediana.** Entre as soluções de menor custo, tome aquela com os blocos o mais à esquerda possível, isto é, com a menor soma dos inícios. Divida-a em grupos máximos de blocos encostados. Cada grupo tem pelo menos uma casa livre de cada lado, então pode andar uma casa sem esbarrar em ninguém:

-   andar para a direita não diminui o custo, pois ele já é mínimo;

-   andar para a esquerda *aumenta* o custo. Se não aumentasse, haveria uma solução igualmente boa e mais à esquerda.

Como o custo do grupo é convexo, isso significa que ele está no menor dos seus pontos de mínimo, que é a **mediana inferior**. O lugar de cada grupo fica determinado pela sequência de cores dele, sem depender dos outros grupos.

**Passo 4: enumerar.** Há

$$
\sum_{k=1}^{8} \frac{8!}{(8-k)!} = 109600
$$

sequências de cores distintas. Para cada uma, calculamos uma vez o início $p$ e o custo do grupo. Depois, montamos todas as soluções candidatas: uma ordem das $8$ cores e a escolha de onde cortá-la em grupos. São $8! \cdot 2^7 \approx 5{,}2 \cdot 10^6$. Descartamos a candidata em que um grupo começa antes do fim do anterior. As demais são soluções válidas, e a ótima do passo 3 está entre elas. A resposta é a mais barata.

**Passo 5: a mediana de um grupo, rápido.** Não dá para juntar as listas de cada uma das $109600$ sequências. Mantemos ordenada a lista de cada cor e fazemos busca binária no *valor* de $p$: a mediana inferior é o menor $p$ com pelo menos metade dos valores $\le p$. Para contar, basta uma busca binária por cor. Com somas de prefixo, o custo também sai com uma busca por cor. Um detalhe reduz o intervalo de busca: ao acrescentar uma cor a um grupo, a nova mediana fica entre a do grupo e a da cor.

**Por que as ideias ingênuas falham.** Pôr cada cor na sua mediana dá blocos sobrepostos, como no exemplo. E resolver cada uma das $8! = 40320$ ordens percorrendo as $N$ pessoas custa $8 \cdot 10^9$ passos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    A cor 1 está em $\{1, 9\}$, com $a = (1, 8)$. A cor 2 está em $\{2, 10\}$, com $a = (2, 9)$. Sozinhas, as medianas inferiores são $1$ e $2$, com custo $7$ cada, mas os blocos $[1, 2]$ e $[2, 3]$ se sobrepõem. Restam os grupos:

    -   cor 1 e depois cor 2: os valores são $1, 8$ e $2 - 2, 9 - 2$, isto é, $0, 1, 7, 8$. O início é $1$ e o custo é $1 + 0 + 6 + 7 = 14$;

    -   cor 2 e depois cor 1: os valores são $2, 9$ e $1 - 2, 8 - 2$, isto é, $-1, 2, 6, 9$. O início é $2$ e o custo é $3 + 0 + 4 + 7 = 14$.

    A figura mostra a primeira opção. Os círculos cinza são a cor 1.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc490/g-1.svg){ .diagrama }
    </figure>

    A resposta é $14$. O enunciado mostra outra solução de custo $14$, com a cor 2 em $9$ e $10$. Ela usa a mediana *superior* da cor 2. O passo 3 garante que não é preciso testá-la.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N + C!\,(C \log X \log N + 2^C)}$

**Memória:** $\bigO{N + C!}$

</div>

Aqui, $C = 8$ é o número de cores e $X$, a maior coordenada. O número de sequências é menor que $e \cdot C!$, por isso entra como $\bigO{C!}$. No pior dos quatro casos com $N = 2 \cdot 10^5$ que medimos, o programa levou cerca de $0{,}8$ s.

## Código

```cpp title="Line of 8 Colors"
--8<-- "editoriais/abc490/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o $-j$ em $a_j = x_j - j$. As pessoas vão para posições diferentes, não todas para o mesmo ponto.

    -   Usar a mediana inferior em alguns grupos e a superior em outros. O argumento do passo 3 precisa da mesma escolha em todos; por simetria, a superior também serve.

    -   Juntar dois grupos sobrepostos e manter o início antigo. O grupo novo tem outra mediana.

    -   Supor que $p \ge 0$. Um grupo pode começar em coordenada negativa.

    -   Incluir cores que não aparecem na entrada: a lista delas é vazia e não tem mediana.

    -   Usar `int`: a soma das distâncias chega à ordem de $10^{14}$.

**No guia:** [Seção 4.4.4](../../04-paradigmas/gulosos.md#mediana) (a mediana como ponto de menor soma de distâncias), [Seção 4.2](../../04-paradigmas/backtracking.md) (geração de permutações), [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md) e [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md).

**Testes:** os 3 exemplos oficiais; 1000 casos com $N \le 4$ contra todos os destinos possíveis; 1500 casos com $N \le 24$, sendo 100 com sorteio entre as 8 cores, contra uma DP por conjunto de cores e posição. Com $N = 2 \cdot 10^5$, medimos só o tempo. Sem envio ao juiz.

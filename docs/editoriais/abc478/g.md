---
title: "Division Point Hull"
description: "Editorial em português de Division Point Hull, do AtCoder Beginner Contest 478."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Division Point Hull

<!-- editorial:abc478/g -->

## Enunciado resumido

São dados $N$ pontos $P_1, \ldots, P_N$ e dois inteiros $p < q$. Para cada par $i < j$, seja $Q_{i,j}$ o ponto que divide o segmento $P_iP_j$ na razão $p : q$, isto é, com a distância até $P_i$ valendo $p$ partes e a distância até $P_j$ valendo $q$ partes. Se $P_i = P_j$, então $Q_{i,j} = P_i$.

Calcule a área do fecho convexo de todos os $Q_{i,j}$ e imprima-a como uma fração irredutível: o numerador e o denominador, separados por um espaço.

**Limites:** $2 \le N \le 10^5$; $1 \le p < q \le 10$; coordenadas inteiras de módulo até $10^7$. Tempo limite de 4 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escreva $Q_{i,j}$ em função de $P_i$ e $P_j$. Como trabalhar só com inteiros?

??? dica "Dica 2"

    Esqueça a condição $i < j$ e suponha que $i$ vem de um grupo $E$ e $j$ de um grupo $D$. Quais pontos de cada grupo importam?

??? dica "Dica 3"

    Corte a lista ao meio. Em quais pares o $i$ está de um lado e o $j$ do outro? O que fazer com os que sobram?

## Solução

**Só inteiros.** O ponto que está a $p$ partes de $P_i$ e a $q$ partes de $P_j$ fica mais perto de $P_i$, que tem o peso maior:

$$
Q_{i,j} = \frac{q P_i + p P_j}{p + q}.
$$

Trabalhamos com $R_{i,j} = q P_i + p P_j$, que tem coordenadas inteiras. A figura fica $p + q$ vezes maior em cada direção, e a área, $(p + q)^2$ vezes maior. No fim, basta dividir.

**Dois grupos separados são fáceis.** Suponha que $i$ é qualquer índice de um grupo $E$ e $j$, qualquer índice de um grupo $D$. Os pontos $R_{i,j}$ são todas as somas de um ponto de $qE$ com um ponto de $pD$: a *soma de Minkowski* dos dois conjuntos. O fecho dela é a soma dos fechos,

$$
\mathrm{fecho}(qE + pD) = \mathrm{fecho}(qE) + \mathrm{fecho}(pD).
$$

O motivo é que, em qualquer direção, o ponto mais distante da soma é o mais distante de $qE$ somado ao mais distante de $pD$. As arestas do fecho da soma são as arestas dos dois fechos, juntas e em ordem de ângulo. Dá para montá-lo intercalando as duas listas, como no merge sort: são no máximo $\abs{E} + \abs{D}$ vértices, e não $\abs{E} \cdot \abs{D}$ pontos.

**A ordem $i < j$ pede divisão e conquista.** Corte a lista de pontos ao meio. Os pares com $i$ na metade esquerda e $j$ na direita cumprem $i < j$ e formam dois grupos separados, como acima. Os outros pares estão inteiros numa das metades, e a recursão cuida deles. Cada par $i < j$ é separado por exatamente um corte, então nenhum fica de fora e nenhum par proibido entra.

**Juntar tudo.** Cada corte produz os vértices do seu fecho. Pomos todos numa lista de candidatos e calculamos um último fecho, que é o fecho de todos os $R_{i,j}$. Em cada nível da recursão, os candidatos são no máximo $N$, e há cerca de $\log_2 N$ níveis: no pior caso, menos de $2 \cdot 10^6$ pontos. O fecho de cada trecho, de que os níveis de cima precisam, sai dos fechos das duas metades.

**A fração.** O dobro da área de um polígono com vértices inteiros é inteiro. Se ele vale $D$, a área pedida é

$$
\frac{D}{2 (p + q)^2},
$$

e dividimos os dois termos pelo mdc. Quando todos os pontos estão numa reta, $D = 0$, o mdc é o próprio denominador, e sai `0 1`, como pedido.

**Por que a ideia ingênua falha.** Há $N(N-1)/2 \approx 5 \cdot 10^9$ pares. E não basta usar só os vértices do fecho de todos os $P_i$: por causa da ordem $i < j$, um ponto interno pode ser o melhor parceiro disponível. Com $P = ((0, 0), (1, 1), (4, 0), (0, 4))$, o ponto $P_2$ é interno ao triângulo dos outros três, mas $R_{1,2}$ é um vértice da resposta para $p = 1$ e $q = 2$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Os pontos são $(-2, 4)$, $(1, 1)$, $(-3, -2)$ e $(4, 0)$, com $p = 1$ e $q = 2$, e $R_{i,j} = 2 P_i + P_j$.

    -   *Corte do meio*, com $i \in \{1, 2\}$ e $j \in \{3, 4\}$: os fechos são segmentos, e a soma deles é o paralelogramo $(-7, 6)$, $(-1, 0)$, $(6, 2)$, $(0, 8)$.

    -   *Metade esquerda*: só o par $(1, 2)$, com $R_{1,2} = (-3, 9)$.

    -   *Metade direita*: só o par $(3, 4)$, com $R_{3,4} = (-2, -4)$.

    Na figura, o paralelogramo está tracejado, e o fecho final, em traço grosso.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc478/g-1.svg){ .diagrama }
    </figure>

    O ponto $R_{2,3} = (-1, 0)$ fica dentro. O dobro da área do pentágono é $177$, e a resposta é

    $$
    \frac{177}{2 \cdot 3^2} = \frac{177}{18} = \frac{59}{6}.
    $$

A solução não usa a condição $p < q$: ela funciona para quaisquer pesos positivos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log^2 N}$

**Memória:** $\bigO{N \log N}$

</div>

## Código

```cpp title="Division Point Hull"
--8<-- "editoriais/abc478/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Trocar os pesos. Na razão $p : q$ a partir de $P_i$, quem multiplica $P_i$ é $q$.

    -   Juntar todos os $P_i$ num único fecho e somá-lo com ele mesmo. Isso inclui pares com $i > j$ e com $i = j$.

    -   Usar `int` ou `double`. As coordenadas de $R_{i,j}$ chegam a $1{,}9 \cdot 10^8$, e o dobro da área, a quase $2{,}9 \cdot 10^{17}$: cabe em `long long`, mas passa da precisão exata de um `double`.

    -   Não tratar fechos com um ou dois pontos, que aparecem em todos os níveis de baixo da recursão. Um segmento conta como um polígono de duas arestas, a ida e a volta.

    -   Imprimir `0` com outro denominador quando a área é nula.

**No guia:** [Seção 15.7](../../15-geometria/fecho-convexo.md), sobre o fecho convexo, [Seção 15.9](../../15-geometria/minkowski.md), sobre a soma de Minkowski, [Seção 15.6](../../15-geometria/poligonos.md), sobre áreas, e [Seção 4.5](../../04-paradigmas/divisao-conquista.md).

**Testes:** os 3 exemplos oficiais, 6000 casos aleatórios com $N \le 7$ contra todos os pares, com o fecho achado aresta por aresta, 20 casos com $N = 300$ contra o fecho de todos os pares e 3 casos com $N = 10^5$. Em dois deles, com os pontos num polígono convexo, só o tempo foi medido, abaixo de $0{,}5$ s. Sem envio ao juiz.

---
title: "Gravitational Wave Detector"
description: "Editorial em português de Gravitational Wave Detector, da Final Brasileira de 2022."
problema: https://codeforces.com/gym/104252/problem/G
---

# Gravitational Wave Detector

<!-- editorial:problema -->

## Enunciado resumido

São dados dois polígonos convexos, $P$ e $Q$, que não se tocam, e $N$ pontos. Para cada ponto $C$, diga se é possível escolher um ponto $A$ em $P$ e um ponto $B$ em $Q$, com as bordas incluídas, de modo que $A$, $B$ e $C$ sejam diferentes, estejam em uma mesma reta e um deles fique **exatamente no meio** dos outros dois. As coordenadas de $A$ e $B$ não precisam ser inteiras.

**Limites:** cada polígono tem de $3$ a $10^5$ vértices, em sentido anti-horário e sem três vértices seguidos alinhados; $1 \le N \le 5 \cdot 10^5$ e coordenadas até $10^8$ em módulo. Os limites são os do caderno da prova. O tempo limite está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Separe em três casos, conforme quem fica no meio. Escreva a condição de cada um com uma equação entre os pontos.

??? dica "Dica 2"

    Se $C$ está no meio, $2C = A + B$. Que conjunto formam todas as somas $A + B$?

??? dica "Dica 3"

    Os outros casos ficam $C = 2A - B$ e $C = 2B - A$. Eles também são somas de dois polígonos convexos.

## Solução

**Por que testar pares falha.** $A$ e $B$ podem ser quaisquer pontos dos polígonos, e há infinitos. Precisamos descrever de uma vez **onde** $C$ pode estar.

**Três equações.** O ponto do meio é a média dos outros dois:

| No meio | Equação | Região de $C$ |
|---|---|---|
| $C$ | $2C = A + B$ | $2C \in P + Q$ |
| $A$ | $2A = B + C$ | $C \in 2P + (-Q)$ |
| $B$ | $2B = A + C$ | $C \in 2Q + (-P)$ |

Aqui, $2P$ é o polígono com as coordenadas dobradas, e $-Q$ é $Q$ girado meia volta em torno da origem. Os dois continuam convexos.

A exigência de pontos diferentes se cumpre sozinha: $P$ e $Q$ não se tocam, então $A \ne B$. Com $A \ne B$, o terceiro ponto dado por qualquer uma das equações é diferente dos dois.

**A soma de Minkowski.** O conjunto de todas as somas de um ponto de $P$ com um de $Q$ é também um polígono convexo. As arestas dele são as arestas de $P$ e as de $Q$, juntas e ordenadas pelo ângulo. Cada polígono já tem as suas arestas nessa ordem, então basta intercalar as duas listas, como no *merge sort*. Começamos pelo vértice mais baixo de cada um e, a cada passo, andamos na aresta que vem antes no giro. O sinal do produto vetorial diz qual é. Se as duas são paralelas, andamos nas duas de uma vez.

**Testar cada ponto.** Com as três regiões prontas, cada ponto é testado em cada uma com uma busca binária:

1. desenhe raios do vértice $p_0$ para todos os outros. Eles dividem o polígono em triângulos;
2. ache, com o produto vetorial, entre quais dois raios o ponto está;
3. veja se ele está do lado de dentro da aresta que liga esses dois vértices.

!!! exemplo "Exemplo: o primeiro caso oficial"

    <figure class="figura" markdown="span">
    ![Os triângulos P e Q, as três regiões possíveis para C e os dez pontos do caso oficial. Cinco pontos estão dentro das regiões.](../../assets/figuras/editoriais/problemas/final2022-g.svg){ .diagrama }
    </figure>

    As regiões cinza são os lugares possíveis para $C$. Os círculos são as respostas `Y`, e os $\times$ são as `N`.

    - $C = (6, 6)$ está no meio de $A = (3, 5)$ e $B = (9, 7)$.
    - $C = (15, 8)$ funciona com $B$ no meio: $A = (3, 6)$, $B = (9, 7)$ e $C = 2B - A$.
    - $C = (9, 4)$ está fora das três regiões.

**Tudo com inteiros.** Em vez de dividir a soma por $2$, dobramos $C$. As coordenadas das regiões chegam a $3 \cdot 10^8$, e o produto vetorial fica abaixo de $10^{18}$, que cabe em `long long`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(M_1 + M_2) + N \log(M_1 + M_2)}$

**Memória:** $\bigO{M_1 + M_2 + N}$

</div>

## Código

```cpp title="Gravitational Wave Detector"
--8<-- "editoriais/problemas/final2022-g.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar só o caso em que $C$ está no meio. O enunciado permite qualquer um dos três.

    -   Dividir por $2$ e trabalhar com `double`. Os pontos na borda contam, e o arredondamento pode errar.

    -   Começar a soma por vértices quaisquer. Os dois polígonos precisam começar no mais baixo, com o mesmo desempate.

    -   Deixar três vértices alinhados na soma, por não andar nas duas arestas quando são paralelas.

    -   Usar o teste de ponto em polígono que percorre todas as arestas. Seriam $10^{11}$ passos.

**No guia:** [Seção 15.9](../../15-geometria/minkowski.md) (soma de Minkowski) e [Seção 15.6](../../15-geometria/poligonos.md) (ponto em polígono).

**Testes:** os 2 casos oficiais, 250 pares de polígonos aleatórios com 200 pontos cada, comparando com regiões obtidas pelo fecho convexo das somas de todos os pares de vértices, e um caso com dois polígonos de $10^5$ vértices e $5 \cdot 10^5$ pontos (0,3 s). Sem envio ao juiz.

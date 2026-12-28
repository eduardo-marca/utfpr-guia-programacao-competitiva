---
title: "Narrow Passage"
description: "Editorial em português de Narrow Passage, do AtCoder Beginner Contest 479."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Narrow Passage

<!-- editorial:abc479/f -->

## Enunciado resumido

Há $N$ pessoas em uma reta numérica, em coordenadas distintas. A pessoa $i$ começa em $S_i$. Em uma operação, escolhemos uma pessoa e a movemos uma unidade para a esquerda ou para a direita. Se já houver alguém no destino, as duas trocam de lugar. Imprima o menor número de operações para que cada pessoa $i$ termine em $T_i$.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $0 \le S_i, T_i \le 10^9$; os $S_i$ são distintos entre si, e os $T_i$ também.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma troca move duas pessoas com uma operação só. E um movimento comum: o que troca de lugar com a pessoa?

??? dica "Dica 2"

    Trate as casas vazias como peças. Toda operação passa a ser uma troca entre vizinhos. Qual é o menor número de trocas de vizinhos para levar uma ordem a outra?

??? dica "Dica 3"

    Duas casas vazias nunca trocam entre si. Então a $k$-ésima casa vazia do começo é a $k$-ésima do final. Conte as inversões de dois tipos: pessoa com pessoa e pessoa com casa vazia.

## Solução

**Observação 1: tudo é troca de vizinhos.** Chamamos cada casa vazia de *buraco* e imaginamos que o buraco também é uma peça. Mover uma pessoa para uma casa vazia é trocá-la com o buraco vizinho. Mover para uma casa ocupada é trocá-la com a pessoa vizinha. Toda operação é uma troca de duas peças vizinhas, e a única troca que não podemos fazer é entre dois buracos.

**Observação 2: os buracos mantêm a ordem.** Como dois buracos nunca trocam entre si, a ordem deles é sempre a mesma. Isso define o destino de cada um: contando a partir da coordenada $0$, o $k$-ésimo buraco do começo é o $k$-ésimo do final. Os que estão antes de $0$ ou depois de $10^9$ não precisam sair do lugar.

**Observação 3: a resposta é o número de inversões.** Agora cada peça tem um destino conhecido. Uma *inversão* é um par de peças que começa em uma ordem e deve terminar na ordem contrária.

-   *Não dá para fazer com menos.* Uma troca de vizinhos só muda a ordem relativa daquele par, então elimina no máximo uma inversão.

-   *Dá para fazer com exatamente isso.* Enquanto há inversões, existe um par de vizinhos invertido, como na ordenação por trocas. Esse par não é de dois buracos, porque buracos nunca ficam invertidos. Logo a troca é permitida, e ela elimina uma inversão.

**Contar as inversões.** Há dois tipos:

-   *Pessoa com buraco.* Seja $p_i$ o número de pessoas à esquerda da pessoa $i$ no começo, e $p'_i$ no final. À esquerda dela, a partir da coordenada $0$, há $S_i - p_i$ buracos no começo e $T_i - p'_i$ no final. Como os buracos estão em ordem, ela cruza exatamente

    $$
    \abs{(S_i - p_i) - (T_i - p'_i)}
    $$

    buracos.

-   *Pessoa com pessoa.* São os pares com $S_i < S_j$ e $T_i > T_j$. É a contagem clássica de inversões, feita com uma Fenwick tree ou com merge sort.

A resposta é a soma dos dois tipos.

**Por que a ideia ingênua falha.** É natural somar as distâncias $\abs{S_i - T_i}$ e descontar $1$ por par que se cruza, já que uma troca adianta duas pessoas. No primeiro exemplo, isso dá $7 - 3 = 4$, e a resposta é $6$. O desconto falha quando as duas pessoas vão para o mesmo lado: a troca adianta uma e *atrasa* a outra.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $S = (4, 2, 5)$ e $T = (3, 4, 1)$. Os números são as pessoas, e $a$ e $b$ são os dois buracos entre $1$ e $5$.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc479/f-1.svg){ .diagrama }
    </figure>

    | pessoa | $S_i - p_i$ | $T_i - p'_i$ | buracos cruzados | quais |
    |---|---|---|---|---|
    | 1 | $4 - 1 = 3$ | $3 - 1 = 2$ | 1 | $b$ |
    | 2 | $2 - 0 = 2$ | $4 - 2 = 2$ | 0 | — |
    | 3 | $5 - 2 = 3$ | $1 - 0 = 1$ | 2 | $a$ e $b$ |

    As contas da tabela incluem o buraco da coordenada $0$, que está à esquerda de todos nos dois momentos. São $3$ cruzamentos com buracos. Entre pessoas, a ordem passa de $2, 1, 3$ para $3, 1, 2$, e os três pares se invertem. O total é $3 + 3 = 6$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Narrow Passage"
--8<-- "editoriais/abc479/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Guardar a resposta em `int`. Ela chega a cerca de $2 \cdot 10^{14}$.

    -   Esquecer de descontar as pessoas em $S_i - p_i$. Sem isso, a conta volta a ser a soma das distâncias.

    -   Usar a coordenada como índice da Fenwick tree. Os valores vão até $10^9$; o código usa os postos, de $0$ a $N - 1$.

    -   Contar as inversões na ordem da entrada. A ordem que importa é a das posições iniciais: primeiro ordenamos por $S_i$, depois contamos as inversões dos postos finais.

**No guia:** [Seção 5.4](../../05-estruturas-de-dados/fenwick.md), que conta inversões em um exemplo, e [Seção 4.5](../../04-paradigmas/divisao-conquista.md), com a versão por merge sort.

**Testes:** os 3 exemplos oficiais, 1500 casos com $N \le 4$ e coordenadas até $6$ contra uma BFS em todas as configurações, e um caso com $N = 2 \cdot 10^5$ de resposta conhecida. Sem envio ao juiz.

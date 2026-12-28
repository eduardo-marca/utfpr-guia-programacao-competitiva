---
title: "Yet Another Black Cell Problem"
description: "Editorial em português de Yet Another Black Cell Problem, do Codeforces Round 1130 (Div. 2)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Yet Another Black Cell Problem

<!-- editorial:cf2272/c -->

## Enunciado resumido

Uma fita tem células numeradas de $0$ a $10^9$, todas brancas. É dada uma lista crescente $a_1 < \cdots < a_n$ de células que devem ficar pretas. Além delas, podemos escolher no máximo $x$ outras células para ficarem pretas também. As demais devem terminar brancas.

Uma operação escolhe duas células distintas, a distância no máximo $k$, e pinta as duas de preto, seja qual for a cor delas. As operações são ilimitadas. Calcule o menor $k$ com que é possível chegar ao resultado.

**Limites:** até $10^4$ casos de teste; $2 \le n \le 2 \cdot 10^5$; $0 \le x \le n$; $0 \le a_i \le 10^9$; a soma dos $n$ é no máximo $2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Fixe o conjunto final de células pretas. Que condição cada uma precisa cumprir para que as operações com um dado $k$ funcionem?

??? dica "Dica 2"

    Se um $k$ serve, um maior também serve. Então basta saber responder: com este $k$, quantas células extras são necessárias?

??? dica "Dica 3"

    Uma célula extra consegue ajudar quantas células isoladas? Quando ela ajuda duas?

## Solução

**Observação 1: cada célula precisa de uma companheira.** Uma célula só é pintada junto de outra a distância no máximo $k$, e a outra também fica preta. Reciprocamente, se toda célula do conjunto final tem outra do conjunto a distância no máximo $k$, basta uma operação para cada uma. A ordem e a cor anterior não importam.

**Observação 2: busca binária em $k$.** Aumentar $k$ só facilita. Para cada $k$, calculamos o menor número de células extras e o comparamos com $x$.

**Contando as extras.** Chame $a_i$ de *isolada* se as duas vizinhas na lista estão a distância maior que $k$. Cada isolada precisa de uma extra por perto, e uma extra pode servir a duas isoladas quando cabe entre elas: isso exige que sejam vizinhas na lista e que a distância seja no máximo $2k$. Três ela não atende, porque duas ficariam do mesmo lado, a menos de $k$ uma da outra.

Percorremos a lista da esquerda para a direita. Ao achar uma isolada, gastamos uma extra. Se a próxima também é isolada e está a distância no máximo $2k$, a mesma extra atende as duas, e pulamos a próxima.

**Por que o guloso está correto.** A primeira isolada precisa de uma extra de qualquer jeito, e a única outra que essa extra pode atender é a seguinte. Atender as duas nunca é pior do que atender só a primeira.

**Há lugar para a extra?** Sim. Ao lado de uma isolada há um espaço maior que $k \ge 1$, então a célula vizinha a ela está livre. Entre duas isoladas a distância $d$, com $k < d \le 2k$, a célula $a_i + k$ fica a $k$ da primeira e a $d - k \le k$ da segunda. E a extra já tem companheira: a própria célula que ela atende.

**Por que a ideia ingênua falha.** É tentador repetir $x$ vezes “divida o maior espaço ao meio”. Mas o que importa não é o tamanho do espaço, e sim se as células dos dois lados estão isoladas. Um espaço enorme entre duas células que já têm companheira não custa nada.

!!! exemplo "Exemplo: quarto caso do exemplo oficial"

    A lista é $0, 6, 8, 10, 13, 14, 16, 19, 25, 31$, com $x = 2$. Para $k = 3$, as isoladas são $0$, $25$ e $31$. A distância de $25$ a $31$ é $6 = 2 \cdot 3$, e uma extra em $28$ atende as duas. Com outra em $1$ para a célula $0$, usamos exatamente $2$. Na figura, as extras são os círculos brancos e as isoladas têm contorno grosso.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/cf2272/c-1.svg){ .diagrama }
    </figure>

    Para $k = 2$, as isoladas são $0$, $19$, $25$ e $31$. As distâncias entre elas são de pelo menos $6 > 4$, e seriam necessárias $4$ extras. A resposta é $3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \log A}$

**Memória:** $\bigO{n}$

</div>

Aqui, $A = 10^9$ é o tamanho da fita.

## Código

```cpp title="Yet Another Black Cell Problem"
--8<-- "editoriais/cf2272/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Gastar uma extra por isolada, sem notar que a mesma pode servir a duas. Em $a = (1, 3)$ com $x = 1$, a resposta passaria de $1$ para $2$.

    -   Reaproveitar a mesma extra em cadeia. Depois de atender $a_i$ e $a_{i+1}$, ela não serve a $a_{i+2}$, mesmo que a distância entre as duas últimas seja no máximo $2k$.

    -   Descuidar do tamanho dos inteiros: $2k$ e a soma `lo + hi` chegam a $2 \cdot 10^9$, perto do limite de um `int` ($2^{31} - 1$). Com um limite inicial maior na busca, já haveria overflow. Usar `long long` evita a conta.

    -   Começar a busca em $k = 0$. As duas células da operação são distintas, então $k \ge 1$.

    -   Tratar a primeira e a última célula como se tivessem vizinhas dos dois lados.

**No guia:** [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md) (busca binária na resposta) e [Seção 4.4](../../04-paradigmas/gulosos.md).

**Testes:** o exemplo oficial, todos os conjuntos de pelo menos duas células em $0, \ldots, 9$, para todo $x$, contra todas as escolhas de extras em $0, \ldots, 11$, e a lista $0, 10^9$ com $x \le 2$. Sem envio ao juiz.

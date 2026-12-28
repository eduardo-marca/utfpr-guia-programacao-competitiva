---
title: "Wildcard Construction"
description: "Editorial em português de Wildcard Construction, do AtCoder Beginner Contest 484."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Wildcard Construction

<!-- editorial:abc484/g -->

## Enunciado resumido

São dados três textos $S$, $X$ e $Y$ formados por `0`, `1` e `?`. Um texto binário é *bom* se pode ser obtido assim: juntamos cópias de $X$ e de $Y$ em qualquer ordem, sem dois $Y$ seguidos, e trocamos cada `?` do resultado por `0` ou `1`. Cada `?` é trocado de forma independente, mesmo em cópias do mesmo bloco.

Conte quantos textos bons diferentes podem ser obtidos trocando cada `?` de $S$ por `0` ou `1`. Dê a resposta módulo $998244353$.

**Limites:** $1 \le \abs{S} \le 2000$; $1 \le \abs{X}, \abs{Y} \le 8$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Suponha que $S$ não tem `?`. Como decidir se ele é bom, lendo um caractere por vez?

??? dica "Dica 2"

    Um mesmo texto pode ser dividido em blocos de várias maneiras. O que uma DP que escolhe os blocos conta a mais?

??? dica "Dica 3"

    Leia o texto acompanhando *todas* as divisões possíveis ao mesmo tempo. Dentro de um bloco, há no máximo $\abs{X} + \abs{Y} \le 16$ situações.

## Solução

**A DP natural conta demais.** A primeira ideia é uma DP por posição que escolhe o próximo bloco e multiplica pelas trocas possíveis. Ela conta pares (texto, divisão em blocos), e não textos. Com $S = \texttt{??}$ e $X = Y = \texttt{?}$, as divisões permitidas são $XX$, $XY$ e $YX$, e cada uma aceita os $4$ textos. A DP daria $12$, mas a resposta é $4$.

**Reconhecer um texto fixo.** Lendo o texto da esquerda para a direita, uma divisão em andamento está sempre em uma destas situações:

-   $x_a$: dentro de um bloco $X$, com $a$ caracteres já lidos, $0 \le a < \abs{X}$;

-   $y_b$: dentro de um bloco $Y$, com $b$ caracteres já lidos, $0 \le b < \abs{Y}$.

Em $x_a$, o próximo caractere precisa combinar com a posição $a$ de $X$ (contada a partir de $0$), e passamos a $x_{a+1}$. Ao completar um $X$, podemos começar qualquer bloco, e as situações são $x_0$ e $y_0$. Ao completar um $Y$, só podemos começar um $X$, e a situação é $x_0$. Com $y$ é análogo.

Como há várias divisões possíveis, guardamos o *conjunto* de todas as situações em que alguma delas pode estar. Ele começa em $\{x_0, y_0\}$, e cada caractere leva um conjunto a exatamente um outro. O texto é bom se o conjunto final contém $x_0$, pois isso só ocorre quando um bloco acabou de terminar.

**Contar os textos.** Seja $\mathit{dp}[C]$ a quantidade de textos do prefixo já lido que levam ao conjunto $C$. Para cada caractere de $S$, tentamos `0` e `1`, ou só o que está escrito, e somamos $\mathit{dp}[C]$ no conjunto seguinte. Cada texto percorre um único caminho de conjuntos, então é contado exatamente uma vez. A resposta é a soma dos $\mathit{dp}[C]$ finais com $x_0 \in C$.

**Quantos conjuntos há.** São no máximo $2^{16} = 65536$, e cada um cabe em uma máscara de bits. Com $\abs{S} = 2000$ e dois caracteres, são menos de $2{,}7 \cdot 10^8$ transições muito simples, com muitos conjuntos que nunca aparecem. Avançar o conjunto inteiro também é rápido: um `&` descarta as situações que não aceitam o caractere, e um deslocamento avança as outras. Só o fim de cada bloco é tratado à parte.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $S = \texttt{?0??11?1?}$, $X = \texttt{0?1}$ e $Y = \texttt{?1?}$, a DP passa por estes conjuntos. O conjunto vazio, que não tem mais volta, foi omitido:

    | Lido | Conjuntos e quantidade de textos |
    |---|---|
    | (início) | $\{x_0, y_0\}$: 1 |
    | `?` | $\{y_1\}$: 1, $\{x_1, y_1\}$: 1 |
    | `0` | $\{x_2\}$: 1 |
    | `?` | $\{x_0, y_0\}$: 1 |
    | `?` | $\{y_1\}$: 1, $\{x_1, y_1\}$: 1 |
    | `1` | $\{y_2\}$: 1, $\{x_2, y_2\}$: 1 |
    | `1` | $\{x_0\}$: 1, $\{x_0, y_0\}$: 1 |
    | `?` | $\{x_1\}$: 1, $\{y_1\}$: 1, $\{x_1, y_1\}$: 1 |
    | `1` | $\{x_2\}$: 1, $\{y_2\}$: 1, $\{x_2, y_2\}$: 1 |
    | `?` | $\{x_0\}$: 3, $\{x_0, y_0\}$: 2 |

    Na última linha, os dois conjuntos contêm $x_0$, e a resposta é $3 + 2 = 5$. Repare em $\{x_2, y_2\}$, na linha anterior: o texto tem duas divisões em andamento, mas conta como um só.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\abs{S} \cdot 2^{\abs{X} + \abs{Y}}}$

**Memória:** $\bigO{2^{\abs{X} + \abs{Y}}}$

</div>

## Código

```cpp title="Wildcard Construction"
--8<-- "editoriais/abc484/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Somar sobre as divisões em blocos, como na DP do começo da solução.

    -   Ligar $y_0$ depois de um $Y$, o que permitiria dois $Y$ seguidos.

    -   Deixar o último bit de $X$ passar para o primeiro de $Y$ no deslocamento. É preciso retirar os bits de fim de bloco antes.

    -   Aceitar qualquer conjunto não vazio no fim. Se $x_0$ não está nele, o último bloco ficou incompleto.

**No guia:** [Seção 14.3.2](../../14-strings/kmp.md#subconjuntos), sobre a *construção de subconjuntos*, em que cada estado da DP é um conjunto de situações. A base está em [Seção 6.5](../../06-programacao-dinamica/bitmask.md), sobre DP com máscaras, e [Seção 14.3](../../14-strings/kmp.md), que usa um autômato como estado de uma DP.

**Testes:** os 3 exemplos oficiais, 4000 casos aleatórios com $\abs{S} \le 10$ contra a definição e 2 casos com $\abs{S} = 2000$ (em um deles, só o tempo foi medido, abaixo de $0{,}3$ s). Sem envio ao juiz.

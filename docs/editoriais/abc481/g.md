---
title: "Half-Baked"
description: "Editorial em português de Half-Baked, do AtCoder Beginner Contest 481."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Half-Baked

<!-- editorial:abc481/g -->

## Enunciado resumido

Vamos assar $N$ panquecas. A $i$-ésima sai com tamanho $A_i$ ou $B_i$, cada um com probabilidade $1/2$, sem depender das outras. Depois, empilhamos todas em ordem crescente de tamanho, com a menor no topo. Seja $f(k)$ o valor esperado do tamanho da $k$-ésima panqueca a partir do topo. Para cada $k$ de $1$ a $N$, calcule $f(k) \cdot 2^N \bmod 998244353$.

**Limites:** $1 \le N \le 120000$; $1 \le A_i < B_i < 998244353$; tempo limite de 4 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    $f(k) \cdot 2^N$ é a soma da $k$-ésima panqueca em todos os $2^N$ resultados. Troque o tamanho $s$ por uma contagem: há exatamente $s$ inteiros $t \ge 0$ com $t < s$.

??? dica "Dica 2"

    Fixe $t$. Quando a $k$-ésima panqueca passa de $t$? Escreva um polinômio que conte os resultados pelo número de panquecas de tamanho até $t$.

??? dica "Dica 3"

    Esse polinômio tem sempre a forma $c \cdot x^p (1+x)^q$. Ao passar de uma faixa de valores de $t$ para a próxima, $p$ e $q$ mudam só $1$. Como somar muitos termos vizinhos aproveitando o que eles têm em comum?

## Solução

**Passo 1: trocar tamanhos por limites.** Um tamanho $s$ é igual ao número de inteiros $t$ com $0 \le t < s$. Somando em todos os resultados,

$$
f(k) \cdot 2^N = \sum_{t \ge 0} \unicode{35}\{\text{resultados em que a $k$-ésima
panqueca é maior que } t\}.
$$

A $k$-ésima é maior que $t$ exatamente quando *menos de $k$* panquecas têm tamanho até $t$. Isso também vale com empates, e a ordenação sumiu do problema.

**Passo 2: um limite fixo.** Para um $t$ dado, cada panqueca está em uma de três situações:

| Situação | Tamanho até $t$? | Fator |
|---|---|---|
| $t < A_i$ | nunca | $2$ |
| $A_i \le t < B_i$ | em 1 de 2 casos | $1 + x$ |
| $B_i \le t$ | sempre | $2x$ |

O expoente de $x$ conta as panquecas de tamanho até $t$. Se há $q$ panquecas na segunda situação e $p$ na terceira, o produto dos fatores é

$$
2^{N-q}\, x^p (1+x)^q,
$$

e o coeficiente de $x^i$ é o número de resultados com exatamente $i$ panquecas de tamanho até $t$.

**Passo 3: juntar os limites em faixas.** Os números $p$ e $q$ só mudam quando $t$ passa por algum $A_i$ ou $B_i$. Ordenamos esses $2N$ valores. Eles criam $2N$ faixas, a primeira começando em $0$. Se a faixa $j$ tem comprimento $\ell_j$, definimos

$$
P(x) = \sum_j w_j\, x^{p_j} (1+x)^{q_j}, \qquad
w_j = \ell_j \cdot 2^{N - q_j}.
$$

Para $t$ a partir do maior $B_i$, todas as panquecas têm tamanho até $t$, e não há mais nada a somar. A resposta para $k$ é a soma dos coeficientes de $x^0, x^1, \ldots, x^{k-1}$ em $P$. Uma soma de prefixo dá todas as respostas.

**Passo 4: somar os termos com divisão e conquista.** Expandir cada um dos $2N$ termos custa até $N$ operações por termo, cerca de $2{,}9 \cdot 10^{10}$ no total. O que ajuda é que termos vizinhos são parecidos: ao passar por um $A_i$, $q$ aumenta $1$; ao passar por um $B_i$, $p$ aumenta $1$ e $q$ diminui $1$.

Guardamos a soma de um trecho de faixas com a parte comum em evidência:

$$
x^{p} (1+x)^{q} \cdot R(x),
$$

em que $p$ e $q$ são os menores expoentes do trecho. Para juntar dois trechos vizinhos, tomamos o menor $p$ e o menor $q$ dos dois, passamos a sobra de cada um para dentro do seu $R$ e somamos. A sobra em $x$ é só um deslocamento. A sobra em $1 + x$ é uma multiplicação por $(1+x)^e = \sum_i \binom{e}{i} x^i$, feita com a NTT. Só um dos lados precisa dela, porque o outro já tem o menor $q$.

**Por que é rápido.** Falta ver que $R$ é pequeno. Num trecho de $L$ faixas há $L - 1$ eventos. O grau de $R$ é o maior valor de $(p_j - p) + (q_j - q)$ entre as faixas $j$ do trecho. A primeira parcela conta os $B$ antes de $j$. A segunda compara $q_j$ com o menor $q$ do trecho:

-   se o menor está antes de $j$, a diferença é no máximo o número de $A$ entre os dois;

-   se está depois, é no máximo o número de $B$ entre os dois.

Nos dois casos, contamos eventos diferentes do trecho, e o grau é no máximo $L - 1$. Cada nível da recursão trabalha então com polinômios de tamanho total $\bigO{N}$, e a NTT custa $\bigO{N \log N}$ por nível.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    As panquecas são $(1000, 3000)$, $(5000, 8000)$ e $(2000, 9000)$.

    | Faixa de $t$ | $p$ | $q$ | $w$ | Termo expandido |
    |---|---|---|---|---|
    | $[0, 1000)$ | 0 | 0 | $1000 \cdot 8$ | $8000$ |
    | $[1000, 2000)$ | 0 | 1 | $1000 \cdot 4$ | $4000 + 4000x$ |
    | $[2000, 3000)$ | 0 | 2 | $1000 \cdot 2$ | $2000 + 4000x + 2000x^2$ |
    | $[3000, 5000)$ | 1 | 1 | $2000 \cdot 4$ | $8000x + 8000x^2$ |
    | $[5000, 8000)$ | 1 | 2 | $3000 \cdot 2$ | $6000x + 12000x^2 + 6000x^3$ |
    | $[8000, 9000)$ | 2 | 1 | $1000 \cdot 4$ | $4000x^2 + 4000x^3$ |

    A soma é $P(x) = 14000 + 22000x + 26000x^2 + 10000x^3$. As respostas são os prefixos $14000$, $14000 + 22000 = 36000$ e $36000 + 26000 = 62000$. O coeficiente de $x^3$ não entra em nenhuma, porque com três panquecas até $t$ nenhuma passa de $t$.

    Um exemplo de junção: as faixas quatro e cinco formam $x(1+x) \cdot \bigl[8000 + 6000(1+x)\bigr] = x(1+x) \cdot (14000 + 6000x)$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log^2 N}$

**Memória:** $\bigO{N}$

</div>

No pior dos quatro casos com $N = 120000$ que medimos, o programa levou cerca de $0{,}3$ s.

## Código

```cpp title="Half-Baked"
--8<-- "editoriais/abc481/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Pôr em evidência os expoentes da *primeira* faixa do trecho, em vez dos menores. O $q$ pode diminuir, e sobraria uma divisão por $1 + x$.

    -   Esquecer a primeira faixa, de $0$ até o menor $A_i$.

    -   Somar até $x^k$. São *menos* de $k$ panquecas até $t$: a soma para em $x^{k-1}$.

**No guia:** Seções [12.7](../../12-matrizes-e-polinomios/ntt.md), [4.5](../../04-paradigmas/divisao-conquista.md) e [11.2](../../11-combinatoria-e-probabilidade/binomiais.md).

**Testes:** os 3 exemplos oficiais; 1000 casos com $N \le 8$ contra os $2^N$ resultados; 20 casos com $N < 200$ contra uma DP por limite $t$; dois casos com $N = 120000$ e resposta conhecida. Sem envio ao juiz.

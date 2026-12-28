---
title: "Mod M Divisor"
description: "Editorial em português de Mod M Divisor, do AtCoder Beginner Contest 482."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Mod M Divisor

<!-- editorial:abc482/f -->

## Enunciado resumido

São dados $N$ e $M$. Para cada $k = 0, 1, \ldots, M - 1$, encontre o menor inteiro *positivo* $t$ tal que $N^t$ tenha algum divisor positivo $x$ com $x \equiv k \pmod M$, ou imprima $-1$ se nenhum $t$ servir.

**Limites:** $1 \le N \le 10^{14}$; $1 \le M \le 4 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Que relação existe entre os divisores de $N^t$ e os de $N$? Pense nos expoentes dos primos.

??? dica "Dica 2"

    Só o resto módulo $M$ interessa. Dá para ver os restos como vértices de um grafo?

??? dica "Dica 3"

    $N$ pode ter milhares de divisores, e são arestas demais. Escolher um divisor é escolher um expoente para cada primo: faça uma escolha por vez.

## Solução

**Observação 1: um divisor de $N^t$ é um produto de $t$ divisores de $N$.** Escreva $N = p_1^{a_1} \cdots p_w^{a_w}$. Um divisor de $N^t$ tem, em cada primo, um expoente entre $0$ e $t \cdot a_i$. Esse expoente pode ser repartido em $t$ parcelas de até $a_i$, e cada conjunto de parcelas forma um divisor de $N$. A volta é imediata.

**O grafo.** Os vértices são os restos módulo $M$. De cada resto $r$ sai uma aresta para $r \cdot d \bmod M$, para cada divisor $d$ de $N$. Então $t$ é o número de passos para ir de $1$ até $k$: é uma BFS.

**Por que a BFS direta falha.** Um número até $10^{14}$ pode ter $17280$ divisores. Com $4 \cdot 10^5$ restos, são quase $7 \cdot 10^9$ arestas.

**Observação 2: um primo por vez.** Escolher $d$ é escolher um expoente $j$ entre $0$ e $a_i$ para cada primo. Dividimos cada passo da BFS em $w$ etapas: na etapa $i$, multiplicamos por $p_i^0, p_i^1, \ldots, p_i^{a_i}$. Um estado passa a ser o par (resto, etapa), e de cada um saem só $a_i + 1$ arestas. A soma dos $a_i + 1$ é no máximo $47$ para $N \le 10^{14}$, valor atingido por $2^{46}$. O total cai para menos de $2 \cdot 10^7$ arestas.

**Cada estado é visitado uma vez.** Chamamos de rodada $t$ a escolha do $t$-ésimo divisor. Se um resto já passou pela etapa $i$ numa rodada anterior, tudo o que se obtém dele já foi obtido antes. Por isso, basta levar adiante os estados *novos*. A primeira rodada em que um resto termina a última etapa é a resposta dele.

Quando uma rodada não traz nenhum resto novo, as próximas também não trarão, e os que faltam ficam com $-1$. O número de rodadas pode ser grande: com $N = 2$ e $M = 399989$, a maior resposta é $399987$. Isso não é problema, porque o custo depende dos estados novos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $N = 6 = 2 \cdot 3$ e $M = 7$, cada rodada tem duas etapas. A tabela mostra os restos novos em cada momento:

    | Rodada | Novos no início | Depois do primo 2 | Depois do primo 3 |
    |---|---|---|---|
    | $1$ | $1$ | $1, 2$ | $1, 2, 3, 6$ |
    | $2$ | $1, 2, 3, 6$ | $3, 4, 5, 6$ | $4, 5$ |
    | $3$ | $4, 5$ | nenhum | nenhum |

    Na rodada 2, o $4$ vem de $2 \cdot 2$, e o $5$ vem de $6 \cdot 2 = 12$. Os restos $1, 2, 3, 6$ têm resposta $1$, e os restos $4, 5$ têm resposta $2$. O resto $0$ nunca aparece, porque $7$ não divide nenhuma potência de $6$: a resposta dele é $-1$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt{N} + M \textstyle\sum (a_i + 1)}$

**Memória:** $\bigO{M w}$

</div>

Aqui, $w \le 12$ é o número de primos distintos de $N$.

## Código

```cpp title="Mod M Divisor"
--8<-- "editoriais/abc482/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Responder $0$ para $k = 1$. O enunciado pede $t$ positivo, e a resposta é $1$.

    -   Fazer uma BFS que multiplica por um primo de cada vez, contando passos. Ela mede o total de fatores, e não $t$: com $N = 6$, o divisor $6$ usa dois primos, mas $t = 1$.

    -   Parar o laço de $j$ ao achar um resto já visto. Os expoentes seguintes ainda podem levar a restos novos.

    -   Esquecer $M = 1$, em que o único resto é $0$ e a resposta é $1$. Por isso o código começa em `1 % m`.

    -   Multiplicar sem reduzir $p$ antes: $p$ pode chegar a $10^{14}$, e o produto por um resto não caberia em `long long`.

**No guia:** Seções [10.5](../../10-teoria-dos-numeros/fatoracao.md), [7.2](../../07-grafos/bfs.md) e [10.3](../../10-teoria-dos-numeros/modular.md).

**Testes:** os 3 exemplos oficiais, todos os casos com $N \le 150$ e $M \le 25$ e três casos médios, contra a multiplicação direta por todos os divisores. Em dez casos grandes, com $M$ perto de $4 \cdot 10^5$, o programa levou menos de $0{,}2$ s na máquina de teste. Sem envio ao juiz.

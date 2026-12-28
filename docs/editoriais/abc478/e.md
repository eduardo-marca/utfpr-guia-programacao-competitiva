---
title: "lt and le"
description: "Editorial em português de lt and le, do AtCoder Beginner Contest 478."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# lt and le

<!-- editorial:abc478/e -->

## Enunciado resumido

Procure uma sequência $A$ de $N$ inteiros, todos entre $1$ e $N$, que satisfaça $Q$ condições. A condição $(t_i, u_i, v_i)$ exige $A_{u_i} \le A_{v_i}$ se $t_i = 0$ e $A_{u_i} < A_{v_i}$ se $t_i = 1$. Imprima `Yes` e uma sequência qualquer que sirva ou, se não há nenhuma, `No`.

**Limites:** $1 \le N, Q \le 2 \cdot 10^5$; $t_i \in \{0, 1\}$; $1 \le u_i, v_i \le N$ (pode ser $u_i = v_i$).

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Desenhe uma seta de $u$ para $v$ em cada condição. O que um ciclo de setas diz sobre os valores dos vértices dele?

??? dica "Dica 2"

    Se todas as condições fossem “menor que”, que ordem dos vértices resolveria o problema?

??? dica "Dica 3"

    Junte num só bloco os vértices que são obrigados a ser iguais. O que sobra é um grafo sem ciclos.

## Solução

**Condições como grafo.** Cada condição vira um arco $u \to v$, que diz que o valor não diminui de $u$ para $v$. Os arcos com $t = 1$ dizem mais: o valor aumenta.

**O que os ciclos obrigam.** Percorrendo um ciclo, o valor nunca diminui e volta ao ponto de partida. Então todos os vértices do ciclo têm o mesmo valor. O mesmo vale para uma *componente fortemente conexa* inteira, em que cada vértice alcança todos os outros. Se um arco com $t = 1$ liga dois vértices da mesma componente, ele exige que um valor seja menor que ele mesmo, e a resposta é `No`. Isso inclui o caso $u = v$.

**Nos outros casos, sempre há resposta.** Trocando cada componente por um único vértice, sobra um grafo sem ciclos, que tem ordem topológica. Numeramos as componentes de $1$ a $C$ nessa ordem e damos a cada vértice o número da sua componente. Conferindo:

-   um arco dentro de uma componente tem $t = 0$, e os dois valores são iguais;

-   um arco entre componentes diferentes vai de um número menor para um maior, e serve tanto para $t = 0$ quanto para $t = 1$;

-   como há no máximo $N$ componentes, os valores ficam entre $1$ e $N$.

Não é preciso procurar os menores valores possíveis. A numeração usa valores diferentes até quando a condição aceitaria iguais, e isso não atrapalha.

**Achar as componentes já em ordem.** O algoritmo de Kosaraju faz duas buscas em profundidade. A primeira anota a ordem em que os vértices terminam. A segunda percorre o grafo com os arcos invertidos, começando pelos que terminaram por último, e cada busca dela encontra uma componente. Elas saem em ordem topológica, então o contador de componentes já é a resposta.

**Por que a ideia ingênua falha.** Começar com tudo igual a $1$ e aumentar valores até que as condições valham pode repassar todas as condições até $N$ vezes, com $N \cdot Q = 4 \cdot 10^{10}$ passos. E a ordem topológica direta, sem juntar as componentes, trava nos ciclos de “menor ou igual”, que são permitidos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Os arcos cheios têm $t = 0$, e os tracejados, $t = 1$.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc478/e-1.svg){ .diagrama }
    </figure>

    Os vértices $1$ e $4$ formam um ciclo e precisam ter o mesmo valor. As outras componentes têm um vértice só, e nenhum arco tracejado fica dentro de uma componente: a resposta é `Yes`. O código encontra as componentes na ordem $\{1, 4\}, \{3\}, \{5\}, \{2\}, \{6\}, \{7\}$ e imprime $A = (1, 4, 2, 1, 3, 5, 6)$. Nesse caso, a resposta coincide com a do enunciado, mas outra ordem topológica daria uma sequência diferente e também aceita.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N + Q}$

</div>

## Código

```cpp title="lt and le"
--8<-- "editoriais/abc478/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Responder `No` sempre que há um ciclo. Um ciclo só com “menor ou igual” é possível.

    -   Esquecer o arco de um vértice para ele mesmo. Com $t = 1$, a resposta é `No`; com $t = 0$, a condição não diz nada.

    -   Usar as componentes do algoritmo de Tarjan sem inverter a numeração: lá, elas saem na ordem topológica *inversa*.

    -   Esquecer que uma busca recursiva pode ter profundidade $2 \cdot 10^5$.

**No guia:** [Seção 7.7](../../07-grafos/scc.md), sobre componentes fortemente conexas, e [Seção 7.4](../../07-grafos/topologica.md), sobre ordem topológica.

**Testes:** como há várias respostas, um verificador confere cada condição da sequência impressa. Ele passou nos 3 exemplos oficiais, em 5000 casos aleatórios com $N \le 5$, em que a existência foi comparada com todas as sequências possíveis, e em 3 casos com $N = 2 \cdot 10^5$. Sem envio ao juiz.

---
title: "Order Statistics on the Graph"
description: "Editorial em português de Order Statistics on the Graph, do Educational Codeforces Round 196."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Order Statistics on the Graph

<!-- editorial:cf2283/g -->

## Enunciado resumido

Um grafo dirigido tem $n$ vértices e $m$ arestas, sem arestas repetidas, mas talvez com laços. Todo vértice tem pelo menos uma aresta de entrada. Para cada vértice $v$ é dado $k_v$, de $1$ até o número de arestas que entram em $v$.

Cada vértice guarda um número. A cada segundo, todos são atualizados ao mesmo tempo: o novo número de $v$ é o $k_v$-ésimo menor entre os números atuais dos vértices $u$ com aresta $u \to v$, contando repetições.

Responda a $q$ consultas. Cada uma dá $t$ e os números iniciais $a_1, \dots, a_n$, e pede os números de todos os vértices após $t$ segundos.

**Limites:** $1 \le n \le 20$; $n \le m \le n^2$; $1 \le q \le 10^5$; $0 \le t \le 10^{18}$; $1 \le a_i \le 10^9$; tempo limite de 7 segundos e memória de 512 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva primeiro com números iniciais só $0$ e $1$. Quantos estados existem?

??? dica "Dica 2"

    Para números quaisquer, fixe um limiar $x$ e olhe só quais vértices têm valor $\ge x$. Esse conjunto determina o conjunto do segundo seguinte?

??? dica "Dica 3"

    Restam muitos avanços de até $10^{18}$ passos em uma função sobre $2^{20}$ estados. Use as potências de $2$ dessa função. É preciso guardar todas ao mesmo tempo?

## Solução

**Passo 1: limiares.** Fixe um limiar $x$ e seja $M$ o conjunto dos vértices com valor $\ge x$. Seja $d_v$ o número de arestas que entram em $v$. O $k_v$-ésimo menor é $\ge x$ quando no máximo $k_v - 1$ dos valores são menores que $x$, ou seja, quando pelo menos $d_v - k_v + 1$ são $\ge x$. Assim, o novo valor de $v$ é $\ge x$ se e somente se

$$
\abs{M \cap \mathrm{entram}(v)} \ge d_v - k_v + 1.
$$

O conjunto seguinte só depende de $M$, e não de $x$ nem dos valores. Isso define uma função $f$ sobre as $2^n$ máscaras, *a mesma para todas as consultas e todos os limiares*. Depois de $t$ segundos, o conjunto é $f^t(M)$.

**Passo 2: de volta aos valores.** Em uma consulta, os números finais são alguns dos iniciais, então bastam $n$ limiares. Ordene os vértices do maior valor para o menor e seja $M_i$ o conjunto dos $i$ primeiros. O valor final de $v$ é o do $i$-ésimo vértice, para o menor $i$ com $v \in f^t(M_i)$.

Esse $i$ existe, pois $f$ leva o conjunto completo nele mesmo. E o valor está certo porque $f$ é **monótona**: se $M \subseteq M'$, então $f(M) \subseteq f(M')$. Os conjuntos $f^t(M_i)$ só crescem com $i$, e $v$ está em todos a partir do primeiro. Com valores empatados, algum $M_i$ pode não corresponder a um limiar, mas não há problema: os empatados têm o mesmo valor, e qualquer ordem entre eles serve.

**Passo 3: avançar $t$ passos.** São até $q \cdot n = 2 \cdot 10^6$ pares (máscara, $t$). A técnica de dobrar usa $f^{2^b}$ para cada bit $b$ de $t$, com $b$ até $59$. Guardar as $60$ tabelas de $2^{20}$ inteiros ocuparia cerca de $250$ MB. Caberia no limite, mas não é necessário: processamos **offline**, um bit de cada vez, para todas as consultas juntas.

1.  Se o bit $b$ de $t$ está ligado, troque cada máscara $M$ da consulta por $f[M]$, em que $f$ é a tabela atual, de $2^b$ passos.

2.  Troque a tabela por $f \circ f$, que avança $2^{b+1}$ passos.

A ordem dos bits não importa, pois todas são potências da mesma função. Bastam duas tabelas na memória.

**Por que as ideias ingênuas falham.** Simular $t$ passos é impossível com $t = 10^{18}$. E não adianta procurar uma permutação fixa que diga de onde vem cada valor: a origem depende da ordem dos números iniciais, e há $n!$ ordens. Os limiares trocam essas $n!$ ordens por $2^n$ conjuntos.

!!! exemplo "Exemplo: terceiro exemplo do enunciado"

    Entram em $1$ os vértices $\{1, 2\}$; em $2$, $\{1, 2, 3\}$; em $3$, $\{2, 4\}$; em $4$, $\{3\}$. Com $k = (1, 2, 2, 1)$, os mínimos $d_v - k_v + 1$ são $(2, 2, 1, 1)$. Os números iniciais são $(8, 3, 5, 1)$, e a ordem decrescente dos vértices é $1, 3, 2, 4$.

    | valor | $M_i$ | $f(M_i)$ | $f^2(M_i)$ | $f^3(M_i)$ |
    |---|---|---|---|---|
    | $8$ | $\{1\}$ | $\emptyset$ | $\emptyset$ | $\emptyset$ |
    | $5$ | $\{1, 3\}$ | $\{2, 4\}$ | $\{3\}$ | $\{4\}$ |
    | $3$ | $\{1, 2, 3\}$ | todos | todos | todos |
    | $1$ | todos | todos | todos | todos |

    Em cada coluna, um vértice recebe o valor da primeira linha em que aparece. Após $1$ segundo, $2$ e $4$ ficam com $5$, e os demais com $3$: $(3, 5, 3, 5)$. Após $2$, só o vértice $3$ fica com $5$: $(3, 3, 5, 3)$. A partir daí, $\{3\}$ e $\{4\}$ se alternam. Como $10^{18}$ é par, a última consulta repete a resposta de $t = 2$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(2^n + qn)(n + \log T)}$

**Memória:** $\bigO{2^n + qn}$

</div>

Aqui, $T$ é o maior $t$. Em três entradas com $n = 20$, $q = 10^5$ e $59$ bits de $t$ ligados, o programa levou no máximo cerca de $1$ s.

## Código

```cpp title="Order Statistics on the Graph"
--8<-- "editoriais/cf2283/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Trocar o mínimo por $k_v$. O $k$-ésimo *menor* é $\ge x$ quando há pelo menos $d_v - k_v + 1$ valores $\ge x$; usar $k_v$ calcula o $k$-ésimo maior.

    -   Atualizar a máscara um vértice por vez, usando bits já novos. A atualização é simultânea.

    -   Compor $f$ sobre a própria tabela, `f[M] = f[f[M]]` em um só vetor: as posições já trocadas estragam as seguintes.

    -   Usar menos de $60$ bits: $10^{18}$ fica entre $2^{59}$ e $2^{60}$.

    -   Usar `cin` sem `sync_with_stdio(false)`, ou `endl`: são cerca de $2 \cdot 10^6$ números na entrada e outros tantos na saída.

**No guia:** [Seção 3.8](../../03-tecnicas-fundamentais/bits.md), [Seção 7.11](../../07-grafos/funcionais.md) (avanço de $k$ passos em uma função) e [Seção 16.2](../../16-topicos-adicionais/offline.md).

**Testes:** os 3 exemplos oficiais; $1500$ grafos aleatórios com $n \le 7$ e $20$ consultas cada, com e sem empates, contra a simulação direta com detecção de ciclo; $10^5$ consultas com $n = 20$ em um grafo de ciclos disjuntos, conferidas pela rotação; mais dois casos com $n = 20$, só para o tempo. Sem envio ao juiz.

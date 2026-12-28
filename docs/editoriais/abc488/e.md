---
title: "High Average Segments"
description: "Editorial em português de High Average Segments, do AtCoder Beginner Contest 488."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# High Average Segments

<!-- editorial:abc488/e -->

## Enunciado resumido

É dada uma sequência $A_1, \ldots, A_N$. Calcule a média de cada um dos $N(N+1)/2$ intervalos contíguos e seja $X$ a $K$-ésima menor dessas médias, contando repetições. Imprima a parte inteira de $X$.

**Limites:** $1 \le N \le 10^5$; $1 \le K \le N(N+1)/2$; $1 \le A_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Achar a $K$-ésima média diretamente é difícil. E responder “quantas médias são menores que $t$?”, para um $t$ dado?

??? dica "Dica 2"

    A condição “média menor que $t$” tem uma divisão. Subtraia $t$ de todos os elementos e ela some.

??? dica "Dica 3"

    Escreva a soma do intervalo como diferença de duas somas de prefixo. O que você está contando agora tem nome.

## Solução

**Passo 1: trocar “qual é” por “quantos são”.** Seja $\mathit{menores}(t)$ o número de intervalos com média estritamente menor que $t$. Para $t$ inteiro,

$$
\floor{X} \ge t \iff X \ge t \iff \mathit{menores}(t) < K.
$$

A primeira equivalência vale porque $t$ é inteiro. A segunda, porque a $K$-ésima menor média é pelo menos $t$ exatamente quando há no máximo $K - 1$ médias abaixo de $t$. A função $\mathit{menores}$ não diminui quando $t$ cresce, então fazemos busca binária pelo maior $t$ inteiro com $\mathit{menores}(t) < K$.

A busca é só entre inteiros. O enunciado pede a parte inteira justamente para que não seja preciso lidar com frações.

**Passo 2: eliminar a divisão.** A média de $A_l, \ldots, A_r$ é menor que $t$ quando a soma dos valores $A_i - t$ nesse intervalo é negativa. Com as somas de prefixo $S_0 = 0$ e $S_i = S_{i-1} + (A_i - t)$, isso é

$$
S_r - S_{l-1} < 0 \iff S_{l-1} > S_r.
$$

**Passo 3: reconhecer o problema.** Queremos contar os pares de índices $i < j$ com $S_i > S_j$. São as *inversões* do vetor $S_0, \ldots, S_N$, que o merge sort conta em $\bigO{N \log N}$.

**Por que a ideia ingênua falha.** Há até $5 \cdot 10^9$ intervalos: nem listar todas as médias é viável. Com a busca binária, são $30$ contagens de inversões num vetor de $10^5 + 1$ elementos, cerca de $5 \cdot 10^7$ passos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $A = (1, 2, 3)$ e $K = 2$. As médias em ordem são $1, \frac32, 2, 2, \frac52, 3$, e a segunda é $X = \frac32$.

    -   $t = 1$: $S = (0, 0, 1, 3)$ não tem inversões. Como $0 < 2$, vale $X \ge 1$.

    -   $t = 2$: $S = (0, -1, -1, 0)$ tem $2$ inversões: o primeiro $0$ com cada $-1$. São os intervalos $[1, 1]$ e $[1, 2]$, de médias $1$ e $\frac32$. Como $2 \not< 2$, vale $X < 2$.

    A resposta é $1$. O par formado pelos dois zeros não conta: a média de $(1, 2, 3)$ é igual a $2$, e não menor.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N \log \max A}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="High Average Segments"
--8<-- "editoriais/abc488/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar os empates. Com $\ge$ no lugar de $>$, a função passa a contar médias menores *ou iguais* a $t$ e a busca pode parar um inteiro antes. No merge, em caso de empate, sai primeiro o elemento da esquerda.

    -   Fazer busca binária com `double` e truncar no fim. Se $X$ é exatamente $3$, um resultado como $2{,}9999999$ vira $2$.

    -   Esquecer o $S_0$. Sem ele, os intervalos que começam em $1$ ficam de fora.

    -   Usar `int`: as somas chegam a $10^{14}$, e $K$ e o número de inversões, a $5 \cdot 10^9$.

**No guia:** [Seção 3.6](../../03-tecnicas-fundamentais/busca-binaria.md) (busca na resposta), [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) e [Seção 4.5](../../04-paradigmas/divisao-conquista.md) (inversões com merge sort). A árvore de Fenwick ([Seção 5.4](../../05-estruturas-de-dados/fenwick.md)) também conta inversões.

**Testes:** os 3 exemplos oficiais, 3000 casos aleatórios com $N \le 8$ contra a ordenação de todas as médias como frações exatas e casos com $N = 10^5$. Sem envio ao juiz.

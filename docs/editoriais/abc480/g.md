---
title: "Zonal Score Minimization"
description: "Editorial em português de Zonal Score Minimization, do AtCoder Beginner Contest 480."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Zonal Score Minimization

<!-- editorial:abc480/g -->

## Enunciado resumido

Divida uma sequência $A_1, \ldots, A_N$ em um ou mais trechos contíguos, todos com pelo menos $2$ elementos. O custo de um trecho é o seu maior valor menos o seu menor valor. Calcule a menor soma possível dos custos.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le A_i \le 10^9$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escreva a DP mais direta: o menor custo para dividir os $r$ primeiros elementos, testando onde o último trecho começa. Quanto ela custa?

??? dica "Dica 2"

    Guarde, para cada começo $l$, o custo total de terminar em $r$ com o último trecho começando em $l$. O que muda nesses valores quando $r$ avança uma posição?

??? dica "Dica 3"

    Os começos que têm o mesmo máximo até $r$ formam um bloco contíguo. Que estrutura mantém esses blocos? E qual soma um valor a um bloco inteiro e devolve o mínimo?

## Solução

**Passo 1: a DP direta.** Seja $\mathit{dp}[r]$ o menor custo para dividir os $r$ primeiros elementos, com $\mathit{dp}[0] = 0$ e $\mathit{dp}[1] = \infty$, pois um elemento sozinho não forma um trecho. Se o último trecho começa em $l$,

$$
\mathit{dp}[r] = \min_{1 \le l \le r - 1}
\bigl( \mathit{dp}[l - 1] + \max(A_l, \ldots, A_r)
- \min(A_l, \ldots, A_r) \bigr).
$$

O limite $l \le r - 1$ garante os $2$ elementos. A fórmula está correta, mas testar todos os pares $(l, r)$ custa $\bigO{N^2}$, cerca de $2 \cdot 10^{10}$ passos.

**Passo 2: guardar as parcelas em vez de recalculá-las.** Para o $r$ atual, seja

$$
v[l] = \mathit{dp}[l - 1] + \max(A_l, \ldots, A_r)
- \min(A_l, \ldots, A_r).
$$

Com esse vetor em mãos, $\mathit{dp}[r]$ é o mínimo de $v[1], \ldots, v[r-1]$. Quando $r$ avança, surge a posição $v[r] = \mathit{dp}[r - 1]$, e nas outras só mudam o máximo e o mínimo.

**Passo 3: as mudanças vêm em blocos.** Olhe só para o máximo. Ao recuar $l$, o máximo de $l$ até $r$ só pode aumentar. Então os começos com o mesmo máximo formam blocos contíguos, com valores decrescentes da esquerda para a direita. É o que uma **pilha monotônica** guarda: cada elemento da pilha é o fim de um bloco e também o lugar onde está o máximo dele.

Ao chegar $A_r$, os blocos com máximo menor que $A_r$, que estão no topo, passam a ter máximo $A_r$. Para cada bloco de máximo $x$ retirado da pilha, somamos $A_r - x$ a todos os $v[l]$ dele. Para o mínimo, é simétrico: uma segunda pilha retira os blocos com mínimo $x$ maior que $A_r$ e soma $x - A_r$, já que o mínimo entra com sinal negativo.

**Passo 4: a estrutura.** Precisamos somar um valor a um intervalo de $v$ e consultar o mínimo de um intervalo. É uma *segment tree* com soma em intervalo. Cada índice entra uma vez em cada pilha e sai no máximo uma vez, então são no máximo $2N$ somas vindas das pilhas. Com as $N$ inserções e as $N$ consultas, o total é $\bigO{N \log N}$.

**Por que as ideias ingênuas falham.** Trechos curtos parecem sempre melhores, já que têm amplitude menor, mas cada trecho paga a sua. Em $(1, 10, 1, 10)$, cortar em pares custa $9 + 9 = 18$, e o trecho único custa $9$. Também não basta olhar os vizinhos para decidir um corte: o custo depende do máximo e do mínimo do trecho todo.

!!! exemplo "Exemplo: como a pilha dos máximos muda"

    Seja $A = (7, 3, 5, 2, 6)$. A figura mostra $\max(A_l, \ldots, A_r)$ para cada começo $l$, antes e depois de chegar o quinto elemento:

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc480/g-1.svg){ .diagrama }
    </figure>

    Com $r = 4$, os blocos são $\{1\}$, $\{2, 3\}$ e $\{4\}$, com máximos $7$, $5$ e $2$. O valor $6$ retira os dois últimos: soma $6 - 2 = 4$ à posição $4$ e $6 - 5 = 1$ às posições $2$ e $3$. O bloco de máximo $7$ não muda.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Para $A = (1, 3, 6, 8, 9)$, os valores de $v[l]$ depois de cada passo são:

    | $r$ | $v[1]$ | $v[2]$ | $v[3]$ | $v[4]$ | $v[5]$ | $\mathit{dp}[r]$ |
    |---|---|---|---|---|---|---|
    | 1 | 0 |  |  |  |  | $\infty$ |
    | 2 | 2 | $\infty$ |  |  |  | 2 |
    | 3 | 5 | $\infty$ | 2 |  |  | 5 |
    | 4 | 7 | $\infty$ | 4 | 5 |  | 4 |
    | 5 | 8 | $\infty$ | 5 | 6 | 4 | 5 |

    Em cada linha, o último $v$ é o trecho de um elemento só e fica fora do mínimo. Por isso $\mathit{dp}[3]$ é $5$, e não $2$. A resposta $\mathit{dp}[5] = 5$ vem de $l = 3$: o último trecho é $(6, 8, 9)$, e antes dele está $(1, 3)$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Zonal Score Minimization"
--8<-- "editoriais/abc480/g.cpp"
```

## Sobre a implementação

O código numera as posições de $A$ a partir de $0$. Assim, a posição $l$ da árvore começa com $\mathit{dp}[l]$, e o custo até $r$ vai para $\mathit{dp}[r + 1]$. A árvore não propaga as somas para os filhos: cada nó guarda a sua em `extra`, e as consultas a acrescentam na volta. Isso basta porque só há somas, e a ordem entre elas não importa.

!!! cuidado "Erros comuns"

    -   Incluir $l = r$ na consulta. O trecho teria um elemento só, com custo $0$, e a resposta sairia pequena demais.

    -   Somar ao bloco errado. Ao retirar um índice da pilha, o bloco dele começa logo depois do índice que ficou no topo, ou na primeira posição se a pilha esvaziou.

    -   Usar `int`. O custo de uma divisão pode chegar a $10^5 \cdot 10^9 = 10^{14}$.

    -   Usar um infinito perto do limite de `long long`. As posições com infinito também recebem somas, e o valor estouraria. Com $10^{18}$ há folga.

**No guia:** [Seção 5.1](../../05-estruturas-de-dados/monotonica.md), [Seção 5.6](../../05-estruturas-de-dados/segtree-lazy.md) e [Seção 6.10](../../06-programacao-dinamica/otimizacoes.md), com outras formas de acelerar uma DP.

**Testes:** os 3 exemplos oficiais, 6000 casos aleatórios com $N \le 10$ contra todas as divisões possíveis e 3 casos com $N = 2 \cdot 10^5$ (crescente, decrescente e alternado entre $1$ e $10^9$). Sem envio ao juiz.

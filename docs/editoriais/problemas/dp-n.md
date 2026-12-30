---
title: "Slimes"
description: "Editorial em português de Slimes, do AtCoder Educational DP Contest, problema N."
problema: https://atcoder.jp/contests/dp/tasks/dp_n
---

# Slimes

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ slimes em fila, com tamanhos $a_i$. Uma operação junta dois slimes **vizinhos** em um só, com a soma dos tamanhos, e custa essa soma. Qual é o menor custo total para sobrar um só?

**Limites:** $2 \le N \le 400$ e $1 \le a_i \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Pense na última junção. O que havia antes dela?

??? dica "Dica 2"

    Os dois slimes da última junção vieram de dois trechos vizinhos. O custo de cada trecho depende do outro?

??? dica "Dica 3"

    Teste todos os lugares em que o trecho pode ter sido dividido.

## Solução

**Por que o guloso falha.** Juntar sempre o par de menor soma parece bom, mas falha com $3, 3, 2, 4$. O par mais barato é $3 + 2 = 5$, e o total fica $5 + 8 + 12 = 25$. Juntar as pontas primeiro custa $6 + 6 + 12 = 24$. E testar todas as ordens é exponencial.

**A última junção.** Para juntar os slimes de $l$ a $r$, a última operação une um slime feito de $l$ a $m$ com outro feito de $m + 1$ a $r$, para algum $m$. Ela custa a soma de tudo, **qualquer que seja** $m$. Antes dela, os dois lados foram montados de forma independente:

$$
custo(l, r) = \min_{l \le m < r} \big(custo(l, m) + custo(m + 1, r)\big) + (a_l + \dots + a_r),
$$

com $custo(i, i) = 0$. As somas saem de somas de prefixos.

!!! exemplo "Exemplo: o primeiro caso oficial, com 10, 20, 30, 40"

    <figure class="figura" markdown="span">
    ![Árvore de junções: 10 e 20 formam 30, que com 30 forma 60, que com 40 forma 100.](../../assets/figuras/editoriais/problemas/dp-n.svg){ .diagrama }
    </figure>

    Cada caixa cinza é uma operação, e o custo é a soma delas: 190. A última junção foi entre $\{10, 20, 30\}$, que custou $30 + 60 = 90$, e $\{40\}$, que custou 0. A alternativa de dividir ao meio custaria $30 + 70 + 100 = 200$.

**O tempo.** São $N^2 / 2$ trechos com até $N$ divisões cada, cerca de $N^3 / 6 \approx 10^7$ passos.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^3}$

**Memória:** $\bigO{N^2}$

</div>

A otimização de Knuth reduz o tempo para $N^2$, mas aqui não é necessária.

## Código

```cpp title="Slimes"
--8<-- "editoriais/problemas/dp-n.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de somar o custo da última junção.

    -   Usar `int`. O custo chega a trilhões.

    -   Percorrer $l$ do começo para o fim. O trecho $[m + 1, r]$ ainda não estaria calculado.

    -   Usar o algoritmo de Huffman. Ele junta os dois menores quaisquer, mas aqui só vizinhos podem ser juntados.

**No guia:** [Seção 6.4](../../06-programacao-dinamica/intervalos.md) (DP em intervalos).

**Testes:** os 4 casos oficiais, 300 casos aleatórios com até 7 slimes contra todas as ordens de junção e um caso com $N = 400$ (0,02 s). Sem envio ao juiz.

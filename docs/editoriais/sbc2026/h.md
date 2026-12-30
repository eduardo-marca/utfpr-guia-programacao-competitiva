---
title: "Semáforos"
description: "Editorial em português de Semáforos, da Primeira fase de 2026."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Semáforos

<!-- editorial:sbc2026/h -->

## Enunciado resumido

Uma rua tem $N$ semáforos, cada um em $0$ ou $1$, e $M$ dispositivos. O dispositivo $i$ inverte todos os semáforos de $L_i$ a $R_i$, e pode ser usado quantas vezes se quiser. É possível deixar todos em $0$? **Limites:** $N, M \le 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Inverter um intervalo muda muitos semáforos. Que vetor derivado deles muda em só duas posições?

??? dica "Dica 2"

    Se cada dispositivo mexe em duas posições, ele é uma aresta. O que não muda em cada componente do grafo?

??? dica "Dica 3"

    Essa condição também basta? Pense em usar todas as arestas de um caminho entre duas posições em $1$.

## Solução

**Uma tentativa que é lenta.** Cada dispositivo é um vetor de bits, e a pergunta é se o estado inicial é uma soma XOR deles. Uma base XOR resolve, mas com $10^5$ vetores de $10^5$ bits não cabe no tempo.

**Vetor de diferenças.** Seja $d_i = v_i \oplus v_{i-1}$, para $i$ de $1$ a $N + 1$, com $v_0 = v_{N+1} = 0$. Todos os semáforos estão em $0$ quando todos os $d_i$ são $0$. E inverter $[L, R]$ troca só dois valores: $d_L$ e $d_{R+1}$. O intervalo virou uma *aresta*.

**Componentes.** No grafo com vértices $1, \ldots, N + 1$ e arestas $L$–$(R + 1)$, usar uma aresta inverte as duas pontas. A paridade da quantidade de $1$s de cada componente não muda, então ela precisa ser par. E isso basta: usando todas as arestas de um caminho entre dois vértices em $1$, os do meio são invertidos duas vezes e só os dois extremos mudam. Repetindo, a componente zera.

A DSU junta $L$ com $R + 1$, e a resposta é `YES` se toda componente tem XOR zero.

!!! cuidado "Cuidado"

    O ponto $N + 1$ é um vértice como os outros. Sem ele, os dispositivos com $R = N$ ficam com uma ponta solta.

<div class="complexidade" markdown>

**Tempo:** $\bigO{(N + M)\, \alpha(N)}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Semáforos"
--8<-- "editoriais/sbc2026/h.cpp"
```

**No guia:** Seções [3.3](../../03-tecnicas-fundamentais/prefixos.md) e [5.2](../../05-estruturas-de-dados/dsu.md).

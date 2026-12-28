---
title: "Flip Card Stack"
description: "Editorial em português de Flip Card Stack, do AtCoder Beginner Contest 483."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Flip Card Stack

<!-- editorial:abc483/b -->

## Enunciado resumido

Uma pilha tem $N$ cartas, numeradas de $1$ a $N$ do topo para a base, todas com a frente para cima. Em cada uma das $Q$ operações, pegamos as $K_i$ cartas do topo como um bloco, viramos o bloco e o devolvemos ao lugar. Com isso, a ordem dessas cartas se inverte e cada uma delas muda de lado.

No fim, imprima as cartas do topo para a base, uma por linha: o número da carta, se a frente está para cima, ou o número com sinal negativo, se está para baixo.

**Limites:** $1 \le N, Q \le 100$; $1 \le K_i \le N$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Os limites permitem fazer exatamente o que o enunciado descreve?

??? dica "Dica 2"

    Cada carta tem um número e um lado. A própria saída sugere como guardar os dois em um só inteiro.

## Solução

Cada operação mexe em até $100$ cartas, e são até $100$ operações: no máximo $10^4$ passos. Basta simular.

Guardamos a pilha em um vetor, com o topo na posição $0$. A carta $c$ é representada por $c$ quando está com a frente para cima e por $-c$ quando está virada, que é o formato pedido na saída. Virar as $K$ do topo são duas ações:

1.  inverter a ordem dos $K$ primeiros elementos, com `reverse`;

2.  trocar o sinal de cada um deles.

A troca de sinal funciona também para uma carta que já estava virada: ela volta a ficar com a frente para cima.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $N = 5$ e operações $K = 3$ e $K = 5$ (em cinza, as cartas que acabaram de ser viradas; o topo fica à esquerda):

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc483/b-1.svg){ .diagrama }
    </figure>

    As cartas $1$, $2$ e $3$ foram viradas duas vezes e terminaram com a frente para cima.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \cdot Q}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Flip Card Stack"
--8<-- "editoriais/abc483/b.cpp"
```

!!! cuidado "Erros comuns"

    -   Inverter a ordem e esquecer de virar as cartas, ou o contrário.

    -   Escrever `-abs(x)` no lugar de `-x`. Uma carta virada duas vezes ficaria com a frente para baixo.

    -   Passar `pilha.begin() + k - 1` como fim do `reverse`. O fim do intervalo é exclusivo, e a carta $K$ ficaria de fora.

**No guia:** [Seção 2.6](../../02-cpp-e-stl/algoritmos.md) (algoritmos da biblioteca padrão) e [Seção 2.3](../../02-cpp-e-stl/sequenciais.md) (`vector`).

**Testes:** os 2 exemplos oficiais e 3000 casos aleatórios, com $N$ e $Q$ até $100$, contra o cálculo da posição final de cada carta em separado. Sem envio ao juiz.

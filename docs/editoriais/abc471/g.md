---
title: "Caeser Syllables"
description: "Editorial em português de Caeser Syllables, do AtCoder Beginner Contest 471."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Caeser Syllables

<!-- editorial:abc471/g -->

## Enunciado resumido

Há $K$ símbolos, de $0$ a $K - 1$, e $V_j$ diz se o símbolo $j$ é vogal ($1$) ou não ($0$). O número de sílabas de uma sequência é a quantidade de blocos máximos de vogais consecutivas. Dada uma sequência $A$ de $N$ símbolos, responda para cada $k$ de $0$ a $K - 1$: quantas sílabas tem a sequência formada pelos símbolos $(A_i + k) \bmod K$?

A entrada traz só os $M$ primeiros valores de $A$. Os outros vêm de um gerador pseudoaleatório descrito no enunciado, a partir de uma semente.

**Limites:** $1 \le N \le 7 \cdot 10^6$; $1 \le K \le 2300$; $1 \le M \le \min(N, 10^5)$; a semente é menor que $2^{60}$. O tempo é de $5$ segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escreva o número de blocos de vogais usando duas contagens simples: uma sobre elementos, outra sobre pares de vizinhos.

??? dica "Dica 2"

    A resposta não depende da posição dos pares em $A$, só de quantas vezes cada par de símbolos aparece. Quantos pares diferentes existem?

??? dica "Dica 3"

    Agrupe os pares pela diferença entre os dois símbolos. O que o deslocamento $k$ faz com essa diferença?

??? dica "Dica 4"

    Para cada diferença, você terá uma correlação cíclica. É preciso desfazer a transformada de cada uma separadamente?

## Solução

**A ideia ingênua.** Contar as sílabas para cada $k$ custa $\bigO{NK}$, cerca de $1{,}6 \cdot 10^{10}$ passos.

**Passo 1: blocos são elementos menos ligações.** Um bloco com $t$ vogais tem $t - 1$ pares de vizinhos. Somando sobre os blocos,

$$
\text{sílabas} = (\text{número de vogais})
- (\text{número de pares vizinhos em que os dois são vogais}).
$$

**Passo 2: trocar posições por contagens.** Para o segundo termo, só importa quantas vezes cada par de símbolos aparece lado a lado. São no máximo $K^2 \approx 5{,}3 \cdot 10^6$ pares, e uma passada por $A$ conta todos. Ainda assim, testar cada par para cada $k$ custaria $K^3 \approx 1{,}2 \cdot 10^{10}$.

**Passo 3: agrupar pela diferença.** Escreva um par como $(x, x + d)$, com contas módulo $K$. Somar $k$ aos dois símbolos não muda $d$. Seja $W_d[x] = V_x \cdot V_{x+d}$, que vale $1$ quando os dois são vogais. Se $c_d[x]$ é o número de pares $(x, x + d)$, a contribuição da diferença $d$ é

$$
R_d[k] = \sum_{x=0}^{K-1} c_d[x] \cdot W_d[x + k].
$$

Esta é uma **correlação cíclica**: uma convolução com um dos vetores invertido. Com a NTT, ela custa $\bigO{K \log K}$, e as $K$ diferenças custam $\bigO{K^2 \log K}$.

**Passo 4: uma só volta.** Não precisamos de cada $R_d$, só da soma deles. A transformada é linear: a soma das transformadas é a transformada da soma. Então fazemos as idas de cada $d$, somamos os produtos ponto a ponto e aplicamos a volta uma única vez.

**Passo 5: metade das diferenças.** A condição “os dois são vogais” não depende da ordem do par. Um par com diferença $d$ é também um par com diferença $K - d$, lido ao contrário. Basta usar $d \le K/2$. E o número de vogais entra no mesmo esquema: como $W_0 = V$, cada elemento $a$ soma $1$ em $c_0[a]$. Já cada par de vizinhos *subtrai* $1$ em $c_d[x]$, e a soma dos $R_d$ é a resposta.

No pior caso são $1151$ diferenças, com duas idas cada uma e tamanho $8192$. Isso dá cerca de $1{,}2 \cdot 10^8$ operações básicas da NTT. As respostas estão entre $0$ e $N$, bem abaixo do módulo $998244353$. Por isso os pesos negativos e os restos não trazem ambiguidade.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Temos $K = 6$, $A = (4, 2, 4, 1)$ e as vogais $0$, $1$ e $4$. Os elementos dão $c_0[1] = 1$, $c_0[2] = 1$ e $c_0[4] = 2$. Os pares são:

    | par | diferença | efeito |
    |---|---|---|
    | $(4, 2)$ | $4$, lido como $(2, 4)$ com $d = 2$ | $c_2[2]$ perde $1$ |
    | $(2, 4)$ | $2$ | $c_2[2]$ perde $1$ |
    | $(4, 1)$ | $3$ | $c_3[4]$ perde $1$ |

    Para $k = 2$, os símbolos $1$, $2$ e $4$ viram $3$, $4$ e $0$. O número de vogais é $0 + 1 + 2 = 3$. O par $(2, 4)$ vira $(4, 0)$, com duas vogais, e tem peso $-2$. O par $(4, 1)$ vira $(0, 3)$ e não conta. A resposta é $3 - 2 = 1$, o que confere: a sequência é $(0, 4, 0, 3)$, com um bloco só.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + K^2 \log K}$

**Memória:** $\bigO{M + K^2}$

</div>

## Código

```cpp title="Caeser Syllables"
--8<-- "editoriais/abc471/g.cpp"
```

## Sobre a implementação

O vetor $c_d$ entra invertido: $c_d[x]$ fica na posição $K - 1 - x$. O produto com a posição $y$ de $W_d$ cai em $K - 1 - x + y$. Como $y$ é $x + k$ ou $x + k - K$, a resposta de $k$ está espalhada nas posições $K - 1 + k$ e $k - 1$. O laço final junta as duas. A NTT precisa de tamanho pelo menos $2K - 1$.

A sequência $A$ não é guardada, só o último elemento. A ida e a volta da NTT usam a ordem de bits invertidos entre elas, o que dispensa a etapa de reordenação.

!!! cuidado "Erros comuns"

    -   Fazer uma volta para cada diferença. Está correto, mas gasta $50\%$ a mais de transformadas.

    -   Tratar $A$ como circular. O último elemento não é vizinho do primeiro.

    -   Implementar o gerador com tipos de $32$ bits. Com `r` igual a $0$, o deslocamento é de $32$ posições, o que é indefinido em C++ para esses tipos. Faça a conta em $64$ bits e corte no fim.

    -   Reiniciar ou avançar o estado nos $M$ primeiros elementos. Ele só muda quando um valor é gerado.

**No guia:** [Seção 12.6](../../12-matrizes-e-polinomios/fft.md) e [Seção 12.7](../../12-matrizes-e-polinomios/ntt.md).

**Testes:** os 3 exemplos oficiais, 5000 casos aleatórios com $N \le 30$ e $K \le 12$ e 5 casos com $N = 20\,000$ e $K$ de $255$ a $513$, todos contra a contagem direta. Em 2 casos com $N = 7 \cdot 10^6$ e $K = 2300$, conferimos um a cada $100$ deslocamentos. Um caso máximo levou cerca de $0{,}2$ segundo em nossa máquina. Sem envio ao juiz.

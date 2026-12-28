---
title: "K-Divisible Subarrays"
description: "Editorial em português de K-Divisible Subarrays, do AtCoder Beginner Contest 473."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# K-Divisible Subarrays

<!-- editorial:abc473/e -->

## Enunciado resumido

É dada uma sequência $A_1, \ldots, A_N$ de inteiros não negativos. Divida-a em um ou mais trechos contíguos, usando todos os elementos. A pontuação é a quantidade de trechos cuja soma é divisível por $K$. Calcule a maior pontuação possível.

**Limites:** $1 \le N \le 2 \cdot 10^5$; $1 \le K \le 10^9$; $0 \le A_i < K$; valores inteiros.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Os trechos que não pontuam atrapalham? Reescreva o problema falando só dos que pontuam.

??? dica "Dica 2"

    Entre todos os trechos divisíveis por $K$, qual é o melhor para ser o primeiro?

??? dica "Dica 3"

    Dois prefixos com o mesmo resto na divisão por $K$ delimitam um trecho divisível. Como descobrir, lendo da esquerda para a direita, que um trecho desses acabou de terminar?

## Solução

Chamamos de *bom* um trecho com soma divisível por $K$.

**Observação 1: basta escolher trechos bons disjuntos.** Dada uma divisão, os trechos que pontuam são bons e disjuntos. No outro sentido, se escolhemos trechos bons disjuntos, cada pedaço que sobra entre eles vira um trecho qualquer, e a pontuação é pelo menos a quantidade escolhida. Então queremos o maior número de trechos bons disjuntos.

**Observação 2: o que termina primeiro é sempre uma boa escolha.** Seja $e$ a menor posição em que termina algum trecho bom. Tome uma solução ótima e troque o primeiro trecho dela por um que termina em $e$. O trecho trocado terminava em $e$ ou depois, então o novo não encosta nos demais, e a quantidade é a mesma. Depois dele, o problema recomeça em $e + 1$. É o mesmo argumento da escolha de intervalos pelo menor fim.

**Observação 3: achar o primeiro fim com restos.** Seja $S_i$ a soma dos $i$ primeiros elementos, com $S_0 = 0$. O trecho de $j + 1$ a $i$ é bom exatamente quando $S_i$ e $S_j$ têm o mesmo resto na divisão por $K$. Guardamos em um conjunto os restos de $S_j$ para todo $j$ desde o último corte, *incluindo o próprio corte*. Ao ler $A_i$:

-   se o resto de $S_i$ já está no conjunto, um trecho bom termina em $i$. Somamos $1$, cortamos em $i$ e esvaziamos o conjunto;

-   nos dois casos, inserimos o resto de $S_i$.

Esvaziar o conjunto impede que o próximo trecho comece antes do corte.

**Por que as ideias ingênuas falham.** Cortar só quando a soma *desde o último corte* é divisível por $K$ ignora os trechos que começam mais adiante. No exemplo abaixo, essas somas são $6$, $14$, $16$, $18$, $24$ e $28$, nenhuma múltipla de $10$, e a resposta sairia $0$. Já uma DP que testa todos os inícios para cada fim está certa, mas custa $N^2/2 = 2 \cdot 10^{10}$ passos.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    Com $K = 10$ e $A = (6, 8, 2, 2, 6, 4)$:

    | $i$ | $A_i$ | resto de $S_i$ | conjunto antes | o que acontece |
    |---|---|---|---|---|
    | 1 | 6 | 6 | $\{0\}$ | insere $6$ |
    | 2 | 8 | 4 | $\{0, 6\}$ | insere $4$ |
    | 3 | 2 | 6 | $\{0, 4, 6\}$ | corta: $8 + 2 = 10$ |
    | 4 | 2 | 8 | $\{6\}$ | insere $8$ |
    | 5 | 6 | 4 | $\{6, 8\}$ | insere $4$ |
    | 6 | 4 | 8 | $\{4, 6, 8\}$ | corta: $6 + 4 = 10$ |

    A resposta é $2$, com a divisão $(6), (8, 2), (2), (6, 4)$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

Cada resto entra no conjunto uma vez e sai no máximo uma vez, então todas as limpezas juntas custam $\bigO{N}$.

## Código

```cpp title="K-Divisible Subarrays"
--8<-- "editoriais/abc473/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o resto do próprio corte: o $0$ no começo e o resto atual depois de cada limpeza. Sem ele, um trecho que começa logo após o corte não é encontrado.

    -   Não esvaziar o conjunto. Os trechos contados passam a se sobrepor.

    -   Guardar os restos num vetor de tamanho $K$, que pode ser $10^9$.

    -   Trocar `set` por `unordered_set` e continuar usando `clear()`. Na biblioteca do GCC, a limpeza percorre a tabela inteira, que não encolhe depois de crescer. Com $10^5$ valores $1$ seguidos de $10^5$ zeros e $K = 10^9$, essa versão levou cerca de $3$ s, acima do limite de $2$ s.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) e [Seção 4.4](../../04-paradigmas/gulosos.md) (escolha de intervalos pelo menor fim).

**Testes:** os 3 exemplos oficiais, $20000$ casos com $N \le 10$ contra todas as divisões e $3000$ casos com $N \le 200$ contra uma DP quadrática. Com $N = 2 \cdot 10^5$, o tempo ficou abaixo de $0{,}1$ s. Sem envio ao juiz.

---
title: "GSS1 - Can you answer these queries I"
description: "Editorial em português de GSS1 - Can you answer these queries I, do SPOJ."
problema: https://www.spoj.com/problems/GSS1
---

# GSS1 - Can you answer these queries I

<!-- editorial:problema -->

## Enunciado resumido

Dado um vetor de $N$ inteiros, responda $M$ perguntas $(x, y)$: qual é a maior soma de um trecho **não vazio** que fica inteiro dentro de $a[x..y]$?

**Limites:** $1 \le N \le 50\,000$ e $|a_i| \le 15\,007$. O enunciado não informa o limite de $M$. Tempo de 1 segundo e memória de 1536 MB. O código tem limite de 5000 bytes.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Corte o vetor ao meio. Onde pode estar o melhor trecho?

??? dica "Dica 2"

    Se o melhor trecho atravessa o corte, ele é o fim da metade esquerda junto com o começo da direita. Que números cada metade precisa informar?

??? dica "Dica 3"

    Para que esses números também possam ser calculados para a união, falta mais um. Qual?

## Solução

**Por que a ideia direta falha.** O algoritmo de Kadane resolve uma pergunta em $\bigO{N}$. Com muitas perguntas, são bilhões de passos.

**Juntar duas metades.** Suponha que já sabemos tudo sobre a metade esquerda $A$ e a direita $B$. O melhor trecho da união está todo em $A$, todo em $B$ ou atravessa o corte. No último caso, ele é um sufixo de $A$ seguido de um prefixo de $B$, e cada um pode ser escolhido separadamente. Por isso, cada nó da *segment tree* guarda quatro números:

| Campo | Significado | Na união de $A$ e $B$ |
|---|---|---|
| `soma` | soma de tudo | $A.\text{soma} + B.\text{soma}$ |
| `prefixo` | melhor trecho que começa no início | $\max(A.\text{prefixo},\; A.\text{soma} + B.\text{prefixo})$ |
| `sufixo` | melhor trecho que termina no fim | $\max(B.\text{sufixo},\; B.\text{soma} + A.\text{sufixo})$ |
| `melhor` | melhor trecho de todos | $\max(A.\text{melhor},\; B.\text{melhor},\; A.\text{sufixo} + B.\text{prefixo})$ |

A `soma` não aparece na resposta, mas é necessária: o melhor prefixo da união pode pegar $A$ inteiro e entrar em $B$.

!!! exemplo "Exemplo: juntar $2, -5, 3$ com $4, -1, 2$"

    <figure class="figura" markdown="span">
    ![O melhor trecho junta o sufixo 3 da metade esquerda com o prefixo 4, −1, 2 da direita, de soma 5.](../../assets/figuras/editoriais/problemas/spoj-gss1.svg){ .diagrama }
    </figure>

    | | soma | prefixo | sufixo | melhor |
    |---|---|---|---|---|
    | esquerda | $0$ | $2$ | $3$ | $3$ |
    | direita | $5$ | $5$ | $5$ | $5$ |
    | união | $5$ | $\max(2, 0 + 5) = 5$ | $\max(5, 5 + 3) = 8$ | $\max(3, 5, 3 + 5) = 8$ |

**A consulta.** Um trecho $[x, y]$ é formado por poucos nós da árvore, e juntamos os resultados **da esquerda para a direita**. A ordem importa, porque um prefixo não é um sufixo.

Uma folha com valor $v$ tem os quatro campos iguais a $v$, mesmo se $v$ é negativo, pois o trecho não pode ser vazio.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M \log N}$

**Memória:** $\bigO{N}$

</div>

A maior soma em módulo é $50\,000 \cdot 15\,007 \approx 7{,}5 \cdot 10^8$, que cabe em `int`.

## Código

```cpp title="GSS1 - Can you answer these queries I"
--8<-- "editoriais/problemas/spoj-gss1.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar $0$ como valor inicial. Se todos os números são negativos, a resposta é negativa.

    -   Juntar as partes na ordem trocada.

    -   Criar um trecho "vazio" com soma $0$ para os nós fora da pergunta. O código evita isso descendo só pelos lados necessários.

**No guia:** [Seção 5.7](../../05-estruturas-de-dados/segtree-adaptar.md) (como adaptar o nó da *segment tree*) e [Seção 3.1](../../03-tecnicas-fundamentais/complexidade.md#kadane) (algoritmo de Kadane).

**Testes:** o caso oficial, 300 vetores aleatórios com todas as perguntas possíveis contra uma força bruta e um caso com $N = 50\,000$ e $M = 200\,000$ (0,15 s). Sem envio ao juiz.

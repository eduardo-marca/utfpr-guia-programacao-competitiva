---
title: "Multiples of 3"
description: "Editorial em português de Multiples of 3, do SPOJ."
problema: https://www.spoj.com/problems/MULTQ3
---

# Multiples of 3

<!-- editorial:problema -->

## Enunciado resumido

Um vetor de $N$ números começa com zeros. Há dois tipos de operação: `0 A B` soma $1$ a todos os números das posições $A$ a $B$, e `1 A B` pergunta quantos números dessas posições são múltiplos de $3$. As posições são contadas do zero.

**Limites:** $1 \le N, Q \le 100\,000$. Tempo de 1 segundo e memória de 1536 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Você precisa mesmo guardar os números? O que basta saber de cada um?

??? dica "Dica 2"

    Para um trecho inteiro, guarde quantos números têm resto $0$, $1$ e $2$. O que acontece com essas três quantidades quando somamos $1$ a todos?

??? dica "Dica 3"

    A soma em um trecho pode esperar no nó, sem descer até as folhas.

## Solução

**Por que a ideia direta falha.** Percorrer o trecho em cada operação dá até $10^{10}$ passos.

**Guardar só os restos.** Um número é múltiplo de $3$ quando o resto da divisão por $3$ é zero. Cada nó da *segment tree* guarda quantos números do seu trecho têm resto $0$, $1$ e $2$.

**Somar 1 é girar.** Quem tinha resto $0$ passa a ter $1$, quem tinha $1$ passa a ter $2$, e quem tinha $2$ volta para $0$. As três quantidades trocam de lugar, sem olhar nenhum número:

<figure class="figura" markdown="span">
![As quantidades 5, 2 e 1 dos restos 0, 1 e 2 viram 1, 5 e 2 depois de somar 1 a todos.](../../assets/figuras/editoriais/problemas/spoj-multq3.svg){ .diagrama }
</figure>

**Propagação preguiçosa.** Quando o trecho da operação cobre um nó inteiro, giramos as quantidades dele e anotamos que os filhos ainda precisam receber essa soma. Só passamos a anotação para baixo quando precisamos entrar no nó. Girar três vezes não muda nada, então a anotação pode ser guardada módulo $3$.

!!! exemplo "Exemplo: o caso oficial, com 4 números"

    | Operação | Vetor depois | Resposta |
    |---|---|---|
    | `1 0 3` | 0 0 0 0 | 4 |
    | `0 1 2` | 0 1 1 0 | |
    | `0 1 3` | 0 2 2 1 | |
    | `1 0 0` | 0 2 2 1 | 1 |
    | `0 0 3` | 1 3 3 2 | |
    | `1 3 3` | 1 3 3 2 | 0 |
    | `1 0 3` | 1 3 3 2 | 2 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Multiples of 3"
--8<-- "editoriais/problemas/spoj-multq3.cpp"
```

!!! cuidado "Erros comuns"

    -   Girar para o lado errado. O novo resto $0$ é o **antigo resto 2**.

    -   Marcar o nó como pendente e esquecer de girar as quantidades dele.

    -   Não passar a anotação para os filhos antes de descer em uma pergunta.

    -   Começar com as quantidades zeradas. No início, todos os números têm resto $0$.

**No guia:** [Seção 5.6](../../05-estruturas-de-dados/segtree-lazy.md) (propagação preguiçosa) e [Seção 5.7](../../05-estruturas-de-dados/segtree-adaptar.md#a-receita-com-lazy) (escolher o nó e a marca).

**Testes:** o caso oficial, 300 casos aleatórios com 40 operações cada contra um vetor simples e um caso com $N = Q = 10^5$ (0,14 s). Sem envio ao juiz.

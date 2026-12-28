---
title: "D//v//sible"
description: "Editorial em português de D//v//sible, do AtCoder Beginner Contest 487."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# D//v//sible

<!-- editorial:abc487/e -->

## Enunciado resumido

Considere os inteiros positivos escritos só com o dígito $9$: $9$, $99$, $999$ e assim por diante. Entre os que são divisíveis por $A$ e *não* são divisíveis por $B$, encontre o $K$-ésimo menor e imprima-o módulo $998244353$. Se houver menos de $K$, imprima $-1$.

**Limites:** $2 \le A, B \le 10^6$; $1 \le K \le 10^{12}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Escreva o número formado por $n$ noves com uma fórmula. O que significa ele ser divisível por $A$?

??? dica "Dica 2"

    Calcule $10^1, 10^2, 10^3, \ldots$ módulo $A$. Para quais $n$ o resto é $1$?

??? dica "Dica 3"

    As duas condições viraram “$n$ é múltiplo de um número e não é múltiplo de outro”. Como contar esses $n$ sem listar?

## Solução

**Passo 1: tirar os noves.** O número com $n$ noves é $10^n - 1$. Então

$$
A \mid 10^n - 1 \iff 10^n \equiv 1 \pmod{A}.
$$

**Passo 2: a ordem de $10$.** Se $A$ é par ou múltiplo de $5$, nenhuma potência $10^n$ com $n \ge 1$ deixa resto $1$, porque $10^n - 1$ termina em $9$. Senão, $\mdc(10, A) = 1$ e as potências de $10$ módulo $A$ formam um ciclo que volta ao $1$. Seja $d_A$ o menor $n \ge 1$ com $10^n \equiv 1 \pmod{A}$, chamado de *ordem* de $10$ módulo $A$. O resto $1$ se repete a cada $d_A$ passos e em nenhum outro lugar:

$$
A \mid 10^n - 1 \iff d_A \mid n.
$$

O mesmo vale para $B$. Como o ciclo tem menos de $A$ elementos, achamos $d_A$ multiplicando por $10$ até chegar a $1$.

**Passo 3: contar os $n$.** Queremos os $n$ que são múltiplos de $d_A$ e não são múltiplos de $d_B$. Escrevemos $n = d_A \cdot t$, com $t \ge 1$. Então

$$
d_B \mid d_A \cdot t \iff c \mid t, \qquad
\text{com } c = \frac{d_B}{\mdc(d_A, d_B)}.
$$

Falta o $K$-ésimo $t$ que não é múltiplo de $c$:

-   se $d_A$ não existe, a resposta é $-1$;

-   se $c = 1$, todo $t$ é proibido e a resposta também é $-1$;

-   se $d_B$ não existe, nenhum $t$ é proibido: $t = K$;

-   nos outros casos, os valores permitidos vêm em blocos de $c - 1$, com um múltiplo de $c$ entre blocos vizinhos. Antes do $K$-ésimo permitido há $\floor{(K-1)/(c-1)}$ blocos completos, e cada um obriga a pular um valor:

    $$
    t = K + \Floor{\frac{K-1}{c-1}}.
    $$

A resposta é $10^{d_A t} - 1$ módulo $998244353$, com exponenciação rápida. Repare que ou não existe nenhum $n$ válido ou existem infinitos. Por isso $K$ não influi no caso $-1$.

**Por que a ideia ingênua falha.** Percorrer $n = 1, 2, 3, \ldots$ guardando os restos por $A$ e por $B$ funciona para $K$ pequeno. Mas o $n$ da resposta chega à ordem de $10^{18}$.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    $A = 11$, $B = 37$ e $K = 3$. Temos $10^2 = 100 \equiv 1 \pmod{11}$ e $10^3 = 1000 = 27 \cdot 37 + 1$, logo $d_A = 2$, $d_B = 3$ e $c = 3 / \mdc(2, 3) = 3$. Os valores de $t$, com os proibidos riscados:

    | $t$ | 1 | 2 | $\not 3$ | 4 | 5 | $\not 6$ |
    |---|---|---|---|---|---|---|
    | $n = 2t$ | 2 | 4 | 6 | 8 | 10 | 12 |
    | posição entre os válidos | 1 | 2 |  | 3 | 4 |  |

    A fórmula dá $t = 3 + \floor{2/2} = 4$, ou seja, $n = 8$. A resposta é $99999999$, como no enunciado.

<div class="complexidade" markdown>

**Tempo:** $\bigO{A + B + \log(AK)}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="D//v//sible"
--8<-- "editoriais/abc487/e.cpp"
```

!!! cuidado "Erros comuns"

    -   Procurar a ordem sem antes testar os fatores $2$ e $5$. O resto nunca chega a $1$ e o laço não termina.

    -   Supor que há resposta sempre que $A$ não é múltiplo de $B$. No exemplo 2, $A = 487$ e $B = 487^2$ têm a mesma ordem, $486$: todo número de noves divisível por $A$ também é divisível por $B$.

    -   Usar $d_B$ no lugar de $c$. A condição é sobre $n$, e não sobre $t$.

    -   Dividir por $c - 1$ quando $c = 1$, ou esquecer o caso em que $B$ é par ou múltiplo de $5$, no qual nada é proibido.

    -   Reduzir o expoente módulo $998244353$. O expoente $n \le 2 \cdot 10^{18}$ cabe em `long long` e não precisa de redução; se fosse reduzir, seria módulo $998244352$.

**No guia:** [Seção 10.3](../../10-teoria-dos-numeros/modular.md) (exponenciação modular), [Seção 10.6](../../10-teoria-dos-numeros/phi.md) (teorema de Euler) e [Seção 10.9](../../10-teoria-dos-numeros/log-discreto.md).

**Testes:** os 4 exemplos oficiais e todos os $A, B \le 60$ com $K \le 8$, contra a divisão dígito a dígito dos números $9, 99, 999, \ldots$ Sem envio ao juiz.

---
title: "Math and Physics"
description: "Editorial em português de Math and Physics, do Codeforces Round 1131 (Div. 3)."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Math and Physics

<!-- editorial:cf2278/c -->

## Enunciado resumido

Há $n$ núcleos em fila, com massas $a_1, \dots, a_n$. Uma operação escolhe um núcleo de massa pelo menos $2$ e o divide em duas partes inteiras positivas. A parte esquerda vai para o vizinho da esquerda, a direita vai para o da direita, e o núcleo some da fila. Se falta um dos vizinhos, a parte que iria para ele se perde. Decida se é possível terminar com um único núcleo e, nesse caso, calcule a maior massa que ele pode ter. Se for impossível, imprima $-1$.

**Limites:** até $10^4$ casos de teste; $2 \le n \le 2 \cdot 10^5$; $1 \le a_i \le 1000$; a soma dos $n$ é no máximo $2 \cdot 10^5$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Em quais operações se perde massa, e quanto, no mínimo?

??? dica "Dica 2"

    A última operação acontece com dois núcleos. Ela pode não perder nada?

??? dica "Dica 3"

    Depois de dividir um núcleo do meio, os dois vizinhos dele têm massa pelo menos $2$. O que isso permite fazer em seguida?

## Solução

**Onde se perde massa.** Dividir um núcleo do meio conserva a soma. Dividir um da ponta perde pelo menos $1$, e perde exatamente $1$ se mandarmos só $1$ para fora. Seja $S$ a soma inicial. Há três casos.

**Caso 1: todos valem 1.** Nenhuma operação é possível, e a resposta é $-1$.

**Caso 2: algum núcleo do meio tem massa pelo menos 2.** Começamos por ele. Os dois vizinhos recebem pelo menos $1$ cada e passam a ter pelo menos $2$. Eles agora estão lado a lado. Se ainda há três ou mais núcleos, um dos dois não está na ponta, e podemos dividi-lo sem perda. Repetimos até sobrarem dois núcleos. A última operação divide um núcleo da ponta e perde $1$. A resposta é $S - 1$, e não há como melhorar: com dois núcleos, toda operação perde massa.

**Caso 3: só as pontas têm massa maior que 1.** A única opção é dividir uma ponta. Se ela tem massa $v$, perdemos pelo menos $1$, e o vizinho, que valia $1$, fica com no máximo $1 + (v - 1) = v$. Esse vizinho é a nova ponta, e o meio continua só com uns. Estamos no mesmo caso, com um núcleo a menos. Assim, *cada uma* das $n - 1$ operações perde pelo menos $1$. Perdendo exatamente $1$ por vez, a ponta mantém a massa $v \ge 2$ e o processo chega ao fim. A resposta é $S - (n - 1)$.

Com $n = 2$ não existe meio, e a fórmula do caso 3 dá $S - 1$, como esperado.

**Uma ideia que falha.** Responder sempre $S - 1$ quando há massa maior que $1$ esquece o caso 3. Para $(1, 1, 2)$, a soma é $4$, mas a resposta é $2$: a única sequência possível é $(1, 1, 2) \to (1, 2) \to (2)$.

!!! exemplo "Exemplo: o caso 3 passo a passo"

    Seja $a = (3, 1, 1, 2)$, com $S = 7$ e $n = 4$. Dividimos sempre a ponta esquerda, mandando $1$ para fora:

    $$
    (3, 1, 1, 2) \to (3, 1, 2) \to (3, 2) \to (4).
    $$

    Cada passo perdeu $1$, e $7 - 3 = 4$.

!!! exemplo "Exemplo: primeiro caso do exemplo oficial"

    Para $(1, 2, 3, 4)$, o meio tem o $2$ e o $3$. A resposta é $10 - 1 = 9$. Um caminho é $(1, 2, 3, 4) \to (2, 4, 4) \to (3, 7) \to (9)$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Math and Physics"
--8<-- "editoriais/cf2278/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Procurar o valor maior que $1$ no vetor inteiro, incluindo as pontas. Só o meio garante a resposta $S - 1$.

    -   Simular com `erase` em um vetor, o que custa $\bigO{n^2}$.

**No guia:** [Seção 4.4](../../04-paradigmas/gulosos.md) e [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md).

**Testes:** o exemplo oficial (3 casos), todos os vetores com $n \le 4$ e massas até $4$ e com $n = 5$ e massas até $3$, contra a busca em todas as sequências de operações, e um caso com $n = 2 \cdot 10^5$. Sem envio ao juiz.

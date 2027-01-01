---
title: "Sequence in mod P"
description: "Editorial em português de Sequence in mod P, do AtCoder Beginner Contest 270, problema G."
problema: https://atcoder.jp/contests/abc270/tasks/abc270_g
---

# Sequence in mod P

<!-- editorial:problema -->

## Enunciado resumido

Uma sequência começa em $X_0 = S$ e segue $X_i = (A X_{i-1} + B) \bmod P$, com $P$ primo. Encontre o menor $i$ com $X_i = G$, ou −1 se não existe. São $T$ casos.

**Limites:** $1 \le T \le 100$, $2 \le P \le 10^9$ e $0 \le A, B, S, G < P$. Tempo de 4 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos termos a sequência pode ter antes de repetir?

??? dica "Dica 2"

    Existe um valor $c$ que não muda ao aplicar a regra? O que acontece com a diferença $X_i - c$?

??? dica "Dica 3"

    O problema vira achar $i$ em $A^i = y$. Como testar $10^9$ expoentes com cerca de $\sqrt{10^9}$ passos?

## Solução

**Por que gerar a sequência falha.** Ela pode ter até $P$ termos diferentes, e são 100 casos.

**Casos especiais.**

- $S = G$: a resposta é 0.
- $A = 0$: a partir de $X_1$, todos valem $B$. A resposta é 1 se $G = B$, senão −1.
- $A = 1$: a sequência soma $B$ a cada passo. Se $B = 0$, ela não sai do lugar. Senão, $i = (G - S) \cdot B^{-1} \bmod P$.

**O caso geral.** Procure o valor que a regra não muda: $c = Ac + B$, ou seja, $c = B \cdot (1 - A)^{-1}$. Subtraindo as duas igualdades:

$$X_i - c = A (X_{i-1} - c) \quad \Rightarrow \quad X_i - c = A^i (S - c)$$

Queremos $A^i = \frac{G - c}{S - c}$. Se $S = c$, a sequência fica parada. Se $G = c$, o valor nunca é atingido a partir de outro. Nos dois casos, a resposta é −1. Nos demais, falta achar o menor $i$ com $A^i = y$: um **logaritmo discreto**.

**Passos pequenos e passos grandes.** Seja $m$ um pouco maior que $\sqrt{P}$. Todo $i$ de 1 a $m^2$ pode ser escrito como $i = um - j$, com $1 \le u \le m$ e $0 \le j < m$. Então

$$A^{um - j} = y \iff A^{um} = y \cdot A^j$$

1. calcule $y \cdot A^j$ para todos os $j$ e guarde em ordem;
2. percorra $u = 1, 2, \dots$ e procure $A^{um}$ na lista com busca binária.

**O menor $i$.** O primeiro $u$ que dá certo contém o menor $i$, porque cada $u$ cobre um bloco de $m$ valores seguidos. Dentro do bloco, o menor $i$ vem do **maior** $j$. Por isso o código pega o último par com aquele valor.

!!! exemplo "Exemplo: $P = 5$, $A = 2$, $B = 1$, $S = 1$ e $G = 0$"

    1. $c = 1 \cdot (1 - 2)^{-1} = -1 \equiv 4$. Conferindo: $2 \cdot 4 + 1 = 9 \equiv 4$.
    2. $S - c = -3 \equiv 2$ e $G - c = -4 \equiv 1$.
    3. $y = 1 \cdot 2^{-1} = 3$.
    4. As potências de 2 são $2, 4, 3$. O expoente é 3.

    A sequência é $1, 3, 2, 0$, e $X_3 = 0$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{T \sqrt{P} \log P}$

**Memória:** $\bigO{\sqrt{P}}$

</div>

## Código

```cpp title="Sequence in mod P"
--8<-- "editoriais/problemas/abc270-g.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer $A = 0$ e $A = 1$. Com $A = 1$, o inverso de $1 - A$ não existe.

    -   Devolver qualquer $i$ que funcione. O problema pede o menor.

    -   Não tratar $S = G$ antes. O logaritmo devolve $i \ge 1$.

**No guia:** [Seção 10.9](../../10-teoria-dos-numeros/log-discreto.md) (logaritmo discreto).

**Testes:** o caso oficial, 1000 casos com $P < 60$ contra a simulação e 200 casos com $P$ perto de $10^9$, conferindo que o termo encontrado vale $G$ (0,5 s para 100 casos). Sem envio ao juiz.

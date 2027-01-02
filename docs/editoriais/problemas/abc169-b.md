---
title: "Multiplication 2"
description: "Editorial em português de Multiplication 2, do AtCoder Beginner Contest 169, problema B."
problema: https://atcoder.jp/contests/abc169/tasks/abc169_b
---

# Multiplication 2

<!-- editorial:problema -->

## Enunciado resumido

Dados $N$ inteiros, imprima o produto deles. Se o produto passa de $10^{18}$, imprima −1.

**Limites:** $2 \le N \le 10^5$ e $0 \le A_i \le 10^{18}$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Dá para multiplicar tudo e testar só no fim?

??? dica "Dica 2"

    Como saber que $p \cdot x$ passa do limite sem calcular $p \cdot x$?

??? dica "Dica 3"

    O que acontece se o produto já passou de $10^{18}$ e o último número é 0?

## Solução

**Por que multiplicar e testar depois falha.** Um `long long` vai até cerca de $9{,}2 \cdot 10^{18}$. O produto de dois valores permitidos pode chegar a $10^{36}$. O resultado estoura e vira um número sem sentido, que pode até parecer menor que o limite.

**Testar antes de multiplicar.** Para inteiros positivos, $p \cdot x > L$ é o mesmo que $x > \lfloor L / p \rfloor$. De fato, $x \le \lfloor L / p \rfloor$ equivale a $x \le L / p$, porque $x$ é inteiro. A divisão nunca estoura.

Então, para cada número: se $x > L / p$, imprima −1 e pare. Senão, multiplique. O produto guardado nunca passa de $10^{18}$.

**O zero vem primeiro.** Se algum número é 0, o produto é 0, mesmo que os anteriores já tenham passado do limite. Por isso, procure um zero antes de começar. Isso também garante que $p$ nunca é 0 na divisão.

!!! exemplo "Exemplo: 101, 9901 e 999999000001"

    | $x$ | $p$ antes | $\lfloor 10^{18} / p \rfloor$ | O que fazer |
    |---:|---:|---:|---|
    | 101 | 1 | $10^{18}$ | $p = 101$ |
    | 9901 | 101 | 9900990099009900 | $p = 1000001$ |
    | 999999000001 | 1000001 | 999999000000 | passa do limite: −1 |

    O produto exato seria $10^{18} + 1$. Passa por uma unidade, e o teste percebe.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Multiplication 2"
--8<-- "editoriais/problemas/abc169-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Parar com −1 sem olhar se há um zero mais à frente.

    -   Usar `double` no teste. Ele não distingue $10^{18}$ de $10^{18} + 1$.

    -   Escrever `x >= LIMITE / produto`. Um produto igual a $10^{18}$ é permitido.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/tipos.md) (tipos numéricos, *overflow* e precisão).

**Testes:** os 3 casos oficiais, 300 listas aleatórias contra a conta exata em Python e casos especiais: zero no fim depois de estourar, produto igual ao limite e $N = 10^5$. Sem envio ao juiz.

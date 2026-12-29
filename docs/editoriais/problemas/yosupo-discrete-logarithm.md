---
title: "Discrete Logarithm"
description: "Editorial em português de Discrete Logarithm, do Library Checker."
problema: https://judge.yosupo.jp/problem/discrete_logarithm_mod
---

# Discrete Logarithm

<!-- editorial:problema -->

## Enunciado resumido

Dados $X$, $Y$ e $M$, ache o **menor** inteiro $K \ge 0$ com $X^K \equiv Y \pmod M$, ou imprima $-1$ se não existe. Neste problema, $0^0 = 1$. São $T$ casos.

**Limites:** $1 \le T \le 100$, $1 \le M \le 10^9$ e $0 \le X, Y < M$. Tempo de 10 segundos. A página não informa a memória.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Primeiro suponha que $X$ e $M$ não têm fator em comum. Testar todos os expoentes custa $M$. Dá para dividir o trabalho em duas partes de tamanho $\sqrt{M}$?

??? dica "Dica 2"

    Escreva $K = i \cdot n - j$, com $n$ perto de $\sqrt{M}$. Passe o $j$ para o outro lado da equação.

??? dica "Dica 3"

    Se $X$ e $M$ têm um fator comum $g$, o que precisa acontecer com $Y$? Divida tudo por $g$.

## Solução

**Por que a ideia direta falha.** As potências de $X$ se repetem em no máximo $M$ passos, então daria para testar $K = 0, 1, 2, \dots$. Com $M = 10^9$ e $100$ casos, são $10^{11}$ contas.

**Encontro no meio.** Suponha por enquanto que $X$ e $M$ não têm fator em comum. Seja $n$ o menor inteiro com $n^2 \ge M$. Todo expoente $K$ de $1$ a $n^2$ se escreve de um único jeito como

$$
K = i \cdot n - j, \quad 1 \le i \le n, \quad 0 \le j < n.
$$

Como $X$ não tem fator comum com $M$, podemos multiplicar os dois lados por $X^j$ sem ganhar nem perder soluções:

$$
X^{i \cdot n} \equiv Y \cdot X^j \pmod M.
$$

Agora cada lado depende de uma variável só:

1. **passos de bebê:** calcule $Y \cdot X^j$ para todo $j$ e guarde em uma tabela;
2. **passos de gigante:** calcule $X^n, X^{2n}, X^{3n}, \dots$ e procure cada um na tabela.

São cerca de $2 \sqrt{M}$ passos, ou $63\,000$.

**A menor resposta.** Os expoentes do gigante $i$ são menores que todos os do gigante $i + 1$. Por isso, o **primeiro** gigante encontrado é o certo. Para ele, queremos o **maior** $j$, que dá o menor $K$. A tabela guarda então o maior $j$ de cada valor.

!!! exemplo "Exemplo: $3^K \equiv 12 \pmod{17}$"

    Aqui $n = 5$, porque $5^2 \ge 17$. Os passos de bebê são:

    | $j$ | 0 | 1 | 2 | 3 | 4 |
    |---|---|---|---|---|---|
    | $12 \cdot 3^j \bmod 17$ | 12 | 2 | 6 | 1 | 3 |

    Os gigantes são $3^5 \equiv 5$, $3^{10} \equiv 8$ e $3^{15} \equiv 6$. O $6$ está na tabela, com $j = 2$. Logo, $K = 15 - 2 = 13$.

    <figure class="figura" markdown="span">
    ![Potências de 3 de 1 a 15, em três linhas de cinco. O fim de cada linha é um passo de gigante. A resposta, 13, está dois passos antes do terceiro gigante.](../../assets/figuras/editoriais/problemas/yosupo-discrete-logarithm.svg){ .diagrama }
    </figure>

**Quando há fator em comum.** Seja $g > 1$ o MDC de $X$ e $M$. O caso $K = 0$ se testa à parte. Se $K \ge 1$, o lado esquerdo e $M$ são múltiplos de $g$, então $Y$ também precisa ser. Se não for, a resposta é $-1$. Se for, tiramos um $X$ da potência e dividimos tudo por $g$:

$$
\frac{X}{g} \cdot X^{K-1} \equiv \frac{Y}{g} \pmod{\frac{M}{g}}.
$$

É uma equação do mesmo tipo, com um número $c$ na frente da potência, expoente uma unidade menor e módulo pelo menos duas vezes menor. Repetimos até não haver fator comum, o que leva no máximo $30$ vezes. Antes de cada divisão, testamos se o expoente que resta pode ser $0$, isto é, se $c = Y$. Assim nenhum $K$ pequeno é pulado.

Depois disso, o encontro no meio funciona igual, com o gigante começando em $c$.

!!! exemplo "Exemplo: $8^K \equiv 6 \pmod{10}$, do caso oficial"

    - $c = 1$ é diferente de $6$. O MDC de $8$ e $10$ é $2$, que divide $6$. A equação vira $4 \cdot 8^{K-1} \equiv 3 \pmod 5$.
    - $c = 4$ é diferente de $3$. Agora $8$ e $5$ não têm fator comum. O encontro no meio acha $K - 1 = 3$, porque $4 \cdot 8^3 = 2048$, que deixa resto $3$ na divisão por $5$.

    A resposta é $K = 4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{\sqrt{M}}$

**Memória:** $\bigO{\sqrt{M}}$

</div>

A complexidade é por caso de teste, contando cada acesso à tabela *hash* como constante.

## Código

```cpp title="Discrete Logarithm"
--8<-- "editoriais/problemas/yosupo-discrete-logarithm.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar o encontro no meio direto quando $X$ e $M$ têm fator comum. Ele pode achar expoentes que não servem.

    -   Começar com $c = 1$ quando $M = 1$. Todo número é $0$ módulo $1$, por isso o código usa `1 % m`.

    -   Guardar o menor $j$ de cada valor. A resposta serviria, mas não seria a mínima.

    -   Esquecer de testar $K = 0$ e os expoentes pequenos durante as divisões.

    -   Multiplicar com `int`. Os produtos chegam a $10^{18}$.

**No guia:** [Seção 10.9](../../10-teoria-dos-numeros/log-discreto.md) (logaritmo discreto) e [Seção 10.3](../../10-teoria-dos-numeros/modular.md) (aritmética modular).

**Testes:** os 7 casos oficiais, todos os pares $(X, Y)$ para os módulos de $1$ a $60$ e mais seis módulos com muitos divisores, contra o teste de todos os expoentes, 100 casos com $M$ perto de $10^9$ com a resposta conferida na equação e casos sem solução com $M$ grande. Um caso com $T = 100$ e $M = 999\,999\,937$ levou 0,3 s. Sem envio ao juiz.

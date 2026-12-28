---
title: "Numbers on the Board"
description: "Editorial em português de Numbers on the Board, do Educational Codeforces Round 196."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Numbers on the Board

<!-- editorial:cf2283/a -->

## Enunciado resumido

Uma lousa tem todos os inteiros de $l$ a $r$, uma vez cada. Um número da lousa é *bonito* se é igual à soma de todos os números da lousa, contando ele mesmo. Podemos apagar números, mas pelo menos um deve ficar. Calcule quantos números, no mínimo, é preciso apagar para que haja um número bonito.

**Limites:** até $10^4$ casos de teste; $-100 \le l \le r \le 100$; tempo limite de 2 segundos.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se $x$ é bonito, quanto somam os *outros* números que ficaram?

??? dica "Dica 2"

    Troque a pergunta: qual é o maior conjunto de números da lousa com essa soma? Pense em pares.

??? dica "Dica 3"

    Cuidado com o caso em que o zero não está na lousa.

## Solução

**Reformulação.** O número $x$ é bonito quando os *outros* números que ficaram somam zero. Queremos, então, o maior conjunto de soma zero, mais um número $x$ qualquer fora dele.

**Sem o zero na lousa** ($l > 0$ ou $r < 0$). Todos os números têm o mesmo sinal, e nenhum conjunto não vazio deles soma zero. Só $x$ pode ficar: apagamos $r - l$ números.

**Com o zero na lousa.** Seja $a = \min(-l, r)$. O bloco simétrico $-a, \dots, a$ soma zero e tem $2a + 1$ números. Há dois casos:

-   se o bloco é a lousa inteira ($-l = r$), o zero é bonito e nada é apagado;

-   senão, há um número fora do bloco. Ele fica como $x$, e sobram $2a + 2$ números.

Os dois casos cabem em uma fórmula: ficam $\min(r - l + 1,\; 2a + 2)$ números.

**Por que não dá para manter mais.** Suponha que o lado menor seja o positivo, isto é, $a = r$; o outro caso é simétrico. Em um conjunto de soma zero, os positivos são no máximo $a$ e somam no máximo $1 + 2 + \cdots + a$. Se houvesse $q$ negativos, eles somariam, em módulo, pelo menos $1 + 2 + \cdots + q$. Como as duas somas são iguais, $q \le a$. Contando o zero, o conjunto tem no máximo $2a + 1$ números.

**A ideia ingênua** testa todos os subconjuntos, que chegam a $2^{201}$.

!!! exemplo "Exemplo: sétimo caso do enunciado: $l = -6$, $r = 2$"

    Aqui $a = 2$. O bloco $-2, -1, 0, 1, 2$ soma zero, e acrescentamos qualquer outro número, como $-4$. A soma total é $-4$, então $-4$ é bonito. Ficam $6$ dos $9$ números, e a resposta é $3$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1} \text{ por caso}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Numbers on the Board"
--8<-- "editoriais/cf2283/a.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o número extra e responder com $2a + 1$ números mantidos.

    -   Somar o número extra quando a lousa já é simétrica. Em $l = r = 0$, a resposta sairia $-1$.

    -   Aplicar a fórmula do bloco quando o zero não está na lousa.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md) (problemas ad hoc e construtivos).

**Testes:** o exemplo oficial; todos os intervalos com $-7 \le l \le r \le 7$ contra todos os subconjuntos; todas as entradas possíveis contra uma DP que calcula o maior conjunto de soma zero. Sem envio ao juiz.

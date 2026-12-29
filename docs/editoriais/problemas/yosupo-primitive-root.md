---
title: "Primitive Root"
description: "Editorial em português de Primitive Root, do Library Checker."
problema: https://judge.yosupo.jp/problem/primitive_root
---

# Primitive Root

<!-- editorial:problema -->

## Enunciado resumido

Para cada primo $p$, imprima uma **raiz primitiva** módulo $p$: um número $r$, com $0 \le r < p$, cujas potências passam por todos os restos de $1$ a $p - 1$.

**Limites:** $1 \le Q \le 100$ e $2 \le p \le 10^{18}$, com $p$ primo. Tempo de 10 segundos. A página não informa a memória.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As potências de $g$ voltam a $1$ depois de alguns passos. Que relação esse número de passos tem com $p - 1$?

??? dica "Dica 2"

    Para saber se $g$ é raiz primitiva, não é preciso gerar todas as potências. Basta testar poucos expoentes. Quais?

??? dica "Dica 3"

    Existem muitas raízes primitivas. Teste $1, 2, 3, \dots$ até achar uma.

## Solução

**O que é uma raiz primitiva.** As potências de $g$ módulo $p$ formam um ciclo que volta ao $1$. O tamanho desse ciclo é a **ordem** de $g$: o menor $t > 0$ com $g^t \equiv 1$. Queremos um $g$ com a maior ordem possível, $p - 1$.

<figure class="figura" markdown="span">
![Módulo 7, as potências de 2 formam o ciclo 1, 2, 4. As potências de 3 formam o ciclo 1, 3, 2, 6, 4, 5, que passa por todos os restos.](../../assets/figuras/editoriais/problemas/yosupo-primitive-root.svg){ .diagrama }
</figure>

Módulo $7$, o $2$ tem ordem $3$ e não serve. O $3$ tem ordem $6$ e é raiz primitiva.

**Por que gerar o ciclo falha.** Com $p$ perto de $10^{18}$, ele tem até $10^{18}$ elementos.

**A ordem divide $p - 1$.** Pelo pequeno teorema de Fermat, $g^{p-1} \equiv 1$ para todo $g$ de $1$ a $p - 1$. Se damos $p - 1$ passos em um ciclo de tamanho $t$ e paramos no $1$, então demos um número inteiro de voltas. Logo, $t$ divide $p - 1$.

**Poucos expoentes para testar.** Se a ordem $t$ é menor que $p - 1$, então $\frac{p-1}{t}$ é um inteiro maior que $1$ e tem algum fator primo $q$. Nesse caso, $t$ divide $\frac{p-1}{q}$, e temos $g^{(p-1)/q} \equiv 1$. Isso dá o teste:

> $g$ é raiz primitiva se, para **todo** primo $q$ que divide $p - 1$, vale $g^{(p-1)/q} \not\equiv 1 \pmod p$.

Um número até $10^{18}$ tem no máximo $15$ primos diferentes, então são poucas potências por candidato.

**Achar os primos de $p - 1$.** A divisão até a raiz faria $10^9$ passos. Usamos Miller-Rabin e o rho de Pollard, explicados no editorial de [Factorize](yosupo-factorize.md). O código dessa parte é o mesmo.

**Achar o $g$.** Todo primo tem raiz primitiva, e na prática a menor é pequena. Testamos $1, 2, 3, \dots$ até a primeira que passa. O $1$ só serve para $p = 2$, em que $p - 1 = 1$ não tem fatores primos, e o teste passa direto.

!!! exemplo "Exemplo: $p = 7$"

    $p - 1 = 6 = 2 \cdot 3$. Os expoentes a testar são $6 / 2 = 3$ e $6 / 3 = 2$.

    | $g$ | $g^3 \bmod 7$ | $g^2 \bmod 7$ | Resultado |
    |---|---|---|---|
    | 1 | 1 | 1 | não serve |
    | 2 | **1** | 4 | não serve: a ordem é 3 |
    | 3 | 6 | 2 | raiz primitiva |

<div class="complexidade" markdown>

**Tempo:** $\bigO{p^{1/4} \log p}$

**Memória:** $\bigO{\log p}$

</div>

O tempo é o esperado, por número, e vem da fatoração de $p - 1$. O enunciado pede "uma" raiz primitiva. O código imprime a menor, que coincide com os casos oficiais.

## Código

```cpp title="Primitive Root"
--8<-- "editoriais/problemas/yosupo-primitive-root.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar só se $g^{p-1} \equiv 1$. Isso vale para todos os números de $1$ a $p - 1$.

    -   Testar só um dos primos de $p - 1$.

    -   Fatorar $p$ em vez de $p - 1$.

    -   Esquecer o caso $p = 2$, cuja resposta é $1$.

    -   Calcular a potência com `long long`. Os produtos chegam a $10^{36}$.

**No guia:** [Seção 10.9](../../10-teoria-dos-numeros/log-discreto.md) (ordem e raízes primitivas) e [Seção 10.8](../../10-teoria-dos-numeros/primalidade.md) (fatoração rápida).

**Testes:** os 2 casos oficiais, todos os primos menores que $3000$, com o ciclo completo gerado, 100 primos aleatórios perto de $10^{18}$, conferidos pela fatoração de $p - 1$, e 100 primos em que $p - 1$ é difícil de fatorar (0,06 s). Sem envio ao juiz.

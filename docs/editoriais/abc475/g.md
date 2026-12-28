---
title: "Has Many Divisors"
description: "Editorial em português de Has Many Divisors, do AtCoder Beginner Contest 475."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Has Many Divisors

<!-- editorial:abc475/g -->

## Enunciado resumido

Dados $N$ e $D$, ache, entre os inteiros positivos até $N$ que **não** são múltiplos de $D$, um com o maior número de divisores. Se houver mais de um, qualquer um é aceito. São $T$ casos de teste por entrada.

**Limites:** $1 \le T \le 10$; $2 \le D \le N \le 10^{18}$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Resolva primeiro sem a restrição de $D$. O que dá para dizer sobre os expoentes de $2, 3, 5, \ldots$ no melhor número?

??? dica "Dica 2"

    Escreva $D$ em fatores primos. O que precisa acontecer com *um* dos primos para que $x$ não seja múltiplo de $D$?

??? dica "Dica 3"

    Fixe esse primo $p$ e limite o expoente dele. O argumento da primeira dica continua valendo para os outros primos?

## Solução

Se $x = 2^{a_1} 3^{a_2} 5^{a_3} \cdots$, o número de divisores de $x$ é $(a_1 + 1)(a_2 + 1)(a_3 + 1) \cdots$ Ele depende só dos expoentes, e não de quais são os primos.

**Passo 1: sem a restrição.** Se um primo menor tem expoente menor que o de um primo maior, trocamos os dois expoentes. O número de divisores não muda, e $x$ diminui. Logo, existe um ótimo com $a_1 \ge a_2 \ge a_3 \ge \cdots$ Além disso, só os $15$ primeiros primos importam: o produto dos $16$ primeiros, de $2$ a $53$, já passa de $10^{18}$. Poucos números têm essa forma, e um *backtracking* visita todos.

**Passo 2: a restrição em um só primo.** Seja $p^e$ a maior potência de $p$ que divide $D$. O número $x$ é múltiplo de $D$ se e só se, para *todo* primo $p$ de $D$, o expoente de $p$ em $x$ é pelo menos $e$. Negando a frase: $x$ *não* é múltiplo de $D$ se e só se *algum* primo $p$ de $D$ tem expoente no máximo $e - 1$ em $x$.

Então testamos cada primo $p$ de $D$: achamos o melhor $x$ em que o expoente de $p$ é no máximo $e - 1$, sem mais nenhuma condição. A resposta é o melhor entre eles.

**Passo 3: a busca com teto.** Com o expoente de $p$ limitado, o argumento de troca precisa de cuidado:

-   entre dois primos diferentes de $p$, a troca continua valendo, e os expoentes deles não crescem;

-   entre $p$ e um primo *menor*, também: a troca só pode diminuir o expoente de $p$;

-   entre $p$ e um primo *maior*, não: a troca aumentaria o expoente de $p$, que pode já estar no teto.

Por isso, na busca, o expoente de $p$ é limitado pelo anterior e pelo teto, mas ele *não* limita os seguintes.

**Passo 4: primos grandes.** Não é preciso fatorar $D$ inteiro.

-   Se, depois de dividir $D$ pelos primos até $47$, sobra algo maior que $1$, então $D$ tem um primo maior que $47$. O ótimo sem restrição do passo 1 não usa esse primo, logo não é múltiplo de $D$ e serve como resposta.

-   Com teto, os primos até $47$ também bastam. Usar o $53$ ou um primo maior exigiria usar todos os menores, com exceção de $p$. Para $p \le 31$, o produto já passa de $10^{18}$. Para $p \ge 37$, sobraria no máximo um número com expoentes iguais a $1$, que tem $2^{15} = 32768$ divisores. Mas $2^8 \cdot 3^4 \cdot 5^2 \cdot 7^2 \cdot 11 \cdot 13 \cdot 17 \cdot 19 \cdot 23 \cdot 29 \cdot 31$ é menor, não usa $p$ e tem $51840$.

**Por que a ideia ingênua falha.** Não basta achar o ótimo sem restrição e, se ele for múltiplo de $D$, tentar o próximo da lista ordenada por expoentes. O ótimo com restrição pode ter expoentes fora de ordem, e aí não está nessa lista, como mostra o exemplo.

!!! exemplo "Exemplo: $N = 100$ e $D = 12$"

    O maior número de divisores até $100$ é $12$, e o menor número que chega a isso é $60 = 2^2 \cdot 3 \cdot 5$, que é múltiplo de $12$. Como $D = 2^2 \cdot 3$, há dois casos:

    | $p$ | $e$ | teto | melhor $x$ | divisores |
    |---|---|---|---|---|
    | 2 | 2 | 1 | $90 = 2 \cdot 3^2 \cdot 5$ | 12 |
    | 3 | 1 | 0 | $80 = 2^4 \cdot 5$ | 10 |

    A resposta é $90$. No primeiro caso, o expoente do $3$ é maior que o do $2$: o $2$ está no teto, e o $3$ não é limitado por ele.

<div class="complexidade" markdown>

**Tempo:** $\bigO{T \cdot 15 \cdot B}$

**Memória:** $\bigO{1}$

</div>

Aqui $B$ é o número de estados de uma busca, no máximo cerca de $1{,}5 \cdot 10^5$ nos testes com $N = 10^{18}$. Com $T = 10$ e $D = 2 \cdot 3 \cdot 5 \cdots 47$, o programa levou menos de $0{,}1$ s.

## Código

```cpp title="Has Many Divisors"
--8<-- "editoriais/abc475/g.cpp"
```

!!! cuidado "Erros comuns"

    -   Exigir que *todos* os primos de $D$ tenham expoente menor que o de $D$. Basta um.

    -   Deixar o expoente de $p$ limitar os primos seguintes. Com $D = 2$, o teto do $2$ é $0$, e a busca pararia no $1$.

    -   Calcular `x * q` antes de comparar com $N$. O produto pode passar do limite de `long long`; a comparação segura é `x > n / q`.

    -   Fatorar $D$ por divisões até $\sqrt{D}$. São $10^9$ passos por caso, e só os primos até $47$ interessam.

**No guia:** [Seção 10.5](../../10-teoria-dos-numeros/fatoracao.md), [Seção 4.2](../../04-paradigmas/backtracking.md) e [Seção 4.4](../../04-paradigmas/gulosos.md).

**Testes:** o exemplo oficial (4 casos), todos os pares $D \le N \le 400$ contra a contagem direta, e 300 casos até $10^{18}$ contra uma solução que não supõe ordem entre os expoentes. Sem envio ao juiz.

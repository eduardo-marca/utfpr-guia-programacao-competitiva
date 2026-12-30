---
title: "Displaying Decimals"
description: "Editorial em português de Displaying Decimals, da Final Brasileira de 2025."
---

<!-- Gerado por scripts/importar_provas.py; não edite à mão. -->

# Displaying Decimals

<!-- editorial:final2025/d -->

## Enunciado resumido

São dados $N$ inteiros. Sorteiam-se $i$ e $j$, de forma independente, e o quociente $A_i / A_j$ é escrito em decimal, com o período aparecendo uma única vez. Qual é o número esperado de dígitos? Responda módulo $998244353$. **Limites:** $N, A_i \le 10^5$. Por exemplo, $41/4 = 10{,}25$ tem $4$ dígitos, e $3/14 = 0{,}2\overline{142857}$ tem $8$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Conte separadamente os dígitos antes e depois da vírgula. De que depende cada parte?

??? dica "Dica 2"

    Com a fração reduzida, os fatores $2$ e $5$ do denominador dão as casas antes do período. O que dá o tamanho do período?

??? dica "Dica 3"

    Falta contar, para cada denominador, quantos numeradores levam a cada denominador reduzido. Que função transforma *múltiplo de* em *MDC exatamente igual a*?

## Solução

**Separe a parte inteira.** O número de dígitos dela é $1$ mais a quantidade de potências $10^k$, com $k \ge 1$, tais que $A_i \ge 10^k A_j$. Para cada denominador são no máximo $5$ somas de prefixos sobre a contagem de valores.

**A parte decimal só depende do denominador reduzido.** Se $q = A_j / \mdc(A_i, A_j)$, escreva $q = 2^x 5^y r$, com $r$ sem fatores $2$ e $5$. São $\max(x, y)$ casas antes do período, e o período tem o tamanho da ordem de $10$ módulo $r$ (nenhum, se $r = 1$). A ordem divide $\varphi(r)$: comece dele e tire fatores primos enquanto a potência continuar valendo $1$.

**Contar por denominador reduzido.** Falta saber, para cada $b = A_j$ e cada divisor $q$ de $b$, quantos $A_i$ têm $\mdc(A_i, b) = b / q$. Se `mult[d]` é a quantidade de $A_i$ múltiplos de $d$, a inversão de Möbius dá

$$
\sum_{d \mid q} \mu(d) \cdot \text{mult}\Bigl[\frac{b}{q}\, d\Bigr].
$$

**Parece muito, mas não é.** A soma percorre, para todo $b$ até $V = 10^5$, os divisores $q$ de $b$ e os divisores $d$ de $q$. O total é da ordem de $V \log^2 V$, poucos milhões de passos.

!!! nota "Observação"

    Nenhuma equipe resolveu este problema durante a prova. Nos testes publicados pela organização, a nossa solução confere em $40$ dos $43$ arquivos. Os outros três são os únicos que têm $1$ e $100\,000$ ao mesmo tempo, e a resposta esperada só bate se $100\,000 / 1$ contar zero dígitos, em vez de $6$. Num deles conferimos a nossa resposta com a soma direta de todos os pares. A solução segue o enunciado.

<div class="complexidade" markdown>

**Tempo:** $\bigO{V \log^2 V}$

**Memória:** $\bigO{V \log V}$

</div>

## Código

```cpp title="Displaying Decimals"
--8<-- "editoriais/final2025/d.cpp"
```

**No guia:** Seções [10.10](../../10-teoria-dos-numeros/multiplicativas.md) e [10.6](../../10-teoria-dos-numeros/phi.md).

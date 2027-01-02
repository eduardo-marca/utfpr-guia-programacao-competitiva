---
title: "Multiplication 3"
description: "Editorial em português de Multiplication 3, do AtCoder Beginner Contest 169, problema C."
problema: https://atcoder.jp/contests/abc169/tasks/abc169_c
---

# Multiplication 3

<!-- editorial:problema -->

## Enunciado resumido

Dados um inteiro $A$ e um número $B$ com exatamente duas casas decimais, imprima $A \cdot B$ sem a parte decimal.

**Limites:** $0 \le A \le 10^{15}$ e $0 \le B < 10$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O `double` guarda $0{,}29$ exatamente?

??? dica "Dica 2"

    $B$ tem sempre duas casas. Que número inteiro representa $B$ sem perder nada?

## Solução

**Por que `double` falha.** A maioria dos números com casas decimais não tem representação exata em binário. O valor guardado para 0,29 é um pouco menor que 0,29. Assim, `100 * 0.29` dá 28.999999999999996, e cortar a parte decimal resulta em 28. O certo é 29.

O erro é minúsculo, mas o corte o transforma em uma unidade inteira.

**Trocar por inteiros.** Como $B$ tem exatamente duas casas, $100B$ é inteiro. Então:

$$\lfloor A \cdot B \rfloor = \left\lfloor \frac{A \cdot (100B)}{100} \right\rfloor$$

A multiplicação é exata, e a divisão inteira do C++ já corta a parte decimal. O maior produto é $10^{15} \cdot 999$, menor que $10^{18}$, e cabe em `long long`.

**Como ler $100B$.** Não passe por `double`. Leia a parte inteira, o ponto (em um `char`) e os centésimos, e monte $100 \cdot \text{inteira} + \text{centésimos}$. Os centésimos são lidos como número: `07` vira 7, que é o valor certo.

!!! exemplo "Exemplo: $A = 198$ e $B = 1{,}10$"

    1. A leitura separa `1`, `.` e `10`.
    2. $100B = 100 \cdot 1 + 10 = 110$.
    3. $198 \cdot 110 = 21780$.
    4. $21780 / 100$, sem o resto, dá 217.

    O valor exato é 217,8, e a resposta é 217.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

Se $B$ já chegou em um `double`, `llround(b * 100)` recupera o inteiro: ele arredonda para o mais próximo em vez de cortar.

## Código

```cpp title="Multiplication 3"
--8<-- "editoriais/problemas/abc169-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular `(long long)(b * 100)`. Com 0,29, dá 28. Testamos os 1000 valores possíveis de $B$, e 69 falham assim.

    -   Ler os centésimos como um único caractere.

**No guia:** [Seção 2.3](../../02-cpp-e-stl/tipos.md) (tipos numéricos, *overflow* e precisão).

**Testes:** os 3 casos oficiais, 300 pares aleatórios contra a conta exata e uma amostra de 120 valores de $B$ com $A = 100$. Sem envio ao juiz.

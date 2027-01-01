---
title: "Otoshidama"
description: "Editorial em português de Otoshidama, do AtCoder Beginner Contest 85, problema C."
problema: https://atcoder.jp/contests/abc085/tasks/abc085_c
---

# Otoshidama

<!-- editorial:problema -->

## Enunciado resumido

Um envelope teria $N$ notas, só de 10000, 5000 e 1000 ienes, somando $Y$ ienes. Encontre uma quantidade possível de cada nota e imprima as três, nessa ordem. Se não existe nenhuma, imprima `-1 -1 -1`. Se existem várias, qualquer uma serve.

**Limites:** $1 \le N \le 2000$, $1000 \le Y \le 2 \cdot 10^7$ e $Y$ é múltiplo de 1000. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Testar todas as quantidades dos três tipos exige três laços. Quantos passos são, com $N = 2000$?

??? dica "Dica 2"

    Se você já escolheu quantas notas de 10000 e de 5000 há, a quantidade de notas de 1000 ainda é livre?

## Solução

**Por que três laços são demais.** As escolhas de três quantidades com soma até 2000 passam de $10^9$. Não cabe em 2 segundos com folga.

**A terceira quantidade é o que falta.** O envelope tem exatamente $N$ notas. Escolhidas $a$ notas de 10000 e $b$ de 5000, as de 1000 são $c = N - a - b$. Não há o que testar no terceiro laço.

Sobram dois laços, com cerca de $2 \cdot 10^6$ pares no pior caso. Para cada par, confira se a soma dá $Y$:

$$10a + 5b + c = Y / 1000$$

Dividir tudo por 1000 deixa os números menores e não muda nada, porque $Y$ é múltiplo de 1000.

**Correção.** Os laços passam por todos os pares $(a, b)$ com $a + b \le N$, e cada par tem um único $c$ possível. Então, se existe alguma resposta, ela é encontrada.

!!! exemplo "Exemplo: $N = 9$ e $Y = 45000$"

    Em milhares, a soma pedida é 45.

    | $a$ | $b$ | $c = 9 - a - b$ | $10a + 5b + c$ |
    |---:|---:|---:|---:|
    | 0 | 0 | 9 | 9 |
    | 0 | 1 | 8 | 13 |
    | … | … | … | … |
    | 0 | 9 | 0 | 45 |

    O programa para em `0 9 0`. O caso oficial mostra `4 0 5`, que também soma 45000 com 9 notas. As duas são aceitas.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Otoshidama"
--8<-- "editoriais/problemas/abc085-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Testar só a soma e esquecer que o total de notas precisa ser $N$.

    -   Continuar os laços depois de achar uma resposta e imprimir várias.

    -   Deixar o segundo laço passar de $N - a$, o que dá $c$ negativo.

**No guia:** [Seção 1.4](../../01-introducao/lendo-problema.md) (lendo e analisando um problema) e [Seção 4.1](../../04-paradigmas/busca-completa.md) (busca completa).

**Testes:** os 4 casos oficiais e 300 casos aleatórios. Um verificador confere a soma e a quantidade de notas, e uma busca à parte confirma quando não há resposta. Sem envio ao juiz.

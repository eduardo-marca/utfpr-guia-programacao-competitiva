---
title: "Batting Average"
description: "Editorial em português de Batting Average, do AtCoder Beginner Contest 274, problema A."
problema: https://atcoder.jp/contests/abc274/tasks/abc274_a
---

# Batting Average

<!-- editorial:problema -->

## Enunciado resumido

Dados os inteiros $A$ e $B$, imprima $B / A$ arredondado, sempre com três casas decimais.

**Limites:** $1 \le A \le 10$ e $0 \le B \le A$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    O que `4 / 7` dá em C++ quando os dois são `int`?

??? dica "Dica 2"

    Como fazer o `cout` mostrar sempre três casas, mesmo em $0{,}5$?

## Solução

**Divisão de verdade.** Entre dois inteiros, o C++ faz a divisão inteira: `4 / 7` dá 0. Com variáveis `double`, o resultado tem a parte decimal.

**Formato fixo.** Por padrão, o `cout` mostra 0.5 como `0.5`, e o problema exige `0.500`. Use os dois comandos juntos:

- `fixed` pede a escrita com casas decimais, sem notação científica;
- `setprecision(3)` diz quantas casas. Com `fixed`, o número 3 conta casas depois do ponto.

O `cout` já arredonda ao cortar as casas.

!!! exemplo "Exemplo: casos oficiais"

    | $A$ | $B$ | $B / A$ | Saída |
    |---:|---:|---|---|
    | 7 | 4 | 0,571428… | `0.571` |
    | 7 | 3 | 0,428571… | `0.429` |
    | 2 | 1 | 0,5 | `0.500` |
    | 10 | 10 | 1 | `1.000` |

**O arredondamento pode errar?** Só haveria dúvida se $B / A$ caísse exatamente no meio de dois valores de três casas, como $0{,}0625$. Testamos todos os pares possíveis, e isso não acontece com $A \le 10$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

Em C, o equivalente é `printf("%.3f\n", b / a)`.

## Código

```cpp title="Batting Average"
--8<-- "editoriais/problemas/abc274-a.cpp"
```

!!! cuidado "Erros comuns"

    -   Ler os dois como `int` e dividir direto. A saída seria quase sempre `0.000`.

    -   Usar `setprecision(3)` sem `fixed`. Ele passa a contar algarismos significativos, e 0.5 continua saindo como `0.5`.

    -   Inverter a conta: a entrada traz $A$ primeiro, mas a divisão é $B / A$.

**No guia:** [Seção 1.6](../../01-introducao/io-rapido.md) (entrada e saída eficientes) e [Seção 2.3](../../02-cpp-e-stl/tipos.md) (tipos numéricos, *overflow* e precisão).

**Testes:** os 5 casos oficiais e todos os 65 pares possíveis, contra a conta exata com frações. Sem envio ao juiz.

---
title: "Train Ticket"
description: "Editorial em português de Train Ticket, do AtCoder Beginner Contest 79, problema C."
problema: https://atcoder.jp/contests/abc079/tasks/abc079_c
---

# Train Ticket

<!-- editorial:problema -->

## Enunciado resumido

São dados quatro algarismos juntos, $ABCD$. Coloque `+` ou `-` entre eles para que a conta dê 7 e imprima a conta completa, como `1+2+2+2=7`. Sempre existe uma solução, e qualquer uma serve.

**Limites:** cada algarismo vai de 0 a 9. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas formas há de escolher os três sinais?

??? dica "Dica 2"

    Como percorrer as escolhas sem escrever três laços?

## Solução

**Testar tudo.** São três sinais com duas opções cada: $2^3 = 8$ contas. Calcule uma por uma até achar 7.

**Um número para os três sinais.** Conte de 0 a 7. Em binário, esses números são todas as combinações de três bits. O bit $i$ escolhe o sinal $i$: 1 é `+`, e 0 é `-`. O teste `sinais >> i & 1` lê esse bit.

Enquanto calcula o total, monte também o texto da conta. Assim, quando der 7, é só imprimir.

**De letra para número.** A entrada vem sem espaços, então leia uma `string`. O caractere `'5'` não vale 5, e sim o código dele. Subtrair `'0'` dá o valor.

!!! exemplo "Exemplo: 3242"

    | Sinais | Conta | Total |
    |---|---|---:|
    | `-` `-` `-` | 3 − 2 − 4 − 2 | −5 |
    | `+` `-` `-` | 3 + 2 − 4 − 2 | −1 |
    | `-` `+` `-` | 3 − 2 + 4 − 2 | 3 |
    | `+` `+` `-` | 3 + 2 + 4 − 2 | **7** |

    O programa imprime `3+2+4-2=7`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{2^3}$

**Memória:** $\bigO{1}$

</div>

Com $n$ algarismos, seriam $2^{n-1}$ contas.

## Código

```cpp title="Train Ticket"
--8<-- "editoriais/problemas/abc079-c.cpp"
```

!!! cuidado "Erros comuns"

    -   Ler os quatro algarismos como um `int` e perder o zero da esquerda, como em `0290`.

    -   Esquecer o `=7` no fim da saída.

    -   Continuar depois da primeira solução e imprimir duas.

**No guia:** [Seção 4.1](../../04-paradigmas/busca-completa.md#gerando-subconjuntos) (gerando subconjuntos).

**Testes:** os 3 casos oficiais e um terço das 2196 entradas que têm solução, conferindo se a conta impressa dá 7. Sem envio ao juiz.

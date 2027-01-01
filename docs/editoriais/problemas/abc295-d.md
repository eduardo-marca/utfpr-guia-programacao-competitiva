---
title: "Three Days Ago"
description: "Editorial em português de Three Days Ago, do AtCoder Beginner Contest 295, problema D."
problema: https://atcoder.jp/contests/abc295/tasks/abc295_d
---

# Three Days Ago

<!-- editorial:problema -->

## Enunciado resumido

Uma string de algarismos é feliz se as letras dela podem ser reordenadas para formar alguma string repetida duas vezes, como `20230322`, que vira `0232` + `0232`. Quantos trechos de $S$ são felizes?

**Limites:** $1 \le |S| \le 5 \cdot 10^5$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas vezes cada algarismo precisa aparecer em uma string feliz?

??? dica "Dica 2"

    Só importa se a contagem é par ou ímpar. Como guardar isso para os 10 algarismos em um número?

??? dica "Dica 3"

    O trecho é a diferença entre dois prefixos. Quando a diferença é toda par?

## Solução

**O que é ser feliz.** Para dividir as letras em duas metades iguais, cada algarismo precisa aparecer um número **par** de vezes. E isso basta: ponha metade de cada um em cada lado.

**Uma máscara de paridades.** Para cada prefixo, guarde 10 bits. O bit $d$ vale 1 se o algarismo $d$ apareceu um número ímpar de vezes. Ler um algarismo inverte o bit dele, o que é um XOR com $2^d$.

**Trechos.** A quantidade de um algarismo no trecho de $l$ a $r$ é a do prefixo $r$ menos a do prefixo $l - 1$. Ela é par quando as duas têm a mesma paridade. Logo, o trecho é feliz quando os dois prefixos têm a **mesma máscara**.

O problema vira contar pares de prefixos iguais. Percorra a string e, a cada prefixo, some quantos prefixos anteriores têm a mesma máscara. Há só $2^{10} = 1024$ máscaras, e um vetor guarda as contagens. O prefixo vazio, com máscara 0, conta desde o começo.

!!! exemplo "Exemplo: `20230322`"

    | Lido | Algarismos com quantidade ímpar | Vezes antes |
    |---|---|---:|
    | (vazio) | nenhum | |
    | 2 | 2 | 0 |
    | 0 | 0, 2 | 0 |
    | 2 | 0 | 0 |
    | 3 | 0, 3 | 0 |
    | 0 | 3 | 0 |
    | 3 | nenhum | 1 |
    | 2 | 2 | 1 |
    | 2 | nenhum | 2 |

    A soma é $1 + 1 + 2 = 4$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{|S|}$

**Memória:** $\bigO{2^{10}}$

</div>

Se fossem muitos símbolos em vez de 10, daria para trocar cada bit por um número aleatório de 64 bits e comparar os XORs.

## Código

```cpp title="Three Days Ago"
--8<-- "editoriais/problemas/abc295-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer o prefixo vazio. Trechos que começam na primeira letra não seriam contados.

    -   Usar `int` na resposta. Com todas as letras iguais, ela passa de $6 \cdot 10^{10}$.

    -   Achar que a string precisa já estar repetida. Ela pode ser reordenada.

**No guia:** [Seção 16.3](../../16-topicos-adicionais/aleatorizacao.md) (algoritmos aleatorizados, com XOR de prefixos) e [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) (somas de prefixo).

**Testes:** os 3 casos oficiais, 300 strings aleatórias contra a contagem em todos os trechos e dois casos com $5 \cdot 10^5$ letras (0,01 s). Sem envio ao juiz.

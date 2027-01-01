---
title: "String Shifting"
description: "Editorial em português de String Shifting, do AtCoder Beginner Contest 223, problema B."
problema: https://atcoder.jp/contests/abc223/tasks/abc223_b
---

# String Shifting

<!-- editorial:problema -->

## Enunciado resumido

Cada operação leva a primeira letra de $S$ para o fim ou a última para o começo. Entre todas as strings que se pode obter, imprima a menor e a maior em ordem alfabética.

**Limites:** $S$ tem de 1 a 1000 letras minúsculas. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantas strings diferentes dá para obter?

??? dica "Dica 2"

    Os dois tipos de operação são necessários para chegar a todas?

## Solução

**Poucas strings.** As operações giram a string. Com $n$ letras, há no máximo $n$ giros diferentes: depois de $n$ passos para a esquerda, ela volta ao começo. Girar para a direita uma vez é o mesmo que girar para a esquerda $n - 1$ vezes, então basta um dos sentidos.

**Testar todos.** Gire uma posição por vez e guarde a menor e a maior. Em C++, `<` entre strings já compara em ordem alfabética, e `min` e `max` funcionam.

O giro para a esquerda é `s.substr(1) + s[0]`: tudo a partir da segunda letra e depois a primeira. Com $n = 1000$, são 1000 giros de 1000 letras, ou $10^6$ passos.

!!! exemplo "Exemplo: `aaba`"

    | Giros | String |
    |---:|---|
    | 0 | `aaba` |
    | 1 | `abaa` |
    | 2 | `baaa` |
    | 3 | `aaab` |

    A menor é `aaab`, e a maior é `baaa`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2}$

**Memória:** $\bigO{n}$

</div>

Para strings de $10^6$ letras, existe um algoritmo que acha a menor rotação em tempo $n$. Ele está na seção de rotação mínima do capítulo de strings.

## Código

```cpp title="String Shifting"
--8<-- "editoriais/problemas/abc223-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Ordenar as letras. A ordem circular delas não muda.

    -   Começar a maior com a string vazia e a menor também. Nenhuma string é menor que a vazia.

**No guia:** [Seção 14.1](../../14-strings/fundamentos.md) (fundamentos de strings).

**Testes:** os 3 casos oficiais, 300 strings aleatórias contra outra forma de gerar os giros e dois casos com 1000 letras. Sem envio ao juiz.

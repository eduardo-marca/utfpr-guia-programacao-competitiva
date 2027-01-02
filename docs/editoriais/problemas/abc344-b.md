---
title: "Delimiter"
description: "Editorial em português de Delimiter, do AtCoder Beginner Contest 344, problema B."
problema: https://atcoder.jp/contests/abc344/tasks/abc344_b
---

# Delimiter

<!-- editorial:problema -->

## Enunciado resumido

A entrada tem uma lista de inteiros, um por linha. A quantidade não é informada, mas o último é 0 e nenhum outro é 0. Imprima a lista de trás para a frente, um número por linha.

**Limites:** há no máximo 100 números, todos entre 0 e $10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Como saber que a lista acabou? Há dois jeitos.

??? dica "Dica 2"

    O primeiro número a imprimir é o último a chegar. O que é preciso guardar?

## Solução

**Guardar tudo.** O primeiro número da saída é o último da entrada, então nada pode ser impresso antes do fim da leitura. Guarde os números em um `vector`, que cresce conforme eles chegam.

**Parar na hora certa.** Há dois jeitos:

- ler até a entrada acabar. A expressão `cin >> x` vale verdadeiro quando a leitura deu certo e falso quando não há mais nada. Por isso ela pode ser a condição do `while`;
- parar depois de ler o 0, que o enunciado garante ser o último.

O código usa o primeiro, que serve para qualquer problema em que a quantidade não é dada. Depois, `reverse` inverte o vetor.

!!! exemplo "Exemplo: o primeiro caso oficial"

    | Leitura | Vetor |
    |---:|---|
    | 3 | 3 |
    | 2 | 3, 2 |
    | 1 | 3, 2, 1 |
    | 0 | 3, 2, 1, 0 |
    | acabou | sai do laço |

    Invertido, o vetor é $0, 1, 2, 3$, que é a saída.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{N}$

</div>

Para testar no terminal, a entrada só acaba quando você avisa: Ctrl+D no Linux e no Mac, ou Ctrl+Z e Enter no Windows.

## Código

```cpp title="Delimiter"
--8<-- "editoriais/problemas/abc344-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Parar no 0 sem guardá-lo. Ele também faz parte da saída.

    -   Usar `while (!cin.eof())`. O fim só é percebido depois de uma leitura que falha, e o último número pode entrar duas vezes.

**No guia:** [Seção 1.6](../../01-introducao/io-rapido.md) (entrada e saída eficientes) e [Seção 2.4](../../02-cpp-e-stl/sequenciais.md) (contêineres sequenciais).

**Testes:** os 3 casos oficiais e 300 listas aleatórias de até 100 números. Sem envio ao juiz.

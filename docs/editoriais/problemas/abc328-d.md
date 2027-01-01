---
title: "Take ABC"
description: "Editorial em português de Take ABC, do AtCoder Beginner Contest 328, problema D."
problema: https://atcoder.jp/contests/abc328/tasks/abc328_d
---

# Take ABC

<!-- editorial:problema -->

## Enunciado resumido

Uma string tem só as letras A, B e C. Enquanto ela tiver o trecho `ABC`, remova o primeiro que aparece da esquerda para a direita. Imprima o que sobra.

**Limites:** de 1 a $2 \cdot 10^5$ letras. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Uma remoção pode criar um `ABC` novo? Em que lugar?

??? dica "Dica 2"

    Lendo da esquerda para a direita, um `ABC` só se completa quando chega qual letra?

??? dica "Dica 3"

    O que você precisa saber do que sobrou à esquerda para decidir se há uma remoção?

## Solução

**Por que simular é lento.** Procurar o primeiro `ABC` e removê-lo custa o tamanho da string. Podem ser mais de 66 mil remoções, e o total passa de $10^9$ passos.

**Uma remoção junta vizinhos.** Em `AABCBC`, tirar o `ABC` do meio aproxima `A` de `BC` e forma outro. O trecho novo sempre usa letras que estavam logo antes da remoção.

**Uma pilha.** Leia as letras em ordem e guarde o que sobrou até agora. Cada letra nova vai para o fim. Se as três últimas formam `ABC`, tire as três.

O que sobrou se comporta como uma pilha: só o fim muda. Em C++, uma `string` serve, com `+=` para empilhar e `resize` para tirar do fim.

**Correção.** Mantemos sempre uma sobra sem nenhum `ABC` dentro. Ao acrescentar uma letra, um `ABC` novo só pode terminar nela. Então olhar as três últimas letras basta. Esse `ABC` é também o primeiro da string inteira naquele momento, porque antes dele não há outro, e é o que o enunciado manda remover. Depois de tirá-lo, a sobra é um pedaço da anterior e continua sem `ABC`.

!!! exemplo "Exemplo: `BAABCBCCABCAC`"

    | Letras lidas | Sobra antes | O que acontece | Sobra depois |
    |---|---|---|---|
    | `BAABC` | `BAABC` | termina em `ABC` | `BA` |
    | `BC` | `BABC` | termina em `ABC` | `B` |
    | `CABC` | `BCABC` | termina em `ABC` | `BC` |
    | `AC` | `BCAC` | nada | `BCAC` |

    A resposta é `BCAC`. A segunda remoção usou o `A` que tinha ficado da primeira.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{n}$

</div>

## Código

```cpp title="Take ABC"
--8<-- "editoriais/problemas/abc328-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Apagar com `s.erase(...)` no meio da string, que empurra todas as letras seguintes.

    -   Comparar as três últimas letras sem conferir se há pelo menos três.

    -   Estranhar uma resposta vazia. Com `ABCABC`, não sobra nada, e está certo.

**No guia:** [Seção 2.4](../../02-cpp-e-stl/adaptadores.md) (pilha, fila e fila de prioridade).

**Testes:** os 3 casos oficiais, 600 strings aleatórias contra a simulação direta e dois casos com quase $2 \cdot 10^5$ letras (menos de 0,01 s). Sem envio ao juiz.

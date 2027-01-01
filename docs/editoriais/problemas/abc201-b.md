---
title: "Do you know the second highest mountain?"
description: "Editorial em português de Do you know the second highest mountain?, do AtCoder Beginner Contest 201, problema B."
problema: https://atcoder.jp/contests/abc201/tasks/abc201_b
---

# Do you know the second highest mountain?

<!-- editorial:problema -->

## Enunciado resumido

São dados o nome e a altura de $N$ montanhas, todas com nomes e alturas diferentes. Imprima o nome da segunda mais alta.

**Limites:** $2 \le N \le 1000$, alturas de 1 a $10^5$ e nomes de até 15 letras ou algarismos. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se você ordenar só as alturas, como descobrir o nome depois?

??? dica "Dica 2"

    Como ordenar os nomes junto com as alturas?

## Solução

**Nome e altura andam juntos.** Ordenar só as alturas perde a ligação com os nomes. Guarde cada montanha em um par `(altura, nome)` e ordene os pares.

O C++ compara pares pelo primeiro campo e só olha o segundo se houver empate. Com a altura na frente, a ordenação é por altura, e o nome vai junto.

Depois de ordenar em ordem crescente, a mais alta está na posição $N - 1$ e a segunda mais alta, na $N - 2$.

!!! exemplo "Exemplo: o segundo caso oficial"

    | Posição | Altura | Nome |
    |---:|---:|---|
    | 0 | 3189 | Aino |
    | 1 | 3190 | Okuhotaka |
    | **2** | **3193** | **Kita** |
    | 3 | 3776 | Fuji |

    Com $N = 4$, a resposta está na posição 2: `Kita`.

**Sem ordenar.** Também dá para percorrer a lista guardando a maior e a segunda maior. É mais rápido, mas tem mais casos para errar. Com $N \le 1000$, não faz diferença.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Do you know the second highest mountain?"
--8<-- "editoriais/problemas/abc201-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Colocar o nome no primeiro campo do par. A ordenação seria alfabética.

    -   Trocar a ordem da leitura: a entrada traz o nome antes da altura.

    -   Imprimir a altura em vez do nome.

**No guia:** [Seção 2.1](../../02-cpp-e-stl/recursos.md) (recursos essenciais de C++ moderno) e [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) (ordenação e aplicações).

**Testes:** os 3 casos oficiais e cerca de 300 listas aleatórias de até 40 montanhas. Sem envio ao juiz.

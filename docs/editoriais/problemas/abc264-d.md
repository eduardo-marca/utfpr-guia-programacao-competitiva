---
title: '"redocta".swap(i,i+1)'
description: "Editorial em português de redocta.swap(i,i+1), do AtCoder Beginner Contest 264, problema D."
problema: https://atcoder.jp/contests/abc264/tasks/abc264_d
---

# "redocta".swap(i,i+1)

<!-- editorial:problema -->

## Enunciado resumido

É dada uma string com as letras de `atcoder` em alguma ordem. Cada operação troca duas letras vizinhas. Qual é o menor número de operações para formar `atcoder`?

**Limites:** a string é uma permutação das 7 letras de `atcoder`. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Dê a cada letra a posição dela em `atcoder`. O que o problema passa a pedir?

??? dica "Dica 2"

    Uma troca de vizinhos muda a ordem relativa de quantos pares de letras?

??? dica "Dica 3"

    Quantos pares estão na ordem errada no começo? E no fim?

## Solução

**Trocar letras por números.** Numere as letras pela posição em `atcoder`: `a` é 0, `t` é 1, `c` é 2, e assim por diante. O problema vira: ordenar os números trocando vizinhos.

**Inversões.** Uma inversão é um par em que o maior vem antes do menor. A sequência está ordenada quando não há nenhuma.

Uma troca de vizinhos só muda a ordem entre os dois trocados. Todos os outros pares continuam como estavam. Então cada troca muda o número de inversões em exatamente 1:

- **não dá para usar menos trocas que inversões**, porque cada uma desfaz no máximo uma;
- **dá para usar exatamente esse número.** Enquanto a sequência não está ordenada, existem dois vizinhos fora de ordem. Trocá-los desfaz uma inversão.

A resposta é o número de inversões. Com 7 letras, dois laços bastam.

<figure class="figura" markdown="span">
![As letras de catredo em cima ligadas às mesmas letras de atcoder embaixo. Cada cruzamento de duas linhas é uma inversão.](../../assets/figuras/editoriais/problemas/abc264-d.svg){ .diagrama }
</figure>

Na figura, cada par de linhas que se cruza é uma inversão. À esquerda, são 2 pares. À direita, quatro linhas passam pelo mesmo ponto e formam 6 pares.

!!! exemplo "Exemplo: `catredo`"

    Os números são $2, 0, 1, 6, 5, 4, 3$.

    | Número | Menores que vêm depois | Inversões |
    |---:|---|---:|
    | 2 | 0, 1 | 2 |
    | 6 | 5, 4, 3 | 3 |
    | 5 | 4, 3 | 2 |
    | 4 | 3 | 1 |

    O total é $2 + 3 + 2 + 1 = 8$.

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2}$

**Memória:** $\bigO{n}$

</div>

Aqui, $n = 7$. Para sequências grandes, as inversões podem ser contadas em $n \log n$ com o *merge sort*.

## Código

```cpp title="redocta.swap(i,i+1)"
--8<-- "editoriais/problemas/abc264-d.cpp"
```

!!! cuidado "Erros comuns"

    -   Contar quantas letras estão fora do lugar. Em `catredo`, são as 7, e a resposta é 8.

    -   Comparar as letras pelo alfabeto. A ordem que vale é a da palavra `atcoder`.

**No guia:** [Seção 3.2](../../03-tecnicas-fundamentais/ordenacao.md) (ordenação e aplicações) e [Seção 4.5](../../04-paradigmas/divisao-conquista.md#merge-sort-e-contagem-de-inversões) (*merge sort* e contagem de inversões).

**Testes:** os 3 casos oficiais e 1200 das 5040 strings possíveis, contra uma busca em largura que calcula a distância de todas. Sem envio ao juiz.

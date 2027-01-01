---
title: "Painting Balls with AtCoDeer"
description: "Editorial em português de Painting Balls with AtCoDeer, do AtCoder Beginner Contest 46, problema B."
problema: https://atcoder.jp/contests/abc046/tasks/abc046_b
---

# Painting Balls with AtCoDeer

<!-- editorial:problema -->

## Enunciado resumido

De quantas formas dá para pintar $N$ bolas em fila com $K$ cores, sem que duas vizinhas tenham a mesma cor?

**Limites:** $1 \le N \le 1000$ e $2 \le K \le 1000$. A resposta é no máximo $2^{31} - 1$. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Pinte da esquerda para a direita. Quantas opções tem a primeira bola?

??? dica "Dica 2"

    E a segunda? E a terceira? Alguma escolha anterior muda a **quantidade** de opções?

## Solução

**Uma bola por vez.** Pinte da esquerda para a direita:

- a primeira pode ter qualquer uma das $K$ cores;
- cada uma das outras pode ter qualquer cor, menos a da bola anterior: $K - 1$ opções.

A cor proibida depende do que foi escolhido antes, mas a **quantidade** de opções é sempre $K - 1$. Quando isso acontece, as quantidades se multiplicam. É o princípio multiplicativo:

$$K \cdot (K - 1)^{N - 1}$$

!!! exemplo "Exemplo: $N = 3$ e $K = 3$, com as cores A, B e C"

    | Primeira | Segunda | Terceira |
    |---|---|---|
    | A | B | A ou C |
    | A | C | A ou B |
    | B | A | B ou C |
    | B | C | A ou B |
    | C | A | B ou C |
    | C | B | A ou C |

    São $3 \cdot 2 \cdot 2 = 12$ formas.

**Cabe?** O enunciado garante que a resposta final cabe em um `int`. Como cada multiplicação por $K - 1 \ge 1$ não diminui o valor, os resultados intermediários também cabem.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Painting Balls with AtCoDeer"
--8<-- "editoriais/problemas/abc046-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar `pow`, que devolve `double`. Com números grandes, pode haver erro no último algarismo.

    -   Escrever $K^N$ menos alguma correção. Contar e descontar aqui é mais difícil do que construir.

    -   Multiplicar $N$ vezes por $K - 1$. A primeira bola tem $K$ opções.

**No guia:** [Seção 11.1](../../11-combinatoria-e-probabilidade/principios.md) (princípios de contagem).

**Testes:** os 2 casos oficiais, todos os $N$ até 5 com $K$ até 5 contra a geração de todas as pinturas e três casos maiores. Sem envio ao juiz.

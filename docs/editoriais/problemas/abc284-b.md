---
title: "Multi Test Cases"
description: "Editorial em português de Multi Test Cases, do AtCoder Beginner Contest 284, problema B."
problema: https://atcoder.jp/contests/abc284/tasks/abc284_b
---

# Multi Test Cases

<!-- editorial:problema -->

## Enunciado resumido

A entrada tem $T$ casos de teste. Em cada um, há $N$ inteiros positivos. Para cada caso, diga quantos são ímpares.

**Limites:** $1 \le T, N \le 100$ e $1 \le A_i \le 10^9$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se a entrada tivesse um caso só, como seria o programa?

??? dica "Dica 2"

    Como repetir esse programa $T$ vezes sem misturar a contagem de um caso com a do outro?

## Solução

**Um caso de cada vez.** Com um caso só, basta ler os números e contar os que têm resto 1 na divisão por 2.

Para vários casos, coloque essa solução em uma função e chame a função $T$ vezes. As variáveis criadas dentro dela nascem de novo a cada chamada, então o contador sempre começa do zero.

Não é preciso guardar as respostas até o fim. O juiz compara só o texto da saída, e imprimir cada resposta logo depois de ler o caso dá o mesmo texto.

!!! exemplo "Exemplo: o caso oficial"

    | Caso | Números | Ímpares | Saída |
    |---:|---|---|---:|
    | 1 | 1, 2, 3 | 1, 3 | 2 |
    | 2 | 20, 23 | 23 | 1 |
    | 3 | 6, 10, 4, 1, 5, 9, 8, 6, 5, 1 | 1, 5, 9, 5, 1 | 5 |
    | 4 | 1000000000 | nenhum | 0 |

<div class="complexidade" markdown>

**Tempo:** $\bigO{T \cdot N}$

**Memória:** $\bigO{1}$

</div>

Esse formato é muito comum no Codeforces. Vale a pena ter a função `resolve` e o `while (t--)` no seu modelo de código.

## Código

```cpp title="Multi Test Cases"
--8<-- "editoriais/problemas/abc284-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Declarar o contador fora do laço dos casos e esquecer de zerar.

    -   Sair da função antes de ler todos os números do caso. O próximo caso começaria a ler no lugar errado.

    -   Ler só o primeiro caso.

**No guia:** [Seção 1.6](../../01-introducao/io-rapido.md) (entrada e saída eficientes).

**Testes:** o caso oficial e 300 entradas aleatórias com até 8 casos cada. Sem envio ao juiz.

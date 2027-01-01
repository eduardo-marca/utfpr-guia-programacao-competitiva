---
title: "Card Game for Two"
description: "Editorial em português de Card Game for Two, do AtCoder Beginner Contest 88, problema B."
problema: https://atcoder.jp/contests/abc088/tasks/abc088_b
---

# Card Game for Two

<!-- editorial:problema -->

## Enunciado resumido

Há $N$ cartas com números. Alice e Bob pegam uma carta por vez, e Alice começa. Cada um quer a maior soma possível. Com os dois jogando da melhor forma, quanto a soma de Alice supera a de Bob?

**Limites:** $1 \le N \le 100$ e $1 \le a_i \le 100$. Tempo de 2 segundos e memória de 256 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Na sua vez, há algum motivo para deixar a maior carta na mesa?

??? dica "Dica 2"

    Se cada um sempre pega a maior que sobrou, em que ordem as cartas saem?

## Solução

**Pegar sempre a maior.** Uma carta vale o mesmo para os dois jogadores, e pegar uma não impede de pegar outra depois. Se você deixa a maior na mesa, o adversário pode levá-la.

**Por que isso é ótimo.** Suponha que você pegue uma carta menor, $y$, e deixe a maior, $x$. Compare com a jogada que pega $x$ e deixa $y$: a mesa fica igual, exceto por ter $y$ no lugar de $x$. Em qualquer sequência de jogadas, quem ficar com essa carta ganha $y$ em vez de $x$:

- se for você, sua soma é a mesma, porque só trocou a ordem das duas;
- se for o adversário, você fica com $x$ em vez de $y$, e ele, com $y$ em vez de $x$. Você sai ganhando.

Nos dois casos, pegar a maior não é pior.

**O programa.** As cartas saem em ordem decrescente. Ordene assim e percorra: as posições $0, 2, 4, \dots$ são de Alice (some), e as $1, 3, 5, \dots$ são de Bob (subtraia).

!!! exemplo "Exemplo: cartas 20, 18, 2 e 18"

    Em ordem decrescente: $20, 18, 18, 2$.

    | Jogada | Quem | Carta | Diferença |
    |---:|---|---:|---:|
    | 1 | Alice | 20 | 20 |
    | 2 | Bob | 18 | 2 |
    | 3 | Alice | 18 | 20 |
    | 4 | Bob | 2 | 18 |

    A resposta é 18.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N \log N}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Card Game for Two"
--8<-- "editoriais/problemas/abc088-b.cpp"
```

!!! cuidado "Erros comuns"

    -   Ordenar em ordem crescente e começar a somar pela menor carta.

    -   Escrever `>=` na função de comparação. Ela precisa ser estrita: com cartas iguais, `>=` pode até derrubar o programa.

**No guia:** [Seção 2.1](../../02-cpp-e-stl/recursos.md) (recursos essenciais de C++ moderno) e [Seção 4.4](../../04-paradigmas/gulosos.md) (algoritmos gulosos).

**Testes:** os 3 casos oficiais e 300 jogos aleatórios de até 8 cartas, contra a busca que testa todas as jogadas. Sem envio ao juiz.

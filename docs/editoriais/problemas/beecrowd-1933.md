---
title: "Tri-du"
description: "Editorial em português de Tri-du, da primeira fase da Maratona SBC de 2015."
problema: https://judge.beecrowd.com/pt/problems/view/1933
---

# Tri-du

<!-- editorial:problema -->

## Enunciado resumido

No Tri-du, cada jogador recebe três cartas com valores de $1$ a $13$, e os naipes não contam. Uma trinca (três valores iguais) ganha de um par (dois iguais). Entre duas trincas ou entre dois pares, ganha o de maior valor. Nos outros casos ninguém ganha. Você já tem as cartas $A$ e $B$. Diga o valor da terceira carta que dá a maior chance de vitória.

**Limites:** $1 \le A, B \le 13$. O baralho tem $4$ cartas de cada valor. Tempo de 1 segundo e memória de 200 MB no beecrowd.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Nenhuma conta de probabilidade é necessária. Que mãos você consegue formar se $A$ e $B$ são iguais? E se são diferentes?

??? dica "Dica 2"

    Com cartas diferentes, a terceira pode repetir $A$ ou repetir $B$. Qual dos dois pares ganha de mais mãos?

## Solução

O enunciado fala em probabilidade, mas a pergunta é só **qual é a melhor mão que dá para formar**. Uma mão melhor ganha de tudo o que a pior ganha, e de mais algumas.

**Cartas iguais.** Se $A = B$, você já tem um par. Repetindo o valor, forma uma trinca, que ganha de todos os pares e das trincas menores. Nenhuma outra carta faz melhor. A resposta é $A$.

**Cartas diferentes.** A trinca é impossível. O melhor que dá é um par, com o valor $A$ ou $B$. O par maior ganha de mais pares, então a resposta é o maior dos dois. Uma terceira carta diferente das duas não forma nada e nunca ganha.

**Uma conta só.** Quando $A = B$, o maior dos dois também é $A$. Então `max(A, B)` cobre os dois casos.

!!! exemplo "Exemplo: três pares de cartas"

    | $A$ | $B$ | Melhor mão | Resposta |
    |---|---|---|---|
    | 10 | 7 | par de $10$ | 10 |
    | 2 | 2 | trinca de $2$ | 2 |
    | 1 | 13 | par de $13$ | 13 |

    As duas primeiras linhas são os exemplos da prova.

<div class="complexidade" markdown>

**Tempo:** $\bigO{1}$

**Memória:** $\bigO{1}$

</div>

## Código

```cpp title="Tri-du"
--8<-- "editoriais/problemas/beecrowd-1933.cpp"
```

!!! cuidado "Erros comuns"

    -   Tentar calcular a probabilidade. Funciona, mas toma tempo de prova num problema de uma linha.

    -   Achar que o par precisa ser completado com a primeira carta. A ordem de $A$ e $B$ não importa.

    -   Seguir a intuição do truco ou do pôquer. Aqui não há sequência nem carta alta: sem par nem trinca, a mão não ganha.

**No guia:** [Seção 1.8](../../01-introducao/depuracao.md) (depuração e testes) e [Seção 1.4](../../01-introducao/lendo-problema.md) (como ler um enunciado).

**Testes:** os 2 exemplos oficiais e todos os pares de cartas contra o cálculo exato da chance de vitória para cada terceira carta, com as $49$ cartas que sobram no baralho. Sem envio ao juiz.

---
title: "Misère Nim"
description: "Editorial em português de Misère Nim, do HackerRank."
problema: https://www.hackerrank.com/challenges/misere-nim-1/problem
---

# Misère Nim

<!-- editorial:problema -->

## Enunciado resumido

Há $n$ pilhas de pedras. Dois jogadores se alternam, e cada um tira uma ou mais pedras de **uma única** pilha. Quem tira a **última pedra perde**. Os dois jogam da melhor forma. Para cada caso, diga quem vence: `First` ou `Second`.

**Limites:** $1 \le T \le 100$ casos, $1 \le n \le 100$ e $1 \le s_i \le 10^9$. A página não mostra o tempo limite.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se todas as pilhas têm só uma pedra, ninguém tem escolha. Quem vence?

??? dica "Dica 2"

    Agora imagine uma única pilha grande e várias pilhas de uma pedra. Quem joga pode deixar a quantidade de pilhas de $1$ par ou ímpar, como quiser.

??? dica "Dica 3"

    Com duas ou mais pilhas grandes, jogue como no Nim comum. O que o XOR diz sobre quem chega primeiro na situação da dica 2?

## Solução

**Por que não basta inverter o Nim.** No Nim comum, quem tira a última pedra vence, e o primeiro ganha quando o XOR das pilhas é diferente de zero. Parece que aqui bastaria trocar as respostas. Não basta: com uma pilha de $5$, o primeiro vence nos dois jogos. No Nim comum ele tira as $5$. Aqui ele tira $4$ e deixa a última para o outro.

Chamamos de **grande** uma pilha com $2$ pedras ou mais. São três situações.

**1. Nenhuma pilha grande.** Cada jogada acaba com uma pilha, e ninguém escolhe nada. Com uma quantidade **par** de pilhas, o segundo tira a última e perde. O primeiro vence. Com uma quantidade ímpar, ele perde.

**2. Exatamente uma pilha grande.** Quem joga **sempre vence**. Ele pode tirar a pilha grande inteira ou deixar uma pedra nela. Uma das duas opções deixa uma quantidade ímpar de pilhas de $1$ para o adversário, que perde pela situação 1.

<figure class="figura" markdown="span">
![Pilhas 1, 1, 1 e 4. Quem joga tira as 4 pedras, deixa três pilhas de 1, e o adversário acaba tirando a última.](../../assets/figuras/editoriais/problemas/hackerrank-misere-nim.svg){ .diagrama }
</figure>

**3. Duas ou mais pilhas grandes.** Os dois querem estar na vez quando sobrar uma única pilha grande. A regra é a do Nim comum: quem joga vence se o XOR é diferente de zero. Veja por quê:

- **XOR diferente de zero:** existe uma jogada que deixa o XOR igual a zero. Se ainda sobra uma pilha grande, sobram pelo menos duas, porque com uma só o bit alto dela ficaria sozinho e o XOR não seria zero. Ela não pode acabar com todas as grandes, já que mexe em uma só.
- **XOR igual a zero:** qualquer jogada deixa o XOR diferente de zero. O adversário recebe a situação 2 ou a situação 3 com XOR diferente de zero, e vence.

O jogo sempre termina, então quem mantém essa vantagem chega à situação 2 na sua vez.

**Juntando tudo.** Na situação 2, o XOR também é sempre diferente de zero. Então bastam duas regras:

| Existe pilha grande? | O primeiro vence se |
|---|---|
| sim | XOR $\ne 0$ |
| não | XOR $= 0$ (quantidade par de pilhas) |

!!! exemplo "Exemplo: os casos da página"

    | Pilhas | Há grande? | XOR | Resposta |
    |---|---|---|---|
    | $1, 1$ | não | $0$ | `First` |
    | $2, 1, 3$ | sim | $0$ | `Second` |
    | $1, 1, 1$ | não | $1$ | `Second` |
    | $1, 2, 2$ | sim | $1$ | `First` |

<div class="complexidade" markdown>

**Tempo:** $\bigO{n}$

**Memória:** $\bigO{1}$

</div>

A complexidade é por caso de teste.

## Código

```cpp title="Misère Nim"
--8<-- "editoriais/problemas/hackerrank-misere-nim.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar a regra do Nim comum sempre. Ela erra quando todas as pilhas têm uma pedra.

    -   Inverter a resposta do Nim comum sempre. Ela erra quando há uma pilha grande.

    -   Olhar só a paridade de $n$ quando existe uma pilha grande.

**No guia:** [Seção 13.4](../../13-teoria-dos-jogos/variacoes.md#misère-nim) (Misère Nim) e [Seção 13.2](../../13-teoria-dos-jogos/nim.md) (Nim).

**Testes:** os casos da página, todas as 251 combinações de até 5 pilhas com até 5 pedras contra a busca completa do jogo e um caso com os limites máximos (0,02 s). Sem envio ao juiz.

---
title: "Second Choice Election"
description: "Editorial em português de Second Choice Election, do AtCoder Beginner Contest 483."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Second Choice Election

<!-- editorial:abc483/c -->

## Enunciado resumido

Uma eleição tem $N$ candidatos e $M$ eleitores. O eleitor $i$ prefere o candidato $A_i$ e tem $B_i$ como segunda opção. Quando exatamente um candidato desiste, quem o preferia vota na segunda opção, e os outros votam na primeira. Vence o mais votado entre os que não desistiram; no empate, o de menor número. Para cada $k$ de $1$ a $N$, diga quem vence se só o candidato $k$ desistir.

**Limites:** $2 \le N \le 2 \cdot 10^5$; $1 \le M \le 2 \cdot 10^5$; $A_i \ne B_i$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Se o candidato $k$ desiste, quais eleitores mudam de voto? Somando todos os $k$, quantas mudanças acontecem no total?

??? dica "Dica 2"

    Quem não recebeu votos novos tem a mesma votação de antes. Entre esses, só um candidato interessa.

??? dica "Dica 3"

    O melhor de antes pode ser o próprio $k$. O que guardar para esse caso?

## Solução

Seja $v_c$ a quantidade de eleitores que têm $c$ como primeira opção.

**Pouca coisa muda.** Quando $k$ desiste, só mudam de voto os $v_k$ eleitores que o preferiam. Cada eleitor tem uma única primeira opção, então a soma de todas essas mudanças, para todos os $k$, é $v_1 + \cdots + v_N = M$. Podemos refazer os votos transferidos em cada caso; o que não podemos é olhar todos os candidatos de novo.

**Quem pode vencer.** Os candidatos que sobram são de dois tipos:

-   os que *receberam* votos de $k$: são no máximo $v_k$, e testamos todos;

-   os que não receberam: a votação é a de antes, e basta o melhor deles.

Para o segundo tipo, usamos o melhor candidato $p$ da votação original, sem contar $k$. Se $p$ também recebeu votos, não há problema: a comparação usa a votação atualizada dele, e ele continua à frente de todos os que não receberam nada.

**Guardar os dois melhores.** O melhor sem contar $k$ é o primeiro colocado da votação original ou, quando o próprio $k$ é o primeiro, o segundo. Os dois são calculados uma única vez.

**Implementação.** Para cada $k$, somamos os votos transferidos, comparamos os candidatos que os receberam com $p$ e depois desfazemos as somas. A função `ganha` concentra a regra de desempate.

**Por que a ideia ingênua falha.** Recontar tudo para cada $k$ custa $N(N + M) = 8 \cdot 10^{10}$ operações.

!!! exemplo "Exemplo: primeiro exemplo do enunciado"

    A votação original é $v = (2, 2, 1, 1, 0)$. Pelo desempate, o primeiro é o candidato $1$ e o segundo é o $2$.

    | Desiste | Melhor de antes | Recebem votos | Vence |
    |---|---|---|---|
    | 1 | 2, com 2 votos | 3 passa a ter 3 | **3** |
    | 2 | 1, com 2 votos | 1 passa a ter 4 | **1** |
    | 3 | 1, com 2 votos | 4 passa a ter 2 | **1** (desempate) |
    | 4 | 1, com 2 votos | 2 passa a ter 3 | **2** |
    | 5 | 1, com 2 votos | ninguém | **1** |

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + M}$

**Memória:** $\bigO{N + M}$

</div>

## Código

```cpp title="Second Choice Election"
--8<-- "editoriais/abc483/c.cpp"
```

!!! cuidado "Erros comuns"

    -   Guardar só o primeiro colocado e não ter resposta quando é ele quem desiste.

    -   Esquecer o desempate pelo menor número, tanto na escolha dos dois melhores quanto na comparação final.

    -   Zerar o vetor de votos inteiro a cada $k$, o que volta a custar $N^2$. É preciso desfazer só o que foi somado.

**No guia:** [Seção 3.1](../../03-tecnicas-fundamentais/complexidade.md), para a soma dos custos de todos os $k$.

**Testes:** o exemplo oficial, 5000 casos aleatórios com $N \le 7$ e $M \le 12$ contra a recontagem completa e um caso com $N = M = 2 \cdot 10^5$. Sem envio ao juiz.

---
title: "Go--"
description: "Editorial em português de Go--, da primeira fase da Maratona SBC de 2016."
problema: https://judge.beecrowd.com/pt/problems/view/2241
---

# Go--

<!-- editorial:problema -->

## Enunciado resumido

Um tabuleiro $N \times N$ tem $P$ pedras pretas e $P$ pedras brancas, todas em casas diferentes. Considere todos os quadrados formados por casas do tabuleiro, de lado $1$ até $N$. Um quadrado é das pretas se tem pelo menos uma pedra preta e nenhuma branca, e é das brancas se tem pelo menos uma branca e nenhuma preta. Quadrados vazios ou com as duas cores não são de ninguém. Imprima quantos são das pretas e quantos são das brancas.

**Limites:** $2 \le N \le 500$, $1 \le P \le 500$ e $P \le N^2/2$. Os limites são os do caderno da prova. O tempo limite do beecrowd está a conferir na página do problema.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quantos quadrados existem num tabuleiro $500 \times 500$? Dá para olhar todos eles, se cada um for rápido?

??? dica "Dica 2"

    Para decidir de quem é um quadrado, bastam dois números: quantas pedras pretas e quantas brancas há nele.

??? dica "Dica 3"

    Você já sabe achar a soma de um trecho de um vetor com uma subtração. Como fazer o mesmo com um retângulo de uma matriz?

## Solução

**Quantos quadrados existem.** Um quadrado fica definido pelo canto inferior direito e pelo lado $k$. Há $(N - k + 1)^2$ quadrados de lado $k$, e a soma para todos os lados é

$$
1^2 + 2^2 + \dots + N^2 = \frac{N(N+1)(2N+1)}{6},
$$

que para $N = 500$ dá $41\,791\,750$. Olhar todos é viável, desde que cada um custe poucas operações.

**Por que a ideia ingênua falha.** Percorrer as casas de cada quadrado custa $k^2$ por quadrado. Somando tudo, são cerca de $N^5/30 \approx 10^{12}$ operações.

**Contar pedras em tempo constante.** Seja $S_{i,j}$ o número de pedras pretas no retângulo que vai da casa $(1, 1)$ até $(i, j)$. Para contar as pretas do quadrado de lado $k$ que termina em $(i, j)$:

<figure class="figura" markdown="span">
![Quatro cópias do tabuleiro com o mesmo quadrado marcado. A região cinza de cada uma é: até (i, j), com sinal positivo; até (i−k, j), subtraída; até (i, j−k), subtraída; e até (i−k, j−k), somada de volta.](../../assets/figuras/editoriais/problemas/beecrowd-2241.svg){ .diagrama }
</figure>

Partimos do retângulo grande, tiramos a faixa de cima e tiramos a faixa da esquerda. O canto de cima à esquerda foi tirado duas vezes, então o devolvemos uma vez:

$$
S_{i,j} - S_{i-k,j} - S_{i,j-k} + S_{i-k,j-k}.
$$

A própria tabela $S$ é montada com a mesma ideia: $S_{i,j}$ é o valor da casa mais $S_{i-1,j} + S_{i,j-1} - S_{i-1,j-1}$. Fazemos uma tabela para as pretas e outra para as brancas, e a linha e a coluna $0$ ficam zeradas para as bordas não precisarem de `if`.

**Juntando.** Para cada canto $(i, j)$ e cada lado $k$ de $1$ a $\min(i, j)$, contamos as duas cores e somamos $1$ para quem for dono do quadrado. Cada quadrado aparece uma única vez, porque o canto e o lado o definem.

!!! exemplo "Exemplo: primeiro exemplo da prova"

    O tabuleiro é $2 \times 2$, com uma pedra preta em $(1, 1)$ e uma branca em $(2, 2)$. São $4 + 1 = 5$ quadrados:

    | Quadrado | Pretas | Brancas | Dono |
    |---|---|---|---|
    | lado 1 em $(1, 1)$ | 1 | 0 | pretas |
    | lado 1 em $(1, 2)$ | 0 | 0 | ninguém |
    | lado 1 em $(2, 1)$ | 0 | 0 | ninguém |
    | lado 1 em $(2, 2)$ | 0 | 1 | brancas |
    | lado 2 até $(2, 2)$ | 1 | 1 | ninguém |

    No último, a conta das pretas é $S_{2,2} - S_{0,2} - S_{2,0} + S_{0,0} = 1 - 0 - 0 + 0 = 1$. A resposta é `1 1`.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^3}$

**Memória:** $\bigO{N^2}$

</div>

## Código

```cpp title="Go--"
--8<-- "editoriais/problemas/beecrowd-2241.cpp"
```

!!! cuidado "Erros comuns"

    -   Esquecer de somar de volta o canto $S_{i-k,j-k}$. As pedras dele são descontadas duas vezes, e a contagem pode até ficar negativa.

    -   Misturar as cores na leitura. As $P$ primeiras linhas são das pretas, e as $P$ seguintes, das brancas.

    -   Usar uma tabela só, com $+1$ para preta e $-1$ para branca. Um quadrado com uma de cada soma $0$ e parece vazio, e um com duas pretas e uma branca parece ser das pretas.

    -   Contar como das pretas todo quadrado sem brancas. Os vazios não são de ninguém.

**No guia:** [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md) (somas de prefixo, incluindo a versão em matriz).

**Testes:** os 3 exemplos oficiais, incluindo o de $N = 500$, e 300 tabuleiros aleatórios de até $7 \times 7$ contra a contagem casa a casa. Um tabuleiro $500 \times 500$ com 1000 pedras levou cerca de 0,1 s no nosso computador. Sem envio ao juiz.

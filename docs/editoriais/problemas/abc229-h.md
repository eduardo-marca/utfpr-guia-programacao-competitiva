---
title: "Advance or Eat"
description: "Editorial em português de Advance or Eat, do AtCoder Beginner Contest 229, problema H."
problema: https://atcoder.jp/contests/abc229/tasks/abc229_h
---

# Advance or Eat

<!-- editorial:problema -->

## Enunciado resumido

Em um tabuleiro $N \times N$ há peças brancas e pretas. Takahashi, na vez dele, sobe uma peça branca para a casa vazia logo acima ou come uma peça preta qualquer. Snuke faz o mesmo com as cores trocadas: sobe uma preta ou come uma branca. Quem não consegue jogar perde. Takahashi começa. Quem vence?

**Limites:** $1 \le N \le 8$. Tempo de 2 segundos e memória de 1024 MB.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    As colunas interferem umas nas outras?

??? dica "Dica 2"

    Os dois jogadores têm jogadas diferentes, então Nim não serve. Como medir a vantagem de alguém em uma coluna?

??? dica "Dica 3"

    Uma coluna com uma preta no topo dá a Takahashi uma jogada livre. Quanto vale uma preta na segunda linha?

## Solução

**Colunas independentes.** As peças só andam para cima. O jogo é uma soma de até 8 jogos separados, e cada um tem no máximo $3^8 = 6561$ estados. Precisamos de uma medida que possa ser **somada**.

**Por que Nim não serve.** No Nim, os dois têm as mesmas jogadas. Aqui, cada um mexe em peças diferentes. É um jogo **partidário**.

**Medir a vantagem.** Dê a cada coluna um número, contado a favor de Takahashi. Ele é quantas jogadas de folga Takahashi tem sobre Snuke:

- coluna vazia: 0;
- preta no topo: só Takahashi pode jogar, comendo-a. Vale 1;
- branca no topo: só Snuke pode jogar. Vale −1.

**E uma preta na segunda linha?** Takahashi pode comê-la, e a coluna passa a valer 0. Snuke pode subi-la, e passa a valer 1. O valor fica entre os dois: $\frac{1}{2}$. De fato, duas colunas assim valem juntas o mesmo que uma jogada livre.

**A regra geral.** Seja $l$ o maior valor que Takahashi alcança com uma jogada e $r$ o menor que Snuke alcança. Se $l < r$, o valor da coluna é o número **mais simples** estritamente entre os dois:

1. 0, se couber;
2. senão, o inteiro mais próximo de 0;
3. senão, a fração com o menor denominador entre 2, 4, 8, …

<figure class="figura" markdown="span">
![Valores de seis colunas: preta no topo 1, na segunda linha 1/2, na terceira 1/4; branca no topo −1, na segunda −1/2; branca sobre preta 0.](../../assets/figuras/editoriais/problemas/abc229-h.svg){ .diagrama }
</figure>

Essa regra vale quando $l < r$ em todos os estados. Aqui vale: conferimos por programa todas as 6561 colunas de altura 8. A ideia é que jogar sempre gasta um pouco da própria vantagem.

**Decidir.** Some os valores das colunas. Se o total é positivo, Takahashi vence. Se é negativo, Snuke vence. Se é zero, perde quem joga primeiro, que é Takahashi.

**Frações exatas.** Os denominadores são potências de 2, no máximo 128. O código guarda tudo multiplicado por $2^{40}$, em inteiros.

!!! exemplo "Exemplo: o segundo caso oficial"

    O tabuleiro $2 \times 2$ tem a linha de baixo com duas brancas.

    1. Em cada coluna, a branca está na segunda linha. Takahashi pode subi-la, e a coluna passa a valer −1. Snuke pode comê-la, e passa a valer 0.
    2. O valor é o mais simples entre −1 e 0: $-\frac{1}{2}$.
    3. A soma é $-\frac{1}{2} - \frac{1}{2} = -1$. Snuke vence.

<div class="complexidade" markdown>

**Tempo:** $\bigO{3^N \cdot N}$

**Memória:** $\bigO{3^N}$

</div>

Com memorização, cada coluna diferente é calculada uma vez só.

## Código

```cpp title="Advance or Eat"
--8<-- "editoriais/problemas/abc229-h.cpp"
```

!!! cuidado "Erros comuns"

    -   Usar Sprague-Grundy, que exige as mesmas jogadas para os dois.

    -   Calcular o valor como a média entre $l$ e $r$. Entre $-1$ e 5, o mais simples é 0, não 2.

    -   Dar a vitória a Takahashi com soma 0. Quem começa perde.

    -   Achar que comer serve para as próprias peças. Cada um come as do adversário.

**No guia:** [Seção 13.7](../../13-teoria-dos-jogos/partidarios.md) (jogos partidários).

**Testes:** os 3 casos oficiais, 300 tabuleiros de até $3 \times 3$ contra a busca completa do jogo (Takahashi vence em 128) e três tabuleiros $8 \times 8$ contra outra implementação, com frações. Sem envio ao juiz.

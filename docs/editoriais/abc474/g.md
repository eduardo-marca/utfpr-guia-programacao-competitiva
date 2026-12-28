---
title: "LRUD Moving 2"
description: "Editorial em português de LRUD Moving 2, do AtCoder Beginner Contest 474."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# LRUD Moving 2

<!-- editorial:abc474/g -->

## Enunciado resumido

Uma peça começa na casa $(1, 1)$, no canto superior esquerdo de uma grade $N \times N$. Ela anda uma casa por vez na horizontal ou na vertical, visita cada casa exatamente uma vez e termina em $(N, N)$. Encontre um caminho com exatamente $K$ passos para a direita, ou diga que não existe. Imprima `Yes` e os $N^2 - 1$ passos (`L`, `R`, `U`, `D`), ou `No`. São $T$ casos de teste, e qualquer caminho válido é aceito.

**Limites:** $1 \le T \le 5 \cdot 10^3$; $2 \le N \le 10^3$; $0 \le K \le N^2 - 1$; a soma dos $N^2$ é no máximo $10^6$.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Pinte a grade como um tabuleiro de xadrez. Para quais $N$ existe algum caminho, sem pensar em $K$?

??? dica "Dica 2"

    Qual é o caminho com menos passos para a direita? E o com mais? Liste por força bruta os valores de $K$ possíveis para $N = 3$ e $N = 5$. O que eles têm em comum?

??? dica "Dica 3"

    Comece pelo caminho que desce e sobe pelas colunas. Se você percorrer duas linhas inteiras na horizontal antes, quantos passos para a direita ganha? Como ganhar menos do que isso?

## Solução

**Observação 1: $N$ par é impossível.** Em um tabuleiro de xadrez, cada passo troca a cor da casa. Os cantos $(1,1)$ e $(N,N)$ têm a mesma cor, então o número de passos é par. Mas são $N^2 - 1$ passos, que é ímpar quando $N$ é par.

**Observação 2: $K$ tem um mínimo e um máximo.** Chame de $R$, $L$, $D$ e $U$ as quantidades de passos de cada tipo. A peça avança $N - 1$ colunas e $N - 1$ linhas, então $R - L = N - 1$ e $D - U = N - 1$. Daí:

-   $K = R \ge N - 1$;

-   o total de passos é $(2R - (N-1)) + (2D - (N-1)) = N^2 - 1$. Como $D \ge N - 1$, sobra $2R \le N^2 - 1$, ou seja, $K \le (N^2 - 1)/2$.

**Observação 3: $K$ é sempre par.** Isso não é óbvio, e a força bruta ajuda a descobrir. Para $N = 3$, os valores possíveis são $2$ e $4$; para $N = 5$, são $4, 6, 8, 10$ e $12$. A demonstração vem depois do código. Durante o contest, bastam essa lista e uma construção que alcance todos os outros valores.

**Construção.** Seja $N$ ímpar. Queremos todo $K$ par de $N - 1$ até $(N^2 - 1)/2$. O ponto de partida é o caminho *por colunas*: desce a primeira, passa para a segunda, sobe, e assim por diante. Ele só vai para a direita ao trocar de coluna, então $K = N - 1$, o mínimo. Falta ganhar $E = K - (N - 1)$ passos.

1.  **Ganhar $N - 1$ de uma vez.** Percorra as duas primeiras linhas na horizontal: vá pela primeira, volte pela segunda e desça. A peça chega à primeira coluna da terceira linha, e o problema se repete em uma grade com duas linhas a menos. Fazemos isso enquanto $E \ge N - 1$.

2.  **Ganhar o resto.** Agora $0 \le E < N - 1$, com $E$ par. Se $E > 0$, percorra por colunas até sobrarem $E + 1$ colunas. Nelas, faça um par de linhas na horizontal, que ganha $E$ passos.

3.  **Terminar.** O que resta é um retângulo com número ímpar de linhas e de colunas. Percorra-o por colunas: a última é percorrida para baixo, e o caminho acaba em $(N, N)$.

A figura mostra três caminhos para $N = 5$. No do meio, $E = 6$: o primeiro par de linhas ganha $4$, as duas primeiras colunas são percorridas na vertical, e o par de linhas mais curto ganha os $2$ que faltam.

<figure class="figura" markdown="span">
![Figura explicada no texto](../../assets/figuras/editoriais/abc474/g-1.svg){ .diagrama }
</figure>

**Por que os tamanhos sempre encaixam.** Como $E + 1$ e $N$ são ímpares, o número de colunas percorridas no passo 2 é par, e a peça termina no alto da coluna seguinte, onde o par de linhas deve começar. Também há linhas suficientes: o maior $E$ é $(N - 1)^2 / 2$, que gasta exatamente $(N - 1)/2$ pares e deixa uma linha. Se $E$ ainda não é $0$ depois do passo 1, foram usados menos pares do que isso, e restam pelo menos $3$ linhas.

!!! exemplo "Exemplo: terceiro caso do exemplo"

    Para $N = 5$ e $K = 10$, temos $E = 10 - 4 = 6$. O passo 1 é feito uma vez, com $E = 6 - 4 = 2$. No passo 2, sobram $E + 1 = 3$ colunas depois de percorrer duas. Contando os passos para a direita:

    | **Trecho** | **Passos R** |
    |---|---|
    | linhas 1 e 2, inteiras | 4 |
    | colunas 1 e 2, nas linhas 3 a 5 | 2 |
    | linhas 3 e 4, nas colunas 3 a 5 | 2 |
    | linha 5, nas colunas 3 a 5 | 2 |
    | total | 10 |

    É o caminho do meio na figura. Ele não é o do enunciado, mas também é válido.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N^2} \text{ por caso}$

**Memória:** $\bigO{N^2}$

</div>

## Código

```cpp title="LRUD Moving 2"
--8<-- "editoriais/abc474/g.cpp"
```

## Por que $K$ é sempre par

Seja $N = 2m + 1$ e seja $z$ o número de passos verticais em colunas ímpares. A demonstração tem duas partes.

**Parte 1: $K$ e $z$ têm a mesma paridade.** Contamos os passos que encostam em dois tipos de casa, ambos em colunas ímpares:

-   Há $(m+1)^2$ casas em linha ímpar e coluna ímpar. Cada uma encosta em dois passos do caminho, exceto o começo e o fim, que encostam em um. Então $2(m+1)^2 - 2 = z + a$, em que $a$ é o número de passos horizontais nas linhas ímpares.

-   Há $m(m+1)$ casas em linha par e coluna ímpar, e nenhuma é ponta. Então $2m(m+1) = z + b$, em que $b$ é o número de passos horizontais nas linhas pares.

Os passos horizontais são $a + b = R + L = 2K - 2m$. Somando as duas igualdades e dividindo por $2$, chegamos a $K = 2m^2 + 4m - z$.

**Parte 2: $z$ é par.** Feche o caminho por fora da grade: de $(N, N)$, vá à coluna $N + 1$, suba até a linha $0$, volte à coluna $1$ e desça até $(1, 1)$. O resultado é um polígono sem cruzamentos com vértices em pontos inteiros. Ele passa por todas as $N^2$ casas e por mais $2N + 1$ pontos de fora, e não sobra nenhum ponto inteiro no interior. Pelo teorema de Pick, a área é

$$
\frac{N^2 + 2N + 1}{2} - 1,
$$

qualquer que seja o caminho. A área também é a soma das colunas dos passos verticais, com sinal positivo ao subir e negativo ao descer. A parte de fora contribui sempre com $N(N+1) - 1$. Logo, no caminho,

$$
\sum_{\text{desce}} \text{coluna} - \sum_{\text{sobe}} \text{coluna}
= N(N+1) - 1 - \Bigl(\frac{(N+1)^2}{2} - 1\Bigr)
= \frac{N^2 - 1}{2} = 2m(m+1),
$$

que é par. Na paridade, os sinais não importam e as colunas pares somem: sobra a quantidade de passos verticais em colunas ímpares, que é $z$. Então $z$ é par, e $K$ também.

!!! cuidado "Erros comuns"

    -   Responder `Yes` para $K$ ímpar entre os limites, ou gastar o contest procurando uma construção para ele. Uma força bruta para $N = 3$ e $N = 5$ evita os dois.

    -   Fazer o par de linhas curto com $E$ colunas em vez de $E + 1$. Ir de uma ponta à outra de $w$ colunas dá $w - 1$ passos.

    -   Trocar os eixos. `R` aumenta a coluna, e `D` aumenta a linha, que é contada de cima para baixo.

    -   Imprimir um passo de cada vez com `endl`. São até $10^6$ caracteres: monte a string e imprima de uma vez.

**No guia:** [Seção 16.5](../../16-topicos-adicionais/ad-hoc.md), sobre padrões, invariantes e construções, e [Seção 15.6](../../15-geometria/poligonos.md), com o teorema de Pick.

**Testes:** o exemplo oficial, todos os $K$ para $N \le 6$ contra a lista de todos os caminhos (com as duas contas da demonstração conferidas em cada um), todos os $K$ para $N \le 25$ e 9 casos com $N = 999$ ou $N = 1000$. O teste refaz cada caminho impresso. Sem envio ao juiz.

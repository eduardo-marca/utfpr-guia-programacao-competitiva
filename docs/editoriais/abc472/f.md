---
title: "Centroid of a Slice"
description: "Editorial em português de Centroid of a Slice, do AtCoder Beginner Contest 472."
---

<!-- Gerado por scripts/importar_editoriais.py; não edite à mão. -->

# Centroid of a Slice

<!-- editorial:abc472/f -->

## Enunciado resumido

É dado um polígono convexo $P$ de $N$ vértices, numerados em sentido anti-horário. Cada uma das $Q$ perguntas traz dois vértices não vizinhos $u$ e $v$. O segmento $uv$ corta $P$ em dois polígonos. Seja $P'$ o que fica à direita de quem anda de $u$ para $v$. Imprima as coordenadas do centroide de $P'$, isto é, do centro de massa de uma placa uniforme com essa forma. O erro absoluto ou relativo de cada coordenada pode ser de até $10^{-6}$.

**Limites:** $4 \le N \le 3 \cdot 10^4$; $1 \le Q \le 2 \cdot 10^5$; $|x_i|, |y_i| \le 5 \cdot 10^5$; coordenadas inteiras; todos os ângulos internos são menores que $180$ graus.

## Dicas

Abra uma de cada vez e volte a tentar depois de cada uma.

??? dica "Dica 1"

    Quais vértices de $P$ formam $P'$? Desenhe um caso e compare o sentido $u \to v$ com o sentido anti-horário.

??? dica "Dica 2"

    A área de um polígono é uma soma com uma parcela por aresta. O centroide também pode ser escrito assim.

??? dica "Dica 3"

    As arestas de $P'$ são um trecho contínuo das arestas de $P$ e mais uma. O que se faz para somar trechos contínuos muitas vezes?

## Solução

**Passo 1: os vértices de $P'$.** Em um polígono percorrido em sentido anti-horário, o interior fica à esquerda, e um trecho da borda que vai de $u$ até $v$ fica à *direita* da corda $u \to v$. Então os vértices de $P'$ são $u, u + 1, \ldots, v$, voltando a $1$ depois de $N$. A borda dele é esse caminho mais a corda de volta, $v \to u$.

**Passo 2: o centroide como soma de arestas.** Para uma aresta de $p = (x_p, y_p)$ até $q = (x_q, y_q)$, seja $c = x_p y_q - y_p x_q$. Esse número é o dobro da área, com sinal, do triângulo formado pela origem, $p$ e $q$. O centroide desse triângulo é a média dos três vértices, $\bigl(\frac{x_p + x_q}{3}, \frac{y_p + y_q}{3}\bigr)$. O centroide do polígono é a média desses centroides, com peso igual à área com sinal:

$$
C_x = \frac{\sum (x_p + x_q)\, c}{3 \sum c}, \qquad
C_y = \frac{\sum (y_p + y_q)\, c}{3 \sum c},
$$

com as somas sobre as arestas do polígono em sentido anti-horário. Os triângulos que ficam fora do polígono se cancelam, como na fórmula da área.

**Passo 3: prefixos.** As três somas têm uma parcela por aresta, que não depende da pergunta. Guardamos os prefixos das três, dando *duas voltas* no polígono, para que o caminho de $u$ até $v$ seja um trecho contínuo mesmo quando passa do vértice $N$ para o $1$. Cada pergunta faz uma subtração de prefixos e soma a parcela da corda $v \to u$.

**Passo 4: a precisão.** Os prefixos chegam à ordem de $10^{18}$, e $P'$ pode ser um triângulo minúsculo, com $\sum c$ perto de $1$. A subtração de dois números enormes e quase iguais em `double` perde justamente os algarismos que interessam. Como as coordenadas são inteiras, fazemos todas as somas em inteiros, sem erro nenhum, e usamos ponto flutuante só na divisão final. Com `__int128`, não há risco de overflow.

**Por que a ideia ingênua falha.** Percorrer os vértices de $P'$ em cada pergunta custa até $N$ passos. São $6 \cdot 10^9$ no total.

!!! exemplo "Exemplo: segunda pergunta do primeiro exemplo"

    $u = 5$ e $v = 3$. O caminho é $5 \to 1 \to 2 \to 3$, e $P'$ é a parte cinza.

    <figure class="figura" markdown="span">
    ![Figura explicada no texto](../../assets/figuras/editoriais/abc472/f-1.svg){ .diagrama }
    </figure>

    | aresta | $c$ | $x_p + x_q$ | $y_p + y_q$ | $(x_p + x_q)\,c$ | $(y_p + y_q)\,c$ |
    |---|---|---|---|---|---|
    | $5 \to 1$ | 6 | 6 | 0 | 36 | 0 |
    | $1 \to 2$ | 11 | 5 | 4 | 55 | 44 |
    | $2 \to 3$ | 11 | $-2$ | 5 | $-22$ | 55 |
    | $3 \to 5$ (corda) | $-1$ | $-1$ | 1 | 1 | $-1$ |
    | soma | 27 |  |  | 70 | 98 |

    O centroide é $\bigl(\frac{70}{3 \cdot 27}, \frac{98}{3 \cdot 27}\bigr) = \bigl(\frac{70}{81}, \frac{98}{81}\bigr)$, como no enunciado.

<div class="complexidade" markdown>

**Tempo:** $\bigO{N + Q}$

**Memória:** $\bigO{N}$

</div>

## Código

```cpp title="Centroid of a Slice"
--8<-- "editoriais/abc472/f.cpp"
```

!!! cuidado "Erros comuns"

    -   Calcular a média das coordenadas dos vértices de $P'$. Isso só dá o centroide em triângulos.

    -   Guardar os prefixos em `double`. Em um polígono com $3 \cdot 10^4$ vértices encostado em $(5 \cdot 10^5, 5 \cdot 10^5)$, essa versão errou coordenadas em mais de $20$ unidades.

    -   Esquecer a parcela da corda. Ela só vale zero quando a reta $uv$ passa pela origem.

    -   Trocar $u$ e $v$ quando $u > v$. Isso pega o outro lado da corda; o caminho apenas passa pelo vértice $1$.

**No guia:** [Seção 15.6](../../15-geometria/poligonos.md), com a área e o centroide, e [Seção 3.3](../../03-tecnicas-fundamentais/prefixos.md).

**Testes:** os 2 exemplos oficiais e, contra a divisão em triângulos, todas as diagonais de até $5000$ polígonos aleatórios e $30300$ perguntas em um com $N = 3 \cdot 10^4$. Sem envio ao juiz.

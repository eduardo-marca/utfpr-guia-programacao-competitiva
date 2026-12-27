# Jogos clássicos

<!-- apostila:inicio -->

Alguns jogos aparecem tanto em livros quanto em provas que vale conhecer o resultado de cada um: quando o enunciado é um deles (às vezes disfarçado), a resposta é uma fórmula ou um código curto. Esta seção segue ([Ferguson](../referencia/bibliografia.md#ferguson-game-theory)) e ([Berlekamp et al., 2001](../referencia/bibliografia.md#winning-ways)); os resultados que não são provados aqui foram conferidos por força bruta nos testes dos códigos.

## Jogos de retirar e dividir: Kayles e jogos octais { #octais }

No **Kayles** há uma fila de $n$ pinos de boliche, e cada jogada derruba um pino ou dois pinos vizinhos. Derrubar pinos do meio *divide* a fila em duas filas independentes: a posição vira uma soma, e o seu Grundy é o XOR das partes ([Seção 13.3](sprague-grundy.md)). Assim, $g(n)$ é o mex de $g(a) \oplus g(b)$ sobre todas as formas de tirar $k \in \{1, 2\}$ pinos deixando filas $a$ e $b$, com $a + b = n - k$:

$$
g(0), g(1), \ldots, g(11) = 0, 1, 2, 3, 1, 4, 3, 2, 1, 4, 2, 6.
$$

Kayles faz parte de uma família inteira, os **jogos octais**, de jogos com pilhas em que se retiram $k$ objetos de uma pilha e o resto pode sumir, ficar numa pilha ou ser dividido em duas. Um jogo octal é descrito por um código $0.d_1 d_2 d_3 \ldots$, em que o dígito $d_k$ (de 0 a 7) diz o que é permitido ao retirar $k$ objetos: o bit 1 permite retirar a pilha inteira (se ela tem exatamente $k$ objetos), o bit 2 permite deixar uma pilha não vazia e o bit 4 permite dividir o resto em duas pilhas não vazias. Kayles é $0.77$; o **Dawson’s Kayles**, em que cada jogada derruba exatamente dois pinos vizinhos, é $0.07$; e o Nim é $0.333\ldots$ (qualquer $k$, sem dividir).

A DP calcula $g$ de qualquer jogo octal em $\bigO{n^2}$. Para $n$ até $10^{18}$, use a periodicidade: os valores de Kayles se repetem com período 12 a partir de $n = 71$ ($g(n) = g(n - 12)$ para $n \ge 83$), e os do Dawson’s Kayles, com período 34 a partir de $n = 53$. Não se sabe se todo jogo octal com código finito é periódico, mas os que aparecem em prova costumam ser; a dica da [Seção 13.1](imparciais.md) vale aqui: calcule alguns milhares de valores e procure o período.

**Nim de Lasker.** Uma jogada tira qualquer quantidade de uma pilha *ou* divide uma pilha em duas não vazias, sem tirar nada. Os valores de Grundy seguem um padrão de período 4, que se prova por indução a partir da DP:

$$
g(4k + 1) = 4k + 1,\quad g(4k + 2) = 4k + 2,\quad
g(4k + 3) = 4k + 4,\quad g(4k + 4) = 4k + 3.
$$

<a id="cod-retirar-dividir" class="ancora"></a>

```cpp title="Código 13.5 · Jogos octais (Kayles, Dawson's Kayles) e Nim de Lasker"
--8<-- "13-teoria-dos-jogos/retirar-dividir.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n^2 |d|} \text{ (DP)}; \bigO{1} \text{ com o período}$

**Memória:** $\bigO{n}$

</div>

## Jogo de Wythoff { #wythoff }

**O jogo.** Há duas pilhas, com $x$ e $y$ objetos. Uma jogada tira qualquer quantidade positiva de uma pilha ou a *mesma* quantidade das duas. Quem tira o último objeto vence. É o mesmo que uma rainha de xadrez num tabuleiro, que só anda para baixo, para a esquerda ou na diagonal para baixo e para a esquerda: quem leva a rainha ao canto $(0, 0)$ vence.

!!! teorema "Teorema 13.9 (Wythoff)"

    Seja $\varphi = (1 + \sqrt 5) / 2$. As posições P são os pares $(a_k, b_k)$ e $(b_k, a_k)$, para $k = 0, 1, 2, \ldots$, com

    $$
    a_k = \floor{k \varphi}, \qquad b_k = a_k + k = \floor{k \varphi^2}.
    $$

    Os primeiros são $(0, 0)$, $(1, 2)$, $(3, 5)$, $(4, 7)$, $(6, 10)$ e $(8, 13)$.

??? prova "Ideia da prova"

    Defina $a_k$ como o menor natural que ainda não apareceu entre $a_0, b_0, \ldots, a_{k-1}, b_{k-1}$, e $b_k = a_k + k$. Assim, cada natural positivo aparece exatamente uma vez entre os $a$ e os $b$, e as diferenças $b_k - a_k = k$ são todas distintas. De um par $(a_k, b_k)$, uma jogada numa pilha só muda um número, que já está “usado” pelo par $k$; uma jogada nas duas mantém a diferença $k$ e diminui $a_k$. Nenhuma das duas chega a outro par: os pares são P. De qualquer outra posição há uma jogada para um par (os três casos do [Código 13.6](#cod-wythoff)). Que esses $a_k$ são $\floor{k \varphi}$ é o teorema de Beatty: como $1/\varphi + 1/\varphi^2 = 1$, as sequências $\floor{k\varphi}$ e $\floor{k\varphi^2}$ ($k \ge 1$) dividem os naturais positivos entre si.

<figure class="figura" markdown="span" id="fig-wythoff">
![Posições P do jogo de Wythoff com pilhas até 9. Cada linha, cada coluna e cada diagonal tem no máximo uma posição P.](../assets/figuras/13-teoria-dos-jogos/wythoff.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 13.1.</strong> Posições P do jogo de Wythoff com pilhas até 9. Cada linha, cada coluna e cada diagonal tem no máximo uma posição P.</figcaption>
</figure>

**Sem ponto flutuante.** Com $x, y$ até $10^{18}$, calcular $\floor{k\varphi}$ em `long double` pode errar por 1. Como $k \sqrt 5$ é irracional para $k > 0$,

$$
\floor{k \varphi} = \Floor{\frac{k + k\sqrt 5}{2}}
= \Floor{\frac{k + \floor{\sqrt{5k^2}}}{2}},
$$

e $\floor{\sqrt{5k^2}}$ é uma raiz quadrada inteira, exata com `__int128`. Para achar a jogada vencedora de $(x, y)$, com $x \le y$ e $k = y - x$: se $x > a_k$, tire $x - a_k$ das duas pilhas; se $x < a_k$, então $x$ é algum $a_j$ ou algum $b_j$ com $j < k$, e basta mudar $y$ para $b_j$ ou $a_j$ (achamos $j$ por busca binária, já que $a_j$ e $b_j$ crescem com $j$).

<a id="cod-wythoff" class="ancora"></a>

```cpp title="Código 13.6 · Jogo de Wythoff (exato até 10¹⁸)"
--8<-- "13-teoria-dos-jogos/wythoff.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log^2 \max(x, y)}$

**Memória:** $\bigO{1}$

</div>

## Fibonacci Nim

**O jogo.** Uma pilha tem $n \ge 2$ objetos. O primeiro jogador tira de 1 a $n - 1$; depois, cada jogada tira de 1 até o *dobro* da jogada anterior. Quem tira o último objeto vence.

Pelo **teorema de Zeckendorf**, todo inteiro positivo se escreve de forma única como soma de números de Fibonacci ($1, 2, 3, 5, 8, \ldots$) sem dois consecutivos; a representação sai do algoritmo guloso (tire o maior Fibonacci que cabe e repita). Por exemplo, $20 = 13 + 5 + 2$.

!!! teorema "Teorema 13.10"

    Com $n$ objetos e limite $m$ (o máximo que pode ser tirado agora), o jogador da vez vence se e somente se o menor termo $q$ da representação de Zeckendorf de $n$ satisfaz $q \le m$, e a jogada vencedora é tirar $q$. Na primeira jogada ($m = n - 1$), o primeiro jogador perde se e somente se $n$ é um número de Fibonacci.

A ideia: depois de tirar $q$, o menor termo $q'$ do que sobra é um Fibonacci não consecutivo a $q$, logo $q' > 2q$, e o adversário não consegue tirá-lo inteiro. Qualquer quantidade que ele tire “quebra” o termo $q'$ e deixa um novo menor termo pequeno o bastante para nós. Com $n = 20$, o primeiro tira 2; sobram $18 = 13 + 5$, e o adversário, que só pode tirar até 4, não alcança o 5.

<a id="cod-fibonacci-nim" class="ancora"></a>

```cpp title="Código 13.7 · Fibonacci Nim"
--8<-- "13-teoria-dos-jogos/fibonacci-nim.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{\log n}$

**Memória:** $\bigO{\log n}$

</div>

## Jogo de Euclides

**O jogo.** Há dois números positivos. Uma jogada tira do maior um múltiplo positivo do menor, sem deixá-lo negativo; quem chega a zero vence. As jogadas imitam o algoritmo de Euclides ([Seção 10.1](../10-teoria-dos-numeros/divisibilidade.md)), e o jogo sempre termina.

Seja $a \ge b$. Se $b$ divide $a$, o jogador da vez zera $a$ e vence. Se $a \ge 2b$, ele também vence: das posições alcançáveis, $(a \bmod b + b,\ b)$ só tem uma jogada, para $(b,\ a \bmod b)$, que também é alcançável direto. Uma das duas é perdedora para o adversário, e o jogador escolhe essa. Sobra o caso $b < a < 2b$, em que a única jogada leva a $(b, a - b)$: a resposta é a contrária à dessa posição. Como os números diminuem como no algoritmo de Euclides, a recursão faz $\bigO{\log \min(a, b)}$ passos.

<a id="cod-euclides-jogo" class="ancora"></a>

```cpp title="Código 13.8 · Jogo de Euclides"
--8<-- "13-teoria-dos-jogos/euclides-jogo.cpp"
```

!!! exemplo "Exemplo: Pares $(25, 7)$ e $(24, 15)$"

    Em $(25, 7)$, $25 \ge 14$: o primeiro vence (ele escolhe entre $(11, 7)$ e $(4, 7)$). Em $(24, 15)$, as jogadas são forçadas: $(15, 9)$, $(9, 6)$, $(6, 3)$, e quem recebe $(6, 3)$ zera o 6. Quem joga em $(24, 15)$ perde.

## Chomp { #chomp }

No Chomp, uma barra de chocolate retangular tem a casa do canto inferior esquerdo envenenada. Cada jogada come uma casa e todas as que estão acima e à direita dela; quem come a casa envenenada perde. Pelo roubo de estratégia ([Seção 13.6](estrategias.md)), o primeiro jogador vence em todo tabuleiro maior que $1 \times 1$, mas o argumento não diz *como*, e não se conhece uma regra geral para a jogada vencedora.

Dois casos têm estratégia explícita:

-   **Quadrado $n \times n$**: coma a casa $(1, 1)$, deixando um “L” com dois braços iguais, e depois repita no outro braço o que o adversário fizer num deles.

-   **Duas linhas, $2 \times n$**: coma a casa do canto superior direito. Depois, sempre deixe a linha de baixo com exatamente uma casa a mais que a de cima; o adversário sempre desfaz essa forma, e nós sempre a refazemos.

Nos outros casos, para tabuleiros pequenos, a força bruta resolve. O tabuleiro depois de qualquer sequência de jogadas é uma “escada”: as alturas das colunas não crescem da esquerda para a direita. Há $S = \binom{r + c}{c}$ escadas num tabuleiro $r \times c$ (184 756 para $10 \times 10$), e a memoização sobre as alturas dá a jogada vencedora.

<a id="cod-chomp" class="ancora"></a>

```cpp title="Código 13.9 · Chomp por força bruta"
--8<-- "13-teoria-dos-jogos/chomp.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{S \cdot r c^2 \log S}$

**Memória:** $\bigO{S \cdot c}$

</div>

## Green Hackenbush { #hackenbush }

**O jogo.** Um desenho feito de arestas está apoiado no chão. Uma jogada apaga uma aresta, e tudo o que ficar desconectado do chão cai (some). Quem não tem aresta para apagar perde. Na versão *Green*, todas as arestas podem ser apagadas pelos dois jogadores (o jogo é imparcial).

**Bambus.** Um caminho de $n$ arestas saindo do chão (um **bambu**) é uma pilha de Nim com $n$ objetos: apagar a $i$-ésima aresta deixa um bambu de $i - 1$ arestas. Vários bambus no chão são um Nim.

**Árvores.** Pelo **princípio dos dois-pontos**, vários ramos que saem do mesmo vértice podem ser trocados por um único bambu com o XOR dos seus valores. Uma aresta que liga um vértice a um ramo de valor $g$ forma, com ele, um ramo de valor $g + 1$ (um bambu de $g$ arestas mais uma). Calculando das folhas para a raiz (o chão):

$$
g(v) = \bigoplus_{c \text{ filho de } v} \bigl(g(c) + 1\bigr),
$$

e o valor do desenho é $g(\text{chão})$ ([Figura 13.2](#fig-hackenbush)).

<figure class="figura" markdown="span" id="fig-hackenbush">
![Green Hackenbush numa árvore: cada vértice mostra g(v). O vértice com valor 3 tem dois filhos, de valores 0 e 1: (0 + 1) ⊕ (1 + 1) = 3. No chão, (3 + 1) ⊕ (0 + 1) = 5: o desenho equivale a uma pilha de Nim com 5 objetos.](../assets/figuras/13-teoria-dos-jogos/hackenbush.svg){ .diagrama }
<figcaption markdown="span"><strong>Figura 13.2.</strong> Green Hackenbush numa árvore: cada vértice mostra $g(v)$. O vértice com valor 3 tem dois filhos, de valores 0 e 1: $(0 + 1) \oplus (1 + 1) = 3$. No chão, $(3 + 1) \oplus (0 + 1) = 5$: o desenho equivale a uma pilha de Nim com 5 objetos.</figcaption>
</figure>

**Grafos com ciclos.** Pelo **princípio da fusão**, os vértices de um ciclo podem ser juntados num só vértice sem mudar o valor; as arestas do ciclo viram laços, e cada laço vale 1 (é como um bambu de uma aresta). Juntando assim cada componente 2-aresta-conexa ([Seção 7.8](../07-grafos/pontes.md)), sobra uma árvore cujas arestas são as pontes do grafo, com laços nos vértices. Laços em número par se cancelam no XOR, então cada vértice ganha um $\oplus 1$ se tem um número ímpar de laços. Um triângulo apoiado no chão, por exemplo, vale 1. O [Código 13.10](#cod-hackenbush) faz isso com as pontes do [Código 7.17](../07-grafos/pontes.md#cod-pontes); o chão é o vértice 0 (ligue a ele tudo o que toca o chão).

<a id="cod-hackenbush" class="ancora"></a>

```cpp title="Código 13.10 · Green Hackenbush em grafos"
--8<-- "13-teoria-dos-jogos/hackenbush.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n + m}$

**Memória:** $\bigO{n + m}$

</div>

## Jogos de virar moedas e Mock Turtles

Há uma fila de moedas, umas com a cara para cima. Num **jogo de virar moedas**, uma jogada vira algumas moedas, seguindo uma regra, e a moeda mais à direita entre as viradas precisa ir de cara para coroa (isso garante que o jogo termina). O fato central é que a posição é a *soma* das posições com uma única cara: virar uma moeda que já é coroa equivale a criar um jogo novo, e virar uma moeda duas vezes é o mesmo que não virar, exatamente como o XOR. Logo, o Grundy da posição é o XOR dos Grundy de cada cara sozinha.

No **Mock Turtles**, cada jogada vira 1, 2 ou 3 moedas. Com as posições numeradas a partir de 0, o Grundy de uma cara na posição $x$ é o $x$-ésimo **número odioso** (com quantidade ímpar de bits 1): $1, 2, 4, 7, 8, 11, 13, 14, \ldots$, isto é, $2x$ ou $2x + 1$, o que tiver quantidade ímpar de bits 1. Outros jogos dessa família trocam a regra (virar duas moedas quaisquer, virar moedas consecutivas) e se resolvem da mesma forma: Grundy de uma cara por DP ou por padrão, e XOR sobre as caras.

<a id="cod-mock-turtles" class="ancora"></a>

```cpp title="Código 13.11 · Mock Turtles"
--8<-- "13-teoria-dos-jogos/mock-turtles.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{1} \text{ por moeda}$

**Memória:** $\bigO{1}$

</div>

A [Tabela 13.1](#tab-resultados) resume os resultados deste capítulo para consulta rápida.

<a id="tab-resultados" class="ancora"></a>**Tabela 13.1.** Resultados dos jogos imparciais deste capítulo (P: posição perdedora para quem joga; $g$: número de Grundy) e do Red-Blue Hackenbush.
{ .legenda }

| **Jogo** | **Resultado** |
|---|---|
| Nim | P $\iff a_1 \oplus \cdots \oplus a_n = 0$ |
| Misère Nim | todas $\le 1$: P $\iff$ nº de pilhas não vazias ímpar; senão, como o Nim |
| Staircase Nim | Nim nos degraus ímpares |
| Nim de Moore ($k$) | P $\iff$ em cada bit, nº de pilhas com o bit $\equiv 0 \pmod{k + 1}$ |
| Subtração $\{1..k\}$ | P $\iff n \equiv 0 \pmod{k + 1}$ |
| Poker Nim, Northcott | Nim (Northcott: casas livres entre as peças) |
| Nim de Lasker | $g(4k{+}3) = 4k{+}4$, $g(4k{+}4) = 4k{+}3$; senão $g(n) = n$ |
| Kayles ($0.77$) | $0, 1, 2, 3, 1, 4, 3, 2, 1, 4, 2, 6, \ldots$; período 12 a partir de 71 |
| Dawson's Kayles ($0.07$) | período 34 a partir de 53 |
| Wythoff | P: $(\floor{k\varphi},\ \floor{k\varphi} + k)$ e simétricos |
| Fibonacci Nim | 1º perde $\iff n$ é Fibonacci; jogue o menor termo de Zeckendorf |
| Euclides ($a \ge b$) | vence se $b \mid a$ ou $a \ge 2b$; senão o contrário de $(b, a - b)$ |
| Chomp | 1º vence; $n \times n$: come $(1, 1)$ e espelha; $2 \times n$: baixo $=$ cima $+ 1$ |
| Green Hackenbush | bambu $n$: $n$; árvore: $g(v) = \bigoplus (g(c) + 1)$; ciclo: laços (cada um vale 1) |
| Mock Turtles | XOR, sobre as caras $x$, de $2x$ ou $2x{+}1$ (o de nº ímpar de bits 1) |
| Red-Blue (talo) | $\pm 1$ até a 1ª troca de cor, depois $\pm\frac12, \pm\frac14, \ldots$; soma $> 0$: Left vence |

<!-- apostila:fim -->

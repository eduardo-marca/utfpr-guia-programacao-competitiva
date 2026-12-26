# Teorema de Sprague-Grundy

<!-- apostila:inicio -->

Muitos jogos são **somas** de jogos independentes: várias pilhas, várias peças em tabuleiros separados, e em cada vez o jogador escolhe *um* dos componentes e joga nele. Saber se cada componente é P ou N *não basta* para decidir a soma (duas posições N podem somar P ou N). O teorema de Sprague-Grundy diz exatamente o que guardar de cada componente.

!!! definicao "Definição 13.4 (mex e número de Grundy)"

    O **mex** (*minimum excludant*) de um conjunto de naturais é o menor natural que não está nele: $\operatorname{mex}\{0, 1, 3\} = 2$ e $\operatorname{mex}\{\} = 0$. O **número de Grundy** de uma posição $x$ é

    $$
    g(x) = \operatorname{mex}\{\, g(y) : y \text{ é alcançável de } x
    \text{ em uma jogada} \,\}.
    $$

Uma posição é P se e somente se $g(x) = 0$: se $g(x) = 0$, nenhuma jogada leva a uma posição de Grundy 0; se $g(x) > 0$, alguma leva (pela definição do mex). Além disso, uma posição com $g(x) = k$ se comporta como uma pilha de Nim com $k$ pedras: dela é possível ir para posições com Grundy $0, 1, \ldots, k - 1$ (como diminuir a pilha). Ela também pode ter jogadas para valores maiores, mas essas jogadas podem ser desfeitas pelo adversário e não mudam o resultado.

!!! teorema "Teorema 13.5 (Sprague-Grundy)"

    O número de Grundy de uma soma de jogos imparciais independentes é o XOR dos números de Grundy dos componentes: $g(x_1 + \cdots + x_n) = g(x_1) \oplus \cdots \oplus g(x_n)$. Em particular, a soma é P se e somente se esse XOR é zero.

??? prova "Ideia da prova"

    Seja $s = g(x_1) \oplus \cdots \oplus g(x_n)$. Pelo mesmo argumento do Nim, de uma soma com XOR $s$ conseguimos jogar para qualquer XOR $t < s$ (diminuindo o Grundy de um componente, o que é sempre possível pela definição do mex) e não conseguimos jogar para XOR igual a $s$ (mudar um único componente muda o XOR). Logo, o mex das posições alcançáveis é exatamente $s$.

O Nim é o caso em que cada componente é uma pilha com $g(a) = a$.

**Como usar.** Decomponha a posição em componentes independentes, calcule o Grundy de cada componente (por DP com o mex, ou por um padrão), e faça o XOR. Quando uma jogada *divide* um componente em vários (como no jogo de Grundy abaixo), o Grundy do resultado é o XOR das partes.

<a id="cod-grundy" class="ancora"></a>

```cpp title="Código 13.3 · mex, Grundy de jogo de subtração e do jogo de Grundy"
--8<-- "13-teoria-dos-jogos/grundy.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \cdot k} \text{ (subtração)}, \bigO{n^2} \text{ (divisão)}$

**Memória:** $\bigO{n}$

</div>

!!! exemplo "Exemplo: Subtração $\{1, 3, 4\}$ com várias pilhas"

    Os números de Grundy para $x = 0, 1, \ldots, 13$ são $0, 1, 0, 1, 2, 3, 2,\ 0, 1, 0, 1, 2, 3, 2$ (período 7). Com pilhas $5$, $6$ e $8$: $g = 3 \oplus 2 \oplus 1 = 0$, e o primeiro jogador perde, apesar de cada pilha, sozinha, ser uma posição N.

!!! exemplo "Exemplo: Grundy's Game, CSES"

    Uma jogada divide uma pilha em duas pilhas não vazias de tamanhos diferentes. A posição alcançada é a soma de duas pilhas, com Grundy $g(a) \oplus g(x - a)$, e $g(x)$ é o mex desses valores. A DP é $\bigO{n^2}$, o que não serve para $n = 10^6$. Mas, calculando até alguns milhares, observamos que a última posição P é $x = 1222$; daí em diante o primeiro jogador sempre vence. Esse é um exemplo típico de “calcule e procure o padrão”.

!!! cuidado "Cuidado"

    O teorema vale para jogos *imparciais* na convenção normal (quem não joga perde). Na convenção *misère* (quem não joga vence), ou em jogos em que os jogadores têm jogadas diferentes, ele não se aplica diretamente.

<!-- apostila:fim -->

## Exemplos e detalhes

### Exemplo: duas pilhas com retiradas restritas

Considere em cada pilha as retiradas `{1,3,4}`. Os Grundy values iniciais são:

| Tamanho | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Grundy | 0 | 1 | 0 | 1 | 2 | 3 | 2 | 0 |

Para pilhas de tamanhos 4 e 5, o XOR é $2\oplus3=1$, então a posição é vencedora. O alvo para a segunda pilha é $3\oplus1=2$; ela pode ir de 5 para 4 removendo uma pedra. O novo XOR é $2\oplus2=0$.

Não faça XOR dos tamanhos (`4 xor 5`) — isso seria Nim comum. Faça XOR dos Grundy numbers, que codificam as regras reais de retirada.

### Receita para problemas

1. Verifique que é um jogo imparcial, normal e sem ciclos.
2. Identifique as componentes independentes e confirme que uma jogada mexe em apenas uma delas.
3. Defina o Grundy de uma componente por `mex` dos sucessores.
4. Se uma jogada a divide em partes, use XOR dos Grundy das partes como valor do sucessor.
5. Faça XOR dos valores iniciais. Zero significa derrota com jogo perfeito.

!!! cuidado "Hipóteses do teorema"
    Sprague–Grundy não vale diretamente para jogos misère, jogos com pontuação, jogos com informação incompleta ou jogos em que uma jogada altera duas componentes. Nesses casos, use a análise específica do problema.

Para calcular os valores de cada componente, consulte Números de Grundy. Para a exceção da última jogada perdedora, siga para [Jogos Misère](variacoes.md).

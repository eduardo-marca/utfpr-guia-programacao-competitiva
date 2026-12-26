# Variações de Nim

<!-- apostila:inicio -->

Muitos jogos de maratona são o Nim disfarçado, ou uma pequena variação dele com resposta fechada. Esta seção reúne as mais comuns; todas estão em [Código 13.4](#cod-nim-variacoes).

## Misère Nim

Na convenção **misère**, quem tira o último objeto *perde*.

!!! teorema "Teorema 13.6"

    Se todas as pilhas têm tamanho no máximo 1, o jogador da vez vence se e somente se o número de pilhas não vazias é par. Caso contrário, ele vence se e somente se o XOR das pilhas é diferente de zero (como no Nim normal).

??? prova "Ideia da prova"

    O caso com pilhas de tamanho 1 é só paridade: cada jogada esvazia uma pilha. Com alguma pilha maior que 1, jogue como no Nim normal até o momento em que a sua jogada deixaria só pilhas de tamanho até 1. Nesse momento resta exatamente uma pilha grande, e você escolhe reduzi-la a 0 ou a 1 de modo a deixar um número *ímpar* de pilhas com 1 objeto: o adversário perde a disputa de paridade. Enquanto houver duas pilhas grandes, o adversário não consegue chegar a esse ponto antes de você, pois uma posição de XOR zero não pode ter uma só pilha grande.

## Staircase Nim

Há moedas em degraus $0, 1, \ldots, n$; uma jogada move qualquer quantidade positiva de moedas de um degrau $i > 0$ para o degrau $i - 1$. Quem não pode jogar perde (todas as moedas no chão).

!!! teorema "Teorema 13.7"

    A posição é perdedora se e somente se o XOR das quantidades nos degraus *ímpares* é zero.

??? prova "Demonstração"

    Mover moedas de um degrau ímpar para o par logo abaixo é exatamente uma jogada de Nim nas pilhas ímpares. Se o adversário move $t$ moedas de um degrau par $2j$ para o ímpar $2j - 1$, respondemos movendo as mesmas $t$ moedas de $2j - 1$ para $2j - 2$: o Nim dos degraus ímpares volta ao que era. Como o jogo é finito, essas respostas não podem continuar para sempre, e quem joga a partir de XOR zero acaba sem jogada.

Muitos problemas viram Staircase Nim depois de uma observação: por exemplo, fichas numa linha que só andam para a esquerda sem passar umas pelas outras (os “degraus” são os espaços vazios entre fichas consecutivas).

## Nim de Moore

No **Nim de Moore** ($\text{Nim}_k$), uma jogada retira objetos de qualquer quantidade de pilhas entre 1 e $k$ (com $k = 1$, é o Nim).

!!! teorema "Teorema 13.8"

    Escreva os tamanhos em binário. A posição é perdedora se e somente se, para cada bit, o número de pilhas com aquele bit ligado é múltiplo de $k + 1$.

A prova segue a do Nim: de uma posição com todas as colunas múltiplas de $k + 1$, qualquer jogada mexe em no máximo $k$ pilhas e, olhando o bit mais alto alterado, muda aquela coluna em $1$ a $k$ unidades, o que estraga a divisibilidade; da outra, é possível escolher até $k$ pilhas e consertar as colunas do bit mais alto para o mais baixo.

<a id="cod-nim-variacoes" class="ancora"></a>

```cpp title="Código 13.4 · Misère Nim, Staircase Nim e Nim de Moore"
--8<-- "13-teoria-dos-jogos/nim-variacoes.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n} \text{ (Moore: } \bigO{n \log \max a_i}\text{)}$

**Memória:** $\bigO{1}$

</div>

## Poker Nim e o jogo de Northcott

No **Poker Nim**, além de tirar fichas de uma pilha, o jogador pode *acrescentar* fichas a uma pilha, tiradas de um estoque finito que ganhou antes. As posições perdedoras são as mesmas do Nim (XOR zero). Quem está numa posição vencedora joga como no Nim; se o adversário acrescenta $t$ fichas a uma pilha, basta tirar as mesmas $t$ fichas e voltar à posição anterior. Uma jogada que pode ser desfeita assim é **reversível** e não muda o resultado; como os estoques são finitos, o adversário não consegue repeti-la para sempre.

O **jogo de Northcott** é um Nim disfarçado por essa mesma ideia. Um tabuleiro tem várias linhas, e em cada linha há uma peça branca e uma preta. Na sua vez, o jogador move uma das *suas* peças, numa linha qualquer, para outra casa da mesma linha, sem pular a peça adversária; quem não pode mover perde. Aproximar a peça da adversária diminui a distância entre elas como uma jogada de Nim; afastá-la é reversível (o adversário aproxima a peça dele o mesmo tanto) e, como o tabuleiro é limitado, não pode ser repetido para sempre. Logo, a posição é perdedora se e somente se o XOR das casas livres entre as duas peças de cada linha é zero:

```cpp title="Jogo de Northcott: Nim nas distâncias"
ll x = 0;
for (auto [b, p] : linhas) x ^= abs(b - p) - 1;   // casas entre as peças
bool vence = x != 0;                              // jogador da vez vence
```

## Jogos de subtração e periodicidade

No jogo de subtração com conjunto de jogadas $S$ (retirar $k \in S$ objetos), a sequência de vitórias e de valores de Grundy é *eventualmente periódica* quando $S$ é finito: o valor de $x$ depende só dos últimos $\max S$ valores, e há finitos “estados” desses. Na prática, calcule os valores para $x$ pequeno com [Código 13.1](imparciais.md#cod-posicoes) ou [Código 13.3](sprague-grundy.md#cod-grundy), imprima e procure o período; com $x$ até $10^{18}$, use o período. Com $S = \{1, \ldots, k\}$, por exemplo, as posições perdedoras são os múltiplos de $k + 1$.

<!-- apostila:fim -->

## Exemplos e detalhes

### Por que Sprague–Grundy não basta no misère

O teorema de Sprague–Grundy classifica jogos sob condição normal. Em misère, trocar a base terminal muda a equivalência entre uma posição e uma pilha de Nim, principalmente perto do fim do jogo.

Para uma única componente pequena, uma DP `P/N` misère costuma bastar. Para uma soma de subgames misère gerais, não existe uma regra universal tão simples quanto o XOR de Grundy numbers; analise a estrutura específica ou procure um resultado conhecido da variante.

!!! cuidado "Não inverta simplesmente a resposta"
    Um jogo misère não é obtido trocando `N` por `P` em toda tabela normal. Apenas a condição terminal é invertida; as transições propagam essa mudança de forma não trivial.

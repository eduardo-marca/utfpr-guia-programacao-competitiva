# Jogos combinatórios imparciais

<!-- apostila:inicio -->

!!! definicao "Definição 13.1 (Jogo combinatório imparcial)"

    Dois jogadores alternam jogadas; as jogadas possíveis dependem só da posição (não de quem joga, por isso *imparcial*); não há sorte nem informação escondida; o jogo sempre termina; e, na **convenção normal**, quem não consegue jogar *perde*.

Xadrez não é imparcial (cada jogador move as suas peças); o jogo de retirar palitos de uma pilha é.

!!! definicao "Definição 13.2 (Posições P e N)"

    Uma posição é **N** (*next*: o próximo a jogar vence) se existe uma jogada para uma posição P, e é **P** (*previous*: quem acabou de jogar vence) se todas as jogadas levam a posições N. Em particular, uma posição sem jogadas é P.

A definição é recursiva e, como o jogo termina, classifica todas as posições: basta processá-las de forma que as posições alcançáveis sejam classificadas antes, como numa DP em DAG ([Seção 7.4](../07-grafos/topologica.md)). A estratégia vencedora a partir de uma posição N é sempre jogar para uma posição P; o adversário então só tem jogadas para posições N.

**Exemplo: jogo de subtração.** Há $n$ palitos e cada jogador retira 1, 3 ou 4. A tabela das posições, a partir de 0 (que é P), é:

| $x$ | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| tipo | P | N | P | N | N | N | N | P | N | P | N | N | N | N | P |

Por exemplo, $5$ é N porque $5 - 3 = 2$ é P; e $7$ é P porque $6$, $4$ e $3$ são todos N. O padrão se repete com período 7: as posições P são as com $x \bmod 7 \in \{0, 2\}$.

<a id="cod-posicoes" class="ancora"></a>

```cpp title="Código 13.1 · Posições P e N de um jogo de subtração"
--8<-- "13-teoria-dos-jogos/posicoes.cpp"
```

<div class="complexidade" markdown>

**Tempo:** $\bigO{n \cdot k}$

**Memória:** $\bigO{n}$

</div>

!!! dica "Dica"

    Quando $n$ é grande demais para a DP (por exemplo, $10^{18}$), calcule as posições para $n$ pequeno com o código acima, imprima a tabela e procure um padrão (periodicidade, potências de 2, paridade). Depois, confira o padrão contra a DP para todos os $n$ até alguns milhares antes de enviar.

<!-- apostila:fim -->

## Exemplos e detalhes

### Um jogo resolvido estado a estado

Em um jogo de retirada, há uma pilha com `s` pedras e, a cada turno, é permitido retirar uma quantidade de um conjunto `moves`. Para condição normal, `win[s]` é verdadeiro se existe uma retirada que deixa uma posição perdedora.

```cpp
vector<char> winning_positions(int max_stones, const vector<int>& moves) {
    vector<char> win(max_stones + 1, false); // win[0] = posição P

    for (int stones = 1; stones <= max_stones; stones++) {
        for (int take : moves) {
            if (take <= stones && !win[stones - take]) {
                win[stones] = true;
                break;
            }
        }
    }
    return win;
}
```

Se `moves={1,3,4}`, os primeiros estados são:

| Pedras `s` | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Posição | P | N | P | N | N | N | N | P |

Para vencer, escolha uma retirada que alcance uma coluna `P`. A DP também registra a jogada escolhida se o problema pede a estratégia, não apenas o vencedor.

### A estratégia como certificado

Saber que uma posição é `N` não basta para jogar. Para cada estado vencedor, guarde uma transição para um estado perdedor. Ao iniciar em `N`, escolha essa transição; depois de toda jogada adversária, a posição volta a ser `N` e o mesmo argumento se repete.

Esse padrão — achar uma posição ruim para o adversário e sempre devolvê-la — reaparece em Nim, Sprague–Grundy e jogos misère.

O próximo passo é [Nim](nim.md), onde muitas pilhas são resolvidas sem explorar todo o produto cartesiano de estados.

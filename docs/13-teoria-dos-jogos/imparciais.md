# Jogos combinatórios imparciais

<!-- apostila:inicio -->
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

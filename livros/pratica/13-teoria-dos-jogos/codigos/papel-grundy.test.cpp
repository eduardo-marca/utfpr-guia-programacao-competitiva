// Confere o exercício de papel "papel-grundy".
// Cole aqui os números de Grundy da apostila (grundy.cpp):
#include "capitulos/13-teoria-dos-jogos/codigos/grundy.cpp"

int main() {
    // (a) subtração {2, 5}: Grundy de 0..14, período 7
    vi g = grundy_subtracao(14, {2, 5});
    assert((g == vi{0, 0, 1, 1, 0, 2, 1, 0, 0, 1, 1, 0, 2, 1, 0}));
    for (int x = 7; x <= 14; x++) assert(g[x] == g[x - 7]);
    // (b) pilhas 5, 6, 9: 2 ^ 1 ^ 1 = 2 -> o primeiro vence
    assert((g[5] ^ g[6] ^ g[9]) == 2);
    // (c) a jogada que zera o XOR: tirar as 5 da primeira pilha
    assert((g[0] ^ g[6] ^ g[9]) == 0 && g[3] == 1);
    // (d) 100 palitos, uma pilha: 100 % 7 = 2 -> Grundy 1, vence
    vi h = grundy_subtracao(100, {2, 5});
    assert(100 % 7 == 2 && h[100] == 1);
}

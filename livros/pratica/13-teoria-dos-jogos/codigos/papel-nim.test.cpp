// Confere o exercício de papel "papel-nim".
// Cole aqui o Nim da apostila (nim.cpp):
#include "capitulos/13-teoria-dos-jogos/codigos/nim.cpp"

int main() {
    // (a) 2, 5, 6, 9: XOR = 8, primeiro vence
    vll a = {2, 5, 6, 9};
    assert((2 ^ 5 ^ 6 ^ 9) == 8 && vence_nim(a));
    // (b) a única pilha com o bit 8 ligado é a 9: 9 -> 9 ^ 8 = 1
    auto [i, v] = jogada_nim(a);
    assert(i == 3 && v == 1);
    int cont = 0;
    for (int j = 0; j < 4; j++) cont += (a[j] ^ 8) < a[j];
    assert(cont == 1);
    // (c) 1, 1, 1: XOR 1, vence; misère com só pilhas de tamanho 1:
    //     ímpar de pilhas -> o jogador da vez PERDE no misère
    assert((1 ^ 1 ^ 1) == 1);
    // (d) Nim com 2 pilhas iguais: segundo vence (estratégia do espelho)
    assert(!vence_nim({7, 7}));
}

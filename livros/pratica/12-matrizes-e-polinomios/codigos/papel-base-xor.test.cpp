// Confere o exercício de papel "papel-base-xor".
// Cole aqui a base XOR da apostila (base-xor.cpp):
#include "capitulos/12-matrizes-e-polinomios/codigos/base-xor.cpp"

int main() {
    BaseXor b;
    // (a) insere 6 (110), 5 (101), 3 (011), 9 (1001)
    assert(b.insere(6));
    assert(b.insere(5));        // 5 ^ 6 = 3 vira base[1]
    assert(b.base[2] == 6 && b.base[1] == 3);
    assert(!b.insere(3));       // 3 já é gerado (6 ^ 5)
    assert(b.insere(9));
    assert(b.tam == 3);
    // (b) maior XOR: 9 ^ 6 = 15
    assert(b.maximo() == 15);
    // (c) 12 = 9 ^ 5? 9 ^ 5 = 12, sim; 2 não é gerado
    assert(b.gera(12) && !b.gera(2));
    // (d) subconjuntos com XOR 0 (contando o vazio): 2^(4 - 3) = 2
    int zero = 0;
    vi v = {6, 5, 3, 9};
    for (int S = 0; S < 16; S++) {
        int x = 0;
        for (int i = 0; i < 4; i++) if (S >> i & 1) x ^= v[i];
        zero += x == 0;
    }
    assert(zero == 2);
}

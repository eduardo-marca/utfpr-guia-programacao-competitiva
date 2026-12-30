// Confere o exercício de papel "papel-ciclo".
// Cole aqui a simulação com ciclo da apostila (simulacao-ciclo.cpp):
#include "capitulos/16-topicos-adicionais/codigos/simulacao-ciclo.cpp"

int main() {
    auto f = [](int x) { return (x * x + 1) % 13; };
    // (a) sequência a partir de 0: 0 1 2 5 0 1 2 5 ... ? confere
    vi seq = {0};
    for (int i = 0; i < 8; i++) seq.push_back(f(seq.back()));
    assert((seq == vi{0, 1, 2, 5, 0, 1, 2, 5, 0}));
    // (b) a partir de 3: 3 10 10 ... (10 é ponto fixo: 101 % 13 = 10)
    assert(f(3) == 10 && f(10) == 10);
    // (c) 0 depois de 10^18 passos: 10^18 mod 4 = 0 -> 0
    assert(simula(0, 1000000000000000000LL, f) == 0);
    assert(simula(0, 1000000000000000001LL, f) == 1);
    // (d) a partir de 4: 4 4? 17 % 13 = 4: ponto fixo
    assert(f(4) == 4);
    // cauda e ciclo a partir de 7: 7 11 5 0 1 2 5 ...
    assert(f(7) == 11 && f(11) == 5);
    assert(simula(7, 1000000000000000000LL, f) == 1);
}

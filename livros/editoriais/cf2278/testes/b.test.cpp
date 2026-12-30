// Problema B: o verificador testa a resposta contra todas as ordens de
// Alice quando x + y + z <= 7. Para todos os x, y, z até 100, ele usa o
// pior caso de uma resposta com uma jogada só.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

// +1 se a jogada b vence a jogada a, -1 se perde, 0 se empata.
int placar(char b, char a) {
    if (a == b) return 0;
    string v = {b, a};
    return v == "RS" || v == "SP" || v == "PR" ? 1 : -1;
}

int main() {
    // Os exemplos oficiais.
    assert(roda("2\n0 0 3\n1 1 2\n") == "SSS\nSSSS\n");

    for (int x = 0; x <= 7; x++)
        for (int y = 0; x + y <= 7; y++)
            for (int z = 0; x + y + z <= 7; z++) {
                if (x + y + z == 0) continue;
                string s = roda("1\n" + to_string(x) + " " + to_string(y) +
                                " " + to_string(z) + "\n");
                assert((int)s.size() == x + y + z + 1 && s.back() == '\n');
                string alice = string(z, 'P') + string(x, 'R') + string(y, 'S');
                do {
                    int saldo = 0;
                    for (size_t i = 0; i < alice.size(); i++)
                        saldo += placar(s[i], alice[i]);
                    assert(saldo >= 0);
                } while (next_permutation(alice.begin(), alice.end()));
            }

    for (int x = 0; x <= 100; x++) {
        string entrada = to_string(101 * 101 - (x == 0)) + "\n";
        for (int y = 0; y <= 100; y++)
            for (int z = 0; z <= 100; z++)
                if (x + y + z > 0)
                    entrada += to_string(x) + " " + to_string(y) + " " +
                               to_string(z) + "\n";
        istringstream saida(roda(entrada));
        for (int y = 0; y <= 100; y++)
            for (int z = 0; z <= 100; z++) {
                if (x + y + z == 0) continue;
                string s;
                saida >> s;
                assert(s == string(x + y + z, s[0]));
                assert(x * placar(s[0], 'R') + y * placar(s[0], 'S') +
                           z * placar(s[0], 'P') >= 0);
            }
    }
}

// Problema B: contra um vetor em que a camisa é trocada no lugar.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        // Só há substituição se sobrar alguém no banco: n < camisas.
        int camisas = rng() % 99 + 2, n = rng() % (camisas - 1) + 1;
        int m = rng() % 100 + 1;
        vector<int> p(camisas);
        iota(p.begin(), p.end(), 1);
        shuffle(p.begin(), p.end(), rng);
        // p[0..n-1] em campo, o resto no banco.
        string e = to_string(n) + " " + to_string(m) + "\n";
        for (int i = 0; i < n; i++) e += to_string(p[i]) + " ";
        e += "\n";
        for (int i = 0; i < m; i++) {
            int x = rng() % n, y = n + rng() % (camisas - n);
            e += to_string(p[x]) + " " + to_string(p[y]) + "\n";
            swap(p[x], p[y]);
        }
        sort(p.begin(), p.begin() + n);
        string certo;
        for (int i = 0; i < n; i++)
            certo += to_string(p[i]) + (i + 1 < n ? " " : "\n");
        assert(roda(e) == certo);
    }
}

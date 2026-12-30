// Problema C: contra o teste de cada sala, instante por instante.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    auto intervalo = [&](int t) {
        int a = rng() % t, b = rng() % t;
        return pair(min(a, b), max(a, b) + 1);
    };
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 8 + 1, q = 10, t = rng() % 12 + 1;
        string e = to_string(n) + " " + to_string(q) + "\n", s;
        vector<pair<int, int>> r(n);
        for (auto& [a, b] : r) {
            tie(a, b) = intervalo(t);
            e += to_string(a) + " " + to_string(b) + "\n";
        }
        while (q--) {
            auto [ini, fim] = intervalo(t);
            e += to_string(ini) + " " + to_string(fim) + "\n";
            int livres = 0;
            for (auto [a, b] : r) {
                bool livre = true;
                for (int x = ini; x < fim; x++)
                    if (a <= x && x < b) livre = false;
                livres += livre;
            }
            s += to_string(livres) + "\n";
        }
        assert(roda(e) == s);
    }

    // Tamanho máximo: metade das salas livre em todos os pedidos.
    int n = 200000;
    string e = to_string(n) + " " + to_string(n) + "\n", s;
    for (int i = 0; i < n; i++)
        e += i % 2 ? "0 500000000\n" : "500000000 1000000000\n";
    for (int i = 0; i < n; i++) {
        e += i % 2 ? "0 500000000\n" : "500000000 1000000000\n";
        s += "100000\n";
    }
    assert(roda(e) == s);
}

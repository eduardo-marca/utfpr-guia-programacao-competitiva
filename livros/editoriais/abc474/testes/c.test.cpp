// Problema C: contra a simulação direta num vector, e um caso máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        const int n = 1 + rng() % 8, q = 1 + rng() % 12;
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        shuffle(p.begin(), p.end(), rng);
        string e = to_string(n) + " " + to_string(q) + "\n";
        for (int x : p) e += to_string(x) + " ";
        e += "\n";
        for (int i = 0; i < q; i++) {
            const int a = 1 + rng() % n;
            e += to_string(a) + "\n";
            p.erase(find(p.begin(), p.end(), a));
            p.push_back(a);
        }
        string s;
        for (int i = 0; i < n; i++)
            s += to_string(p[i]) + (i == n - 1 ? "\n" : " ");
        assert(roda(e) == s);
    }

    // N = Q = 2 * 10^5: mover 1, 2, ..., N nessa ordem ordena P.
    const int n = 200000;
    string e = to_string(n) + " " + to_string(n) + "\n", s;
    for (int i = n; i >= 1; i--) e += to_string(i) + " ";
    e += "\n";
    for (int i = 1; i <= n; i++) {
        e += to_string(i) + "\n";
        s += to_string(i) + (i == n ? "\n" : " ");
    }
    assert(roda(e) == s);
}

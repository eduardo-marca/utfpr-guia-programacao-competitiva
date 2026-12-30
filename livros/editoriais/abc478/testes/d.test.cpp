// Problema D: contra conjuntos de verdade, em casos pequenos. Depois, N e Q
// máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    mt19937 rng(478);
    for (int caso = 0; caso < 5000; caso++) {
        int n = 1 + rng() % 10, q = 1 + rng() % 12;
        int valores = 1 + rng() % min(q, 4);
        vector<set<int>> s(n + 1);
        string e = to_string(n) + " " + to_string(q) + "\n";
        for (int i = 0; i < q; i++) {
            int l = 1 + rng() % n, r = 1 + rng() % n, x = 1 + rng() % valores;
            if (l > r) swap(l, r);
            for (int j = l; j <= r; j++) s[j].insert(x);
            e += to_string(l) + " " + to_string(r) + " " + to_string(x) + "\n";
        }
        string certo;
        for (int i = 1; i <= n; i++)
            certo += to_string(s[i].size()) + (i < n ? " " : "\n");
        assert(roda(e) == certo);
    }

    // Intervalos inteiros: com x distintos, cada conjunto tem Q elementos;
    // com o mesmo x, só um.
    int n = 200000;
    for (bool distintos : {true, false}) {
        string e = to_string(n) + " " + to_string(n) + "\n", certo;
        for (int i = 1; i <= n; i++) {
            e += "1 200000 " + to_string(distintos ? i : 1) + "\n";
            certo += (distintos ? "200000" : "1") + string(i < n ? " " : "\n");
        }
        assert(roda(e) == certo);
    }
}

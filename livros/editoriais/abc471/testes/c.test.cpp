// Problema C: contra a simulação que procura o mais próximo em toda a lista,
// e casos com N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

string entrada(const vector<long long>& a) {
    string e = to_string(a.size()) + "\n";
    for (long long x : a) e += to_string(x) + " ";
    return e + "\n";
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 10000; caso++) {
        const int n = 1 + rng() % 9, lim = caso % 2 ? 10 : 60;
        set<long long> s;
        while ((int)s.size() < n) {
            int x = int(rng() % (2 * lim + 1)) - lim;
            if (x != 0) s.insert(x);
        }
        vector<long long> a(s.begin(), s.end());
        shuffle(a.begin(), a.end(), rng);
        const string e = entrada(a);
        long long pos = 0, total = 0;
        while (!a.empty()) {
            auto it = min_element(a.begin(), a.end(), [&](auto x, auto y) {
                return make_pair(abs(x - pos), x) < make_pair(abs(y - pos), y);
            });
            total += abs(*it - pos);
            pos = *it;
            a.erase(it);
        }
        assert(roda(e) == to_string(total) + "\n");
    }

    // N máximo: tudo à direita, e metade de cada lado (empate no começo).
    vector<long long> dir, dois;
    for (int i = 1; i <= 300000; i++) dir.push_back(i);
    for (int i = 1; i <= 150000; i++) dois.push_back(i), dois.push_back(-i);
    assert(roda(entrada(dir)) == "300000\n");
    assert(roda(entrada(dois)) == "450000\n");
    // Citado no texto: uma única travessia de 2 * 10^9.
    assert(roda("2\n-1000000000 1000000000\n") == "3000000000\n");
}

// Problema E: contra todas as ordens de pulo possíveis, com N <= 6.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

string forca_bruta(const vector<pair<int, int>>& v) {
    int n = v.size();
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    vector<set<int>> ultima(n);
    do {
        // Cada ovelha pula o mais cedo que pode: no seu L ou logo depois da
        // anterior. Os extremos são distintos, então basta comparar com R.
        int agora = 0;
        bool ok = true;
        for (int i : p) {
            agora = max(agora, v[i].first);
            ok &= agora < v[i].second;
        }
        if (ok)
            for (int k = 0; k < n; k++) ultima[k].insert(p[k]);
    } while (next_permutation(p.begin(), p.end()));
    string s;
    for (auto& u : ultima) s += to_string(u.size()) + "\n";
    return s;
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 6 + 1;
        vector<int> x(2 * n);
        iota(x.begin(), x.end(), 1);
        shuffle(x.begin(), x.end(), rng);
        vector<pair<int, int>> v;
        string e = to_string(n) + "\n";
        for (int i = 0; i < n; i++) {
            auto [a, b] = minmax(x[2 * i], x[2 * i + 1]);
            v.push_back({a, b});
            e += to_string(a) + " " + to_string(b) + "\n";
        }
        assert(roda(e) == forca_bruta(v));
    }
    // N máximo com todos os intervalos encaixados: qualquer ordem serve.
    const int n = 200000;
    string e = to_string(n) + "\n", certo;
    for (int i = 1; i <= n; i++) {
        e += to_string(i) + " " + to_string(2 * n + 1 - i) + "\n";
        certo += to_string(n) + "\n";
    }
    assert(roda(e) == certo);
}

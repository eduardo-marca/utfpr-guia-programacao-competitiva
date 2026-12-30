// Problema E: contra Dijkstra nos estados (produtos já comprados, cupons), e
// casos máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

long long bruta(const vector<pair<int, int>>& v) {
    const int n = v.size(), C = 2 * n + 1;  // cupons guardados: até 2n
    vector<long long> dist((1 << n) * C, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                   greater<>> fila;
    auto tenta = [&](int mask, int cupons, long long d) {
        const int e = mask * C + cupons;
        if (d < dist[e]) fila.push({dist[e] = d, e});
    };
    tenta(0, 0, 0);
    while (true) {
        auto [d, e] = fila.top();
        fila.pop();
        if (d > dist[e]) continue;
        const int mask = e / C, cupons = e % C;
        if (mask == (1 << n) - 1) return d;
        for (int i = 0; i < n; i++) {
            const int novo = mask | 1 << i;
            if (cupons + 1 < C) tenta(novo, cupons + 1, d + v[i].first);
            if (cupons > 0) tenta(novo, cupons - 1, d + v[i].second);
        }
    }
}

int main() {
    mt19937 rng(1);
    string e = "6000\n", s;
    for (int caso = 0; caso < 6000; caso++) {
        const int n = 1 + rng() % 6, lim = caso % 2 ? 8 : 60;
        vector<pair<int, int>> v(n);
        e += to_string(n) + "\n";
        for (auto& [a, b] : v) {
            a = 2 + rng() % lim;
            b = 1 + rng() % (a - 1);
            e += to_string(a) + " " + to_string(b) + "\n";
        }
        s += to_string(bruta(v)) + "\n";
    }
    assert(roda(e) == s);

    // N = 2 * 10^5, A = 10^9 e B = 1: metade com cupom.
    const int n = 200000;
    string g = "1\n" + to_string(n) + "\n";
    for (int i = 0; i < n; i++) g += "1000000000 1\n";
    assert(roda(g) == to_string(100000LL * 1000000001LL) + "\n");
    // T = 2 * 10^5 casos com N = 1: o único produto é comprado sem cupom.
    string h = to_string(n) + "\n", r;
    for (int i = 0; i < n; i++) h += "1\n2 1\n", r += "2\n";
    assert(roda(h) == r);
}

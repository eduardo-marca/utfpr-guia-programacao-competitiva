// Verificador: a saída é um subconjunto dos pontos, sem repetições, que
// forma um polígono convexo anti-horário contendo todos os pontos, e
// todo ponto que cai na borda dele aparece na saída.
#include "scripts/teste_solucao.hpp"
#include "cses-2195.cpp"
#undef main

int main() {
    assert(roda("6\n2 1\n2 5\n3 3\n4 3\n4 4\n6 3\n") ==
           "4\n2 1\n6 3\n4 4\n2 5\n");
    mt19937 rng(2195);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 12 + 1;
        int C = t % 2 ? 4 : 10;
        set<pair<ll, ll>> pts;
        while (sz(pts) < n) pts.insert({rng() % C, rng() % C});
        bool linha = t % 50 == 0;
        if (linha) {                    // todos colineares
            pts.clear();
            for (int i = 0; i < n; i++) pts.insert({i, 2 * i});
        }
        string in = to_string(sz(pts)) + "\n";
        vector<Pt<ll>> p;
        for (auto [x, y] : pts) {
            in += to_string(x) + " " + to_string(y) + "\n";
            p.push_back(Pt<ll>(x, y));
        }
        istringstream out(roda(in));
        int k;
        out >> k;
        vector<Pt<ll>> h(k);
        set<pair<ll, ll>> got;
        for (auto& v : h) out >> v.x >> v.y, got.insert({v.x, v.y});
        assert(sz(got) == k);
        for (auto q : got) assert(pts.count(q));
        bool degenerado = true;         // todos os pontos numa reta?
        for (auto q : p) degenerado &= ccw(p[0], p.back(), q) == 0;
        if (degenerado) {
            assert(k == sz(p));
            continue;
        }
        for (int i = 0; i < k; i++) {
            Pt<ll> a = h[i], b = h[(i + 1) % k];
            for (auto q : p) {
                int s = ccw(a, b, q);
                assert(s >= 0);         // todos à esquerda ou na aresta
                if (s == 0 && dot(a - q, b - q) <= 0)
                    assert(got.count({q.x, q.y}));  // na borda: está na saída
            }
        }
    }
}

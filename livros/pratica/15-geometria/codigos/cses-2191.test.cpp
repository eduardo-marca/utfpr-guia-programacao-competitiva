// Compara com Pick ao contrário: 2A = 2I + B - 2, com I e B contados
// na grade (polígonos em estrela, simples).
#include "scripts/teste_solucao.hpp"
#include "cses-2191.cpp"
#undef main

int main() {
    assert(roda("4\n1 1\n4 2\n3 5\n1 4\n") == "16\n");
    // texto: o mesmo quadrilátero em ordem horária dá -16 com sinal
    vector<Pt<ll>> q = {{1, 4}, {3, 5}, {4, 2}, {1, 1}};
    assert(area2(q) == -16);
    mt19937 rng(2191);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 6 + 3;
        vector<Pt<ll>> p;
        set<pair<ll, ll>> usados;
        while (sz(p) < n) {
            ll x = (ll)(rng() % 13) - 6, y = (ll)(rng() % 13) - 6;
            if ((x == 0 && y == 0) || usados.count({x, y})) continue;
            usados.insert({x, y}), p.push_back(Pt<ll>(x, y));
        }
        sort(all(p), [](Pt<ll> a, Pt<ll> b) {
            return atan2l(a.y, a.x) < atan2l(b.y, b.x);
        });
        bool ok = true;
        for (int i = 0; i < n; i++) ok &= cross(p[i], p[(i + 1) % n]) > 0;
        if (!ok) continue;
        if (t % 2) reverse(all(p));             // horário também
        ll in = 0, bd = 0;
        for (ll x = -7; x <= 7; x++)
            for (ll y = -7; y <= 7; y++) {
                int r = em_poligono(p, Pt<ll>(x, y));
                in += r == 1, bd += r == 0;
            }
        string s = to_string(n) + "\n";
        for (auto v : p) s += to_string(v.x) + " " + to_string(v.y) + "\n";
        assert(roda(s) == to_string(2 * in + bd - 2) + "\n");
    }
}

// Compara com a contagem direta dos pontos da grade (polígonos
// aleatórios em forma de estrela, para serem simples).
#include "scripts/teste_solucao.hpp"
#include "cses-2193.cpp"
#undef main

int main() {
    assert(roda("4\n1 1\n5 3\n3 5\n1 4\n") == "6 8\n");
    {   // texto: 2A = 18 e B = 2 + 2 + 1 + 3
        vector<Pt<ll>> q = {{1, 1}, {5, 3}, {3, 5}, {1, 4}};
        assert(area2(q) == 18 && pontos_borda(q) == 8);
    }
    {   // maior quadrado: 2A = 8e18, B = 8e9
        assert(roda("4\n-1000000000 -1000000000\n1000000000 -1000000000\n"
                    "1000000000 1000000000\n-1000000000 1000000000\n") ==
               "3999999996000000001 8000000000\n");
    }
    {   // espiral de 3 voltas: as somas parciais passam de 2^63
        const ll R = 1000000000;
        vector<Pt<ll>> p;
        auto canto = [&](int i, ll r) {
            ll sx = i % 4 == 1 || i % 4 == 2 ? 1 : -1, sy = i % 4 >= 2 ? 1 : -1;
            return Pt<ll>(sx * r, sy * r);
        };
        for (int i = 0; i < 12; i++) p.push_back(canto(i, R - 10 * i));
        for (int i = 11; i >= 0; i--) p.push_back(canto(i, R - 10 * i - 5));
        __int128 a = 0, maior = 0;
        for (int i = 0; i < sz(p); i++) {
            Pt<ll> u = p[i], v = p[(i + 1) % sz(p)];
            a += (__int128)u.x * v.y - (__int128)u.y * v.x;
            maior = max(maior, a);
        }
        assert(maior > (__int128)LLONG_MAX && a > 0 && a < LLONG_MAX);
        ll b = pontos_borda(p), in = ((ll)a - b + 2) / 2;
        string s = to_string(sz(p)) + "\n";
        for (auto v : p) s += to_string(v.x) + " " + to_string(v.y) + "\n";
        assert(roda(s) == to_string(in) + " " + to_string(b) + "\n");
    }
    mt19937 rng(2193);
    for (int t = 0; t < 300; t++) {
        // pontos em volta de (0, 0), ordenados por ângulo: polígono simples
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
        bool ok = true;     // sem ângulos iguais e sem passar pela origem
        for (int i = 0; i < n; i++) {
            Pt<ll> a = p[i], b = p[(i + 1) % n];
            if (cross(a, b) <= 0) ok = false;
        }
        if (!ok) continue;
        ll in = 0, bd = 0;
        for (ll x = -7; x <= 7; x++)
            for (ll y = -7; y <= 7; y++) {
                int r = em_poligono(p, Pt<ll>(x, y));
                in += r == 1, bd += r == 0;
            }
        string s = to_string(n) + "\n";
        for (auto v : p) s += to_string(v.x) + " " + to_string(v.y) + "\n";
        assert(roda(s) == to_string(in) + " " + to_string(bd) + "\n");
    }
}

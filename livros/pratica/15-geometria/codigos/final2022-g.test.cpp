// Força bruta: fixados c e qual estação fica no meio, os pontos b possíveis
// formam uma imagem do polígono P, que precisa tocar Q.
#include "scripts/teste_solucao.hpp"
#include "final2022-g.cpp"
#undef main

bool tocam(const vector<Pt<ll>>& p, const vector<Pt<ll>>& q) {
    if (em_poligono(p, q[0]) >= 0 || em_poligono(q, p[0]) >= 0) return true;
    for (int i = 0; i < sz(p); i++) for (int j = 0; j < sz(q); j++) {
        Pt<ll> a = p[i], b = p[(i + 1) % sz(p)];
        Pt<ll> c = q[j], d = q[(j + 1) % sz(q)];
        auto em = [](Pt<ll> s, Pt<ll> t, Pt<ll> x) {
            return ccw(s, t, x) == 0 && dot(s - x, t - x) <= 0;
        };
        if (em(a, b, c) || em(a, b, d) || em(c, d, a) || em(c, d, b)) return true;
        if (ccw(a, b, c) * ccw(a, b, d) < 0 && ccw(c, d, a) * ccw(c, d, b) < 0)
            return true;
    }
    return false;
}

int main() {
    assert(roda("4\n1 3\n2 4\n1 5\n0 4\n4\n3 1\n2 1\n2 0\n3 0\n7\n1 2\n6 -5\n"
                "2 2\n-3 9\n2 -3\n-1 7\n1 3\n") == "YNYNYYN\n");
    mt19937 rng(2022);
    auto triangulo = [&]() {
        while (true) {
            vector<Pt<ll>> t(3);
            for (auto& v : t) v = Pt<ll>((int)(rng() % 9), (int)(rng() % 9));
            if (ccw(t[0], t[1], t[2]) > 0) return t;
        }
    };
    int sim = 0, nao = 0;
    for (int t = 0; t < 400; t++) {
        auto p = triangulo(), q = triangulo();
        if (tocam(p, q)) continue;
        string in, esp;
        for (auto& r : {p, q}) {
            in += "3\n";
            for (auto v : r) in += to_string(v.x) + " " + to_string(v.y) + "\n";
        }
        in += "40\n";
        for (int i = 0; i < 40; i++) {
            Pt<ll> c((int)(rng() % 26) - 8, (int)(rng() % 26) - 8);
            in += to_string(c.x) + " " + to_string(c.y) + "\n";
            auto f = [&](ll ka, ll kc, ll kq) {   // ka a + kc c toca kq Q?
                auto r = p, s = q;
                for (auto& v : r) v = v * ka + c * kc;
                for (auto& v : s) v = v * kq;
                return tocam(r, s);
            };
            // b = 2c - a;  b = 2a - c;  2b = a + c
            bool ok = f(-1, 2, 1) || f(2, -1, 1) || f(1, 1, 2);
            esp += ok ? 'Y' : 'N';
            (ok ? sim : nao)++;
        }
        assert(roda(in) == esp + "\n");
    }
    assert(sim > 500 && nao > 500);
}

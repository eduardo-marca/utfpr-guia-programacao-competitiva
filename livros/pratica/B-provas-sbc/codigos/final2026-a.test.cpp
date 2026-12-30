// Confere a coloração contra todos os pares de caminhos, até 11 doces.
#include "scripts/teste_solucao.hpp"
#include "final2026-a.cpp"
#undef main

// Duas caminhadas diferentes, com as mesmas cores e que visitam tudo?
bool valida(const vi& c) {
    int n = sz(c);
    set<array<int, 6>> vis;
    vector<array<int, 6>> fila;      // p, q, trecho de p, trecho de q
    auto poe = [&](array<int, 6> e) {
        if (vis.insert(e).second) fila.push_back(e);
    };
    for (int p = 0; p < n; p++)
        for (int q = 0; q < n; q++)
            if (p != q && c[p] == c[q]) poe({p, q, p, p, q, q});
    for (int i = 0; i < sz(fila); i++) {
        auto [p, q, a, b, x, y] = fila[i];
        if (b - a == n - 1 && y - x == n - 1) return false;
        for (int s : {p - 1, p + 1})
            for (int t : {q - 1, q + 1})
                if (min(s, t) >= 0 && max(s, t) < n && c[s] == c[t])
                    poe({s, t, min(a, s), max(b, s), min(x, t), max(y, t)});
    }
    return true;
}

int main() {
    // Filas que são iguais ao próprio reverso falham.
    assert(!valida({1, 2, 2, 1}) && !valida({1, 1, 2, 2, 1, 1}));
    mt19937 rng(1);
    for (int n = 2; n <= 11; n++) {
        istringstream so(roda(to_string(n) + "\n0\n"));
        int k;
        so >> k;
        assert(k == 2);
        vi c(n);
        for (int& x : c) so >> x, assert(x == 1 || x == 2);
        assert(valida(c) && !valida(vi(n, 1)));
        for (int rep = 0; rep < 200; rep++) {
            vi p = {(int)(rng() % n)};
            set<int> v = {p[0]};
            while (sz(v) < n || rng() % 4) {
                int x = p.back() + (rng() % 2 ? 1 : -1);
                if (x >= 0 && x < n) p.push_back(x), v.insert(x);
            }
            string e = to_string(n) + "\n1\n" + to_string(sz(p)), r;
            for (int x : p) e += " " + to_string(c[x]);
            for (int x : p) r += (r.empty() ? "" : " ") + to_string(x + 1);
            string s = roda(e + "\n");
            assert(s.substr(s.find('\n') + 1) == r + "\n");
        }
    }
}

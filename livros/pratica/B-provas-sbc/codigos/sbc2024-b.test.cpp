// Verifica a sequência; a existência, por fecho transitivo.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-b.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62842);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 500; rep++) {
        int n = al(1, 5), m = al(2, 7), q = 10;
        vector<set<int>> f(n);
        vector<vi> lig(m + 1, vi(m + 1, 0));
        string e = lin(vi{n, m});
        for (auto& s : f) {
            for (int k = al(1, 3); k--;) s.insert(al(1, m));
            e += to_string(sz(s)) + " " + lin(vi(all(s)));
            for (int a : s) for (int b : s) lig[a][b] = 1;
        }
        for (int k = 1; k <= m; k++)
            for (int i = 1; i <= m; i++)
                for (int j = 1; j <= m; j++) lig[i][j] |= lig[i][k] & lig[k][j];
        vector<pii> c;
        e += "10\n";
        while (sz(c) < q) {
            int x = al(1, m), y = al(1, m);
            if (x != y) c.push_back({x, y}), e += lin(vi{x, y});
        }
        istringstream in(roda(e));
        for (auto [x, y] : c) {
            int k;
            in >> k;
            assert((k == -1) == !lig[x][y]);
            if (k == -1) continue;
            assert(k >= 2);
            int a, g, b;
            in >> a;
            assert(a == x);
            set<int> atores = {a}, filmes;     // sem repetições
            for (int i = 1; i < k; i++, a = b) {
                in >> g >> b;
                assert(f[g - 1].count(a) && f[g - 1].count(b));
                assert(atores.insert(b).second && filmes.insert(g).second);
            }
            assert(a == y);
        }
    }
}

// Verifica o passeio; a existência, por busca completa.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-j.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

bool existe(const vector<array<int, 3>>& e, int v, int ult, int usadas) {
    if (usadas == (1 << sz(e)) - 1) return v == e[0][0] && e[ult][2] != e[0][2];
    for (int i = 0; i < sz(e); i++)
        for (int l = 0; l < 2; l++)
            if (!(usadas >> i & 1) && e[i][l] == v && e[i][2] != e[ult][2]
                && existe(e, e[i][!l], i, usadas | 1 << i)) return true;
    return false;
}

int main() {
    mt19937 rng(62850);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 5000; rep++) {
        // um passeio fechado qualquer deixa os graus pares; às vezes não
        int n = al(2, 5), m = al(1, 8), k = al(2, 4), v = al(1, n), ini = v;
        vector<array<int, 3>> e;
        string s;
        for (int i = 0; i < m; i++) {
            int w = al(1, n - 1);
            w += w >= v;                   // sem laços
            if (i == m - 1 && ini != v && al(0, 9)) w = ini;
            e.push_back({v, w, al(1, k)});
            v = w;
        }
        s = lin(vi{n, m, k});
        for (auto& x : e) s += lin(vi(all(x)));
        string r = roda(s);
        assert((r == "-1\n") == !existe(e, e[0][1], 0, 1));
        if (r == "-1\n") continue;
        istringstream in(r);
        in >> v;
        ini = v;
        vi p(m);
        for (int& x : p) in >> x, x--;
        assert(sz(set<int>(all(p))) == m);
        for (int i = 0; i < m; i++) {
            auto& x = e[p[i]];
            assert(x[0] == v || x[1] == v);
            v ^= x[0] ^ x[1];
            assert(x[2] != e[p[(i + 1) % m]][2]);
        }
        assert(v == ini);
    }
}

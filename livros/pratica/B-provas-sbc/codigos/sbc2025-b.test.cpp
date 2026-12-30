// Contra a simulação dos embaralhamentos.
#include "scripts/teste_solucao.hpp"
#include "sbc2025-b.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62873);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 3000; rep++) {
        int n = al(1, 12), k = al(1, 3);
        vi a(n), p(n);
        for (int& x : a) x = al(1, k);
        iota(all(p), 1);
        shuffle(all(p), rng);
        auto passo = [&](const vi& v) {
            vi w(n);
            for (int i = 0; i < n; i++) w[p[i] - 1] = v[i];
            return w;
        };
        vi b = a;
        for (int i = al(0, 40); i--;) b = passo(b);
        if (al(0, 2) == 0) b[al(0, n - 1)] = al(1, k);
        string r = "IMPOSSIVEL";
        vi c = a;
        for (int i = 0; i <= 60; i++, c = passo(c))    // ordem máxima: 60
            if (c == b) { r = to_string(i); break; }
        assert(roda(to_string(n) + "\n" + lin(a) + lin(b) + lin(p)) == r + "\n");
        if (rep) continue;
        // ciclos primos de 2 a 29: o menor k passa de 10^9
        vi x, y, q;
        for (int m : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29})
            for (int i = 0, s = sz(q); i < m; i++) {
                x.push_back(i + 1), y.push_back((i + 1) % m + 1);
                q.push_back(s + (i + 1) % m + 1);
            }
        assert(roda(to_string(sz(q)) + "\n" + lin(x) + lin(y) + lin(q)) == "DEMAIS\n");
    }
}

// Contra o recálculo da árvore inteira a cada chuva.
#include "scripts/teste_solucao.hpp"
#include "sbc2024-g.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    mt19937 rng(62847);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 2000; rep++) {
        int n = al(1, 9), t = 2 * n - 1, q = 15, lim = rep % 2 ? 3 : 30;
        bool caminho = rep % 3 == 0;
        vll v(t);
        vector<pii> f(t);
        for (int i = 0; i < n; i++) v[i] = al(1, lim);
        string e = to_string(n) + "\n" + lin(vll(v.begin(), v.begin() + n)), r;
        vi soltos(n);
        iota(all(soltos), 0);
        for (int i = n; i < t; i++) {
            if (!caminho) shuffle(all(soltos), rng);
            else if (al(0, 1)) swap(soltos.back(), soltos[sz(soltos) - 2]);
            int a = soltos.back(); soltos.pop_back();
            int b = soltos.back(); soltos.pop_back();
            f[i] = {a, b}, soltos.push_back(i);
            e += lin(vi{a + 1, b + 1});
        }
        auto nome = [&]() {
            vi m(t);
            vll w = v;
            for (int i = 0; i < t; i++) {
                if (i < n) { m[i] = i; continue; }
                auto [a, b] = f[i];
                w[i] = w[a] + w[b];
                m[i] = w[a] != w[b] ? (w[a] > w[b] ? m[a] : m[b]) : m[min(a, b)];
            }
            return to_string(m[t - 1] + 1) + "\n";
        };
        r = nome();
        e += to_string(q) + "\n";
        for (int i = 0; i < q; i++) {
            int a = al(1, n), x = al(1, lim);
            e += lin(vi{a, x});
            v[a - 1] += x;
            r += nome();
        }
        assert(roda(e) == r);
    }
}

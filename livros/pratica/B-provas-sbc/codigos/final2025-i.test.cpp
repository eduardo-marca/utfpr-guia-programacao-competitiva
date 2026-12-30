// Contra a busca em todos os caminhos.
#include "scripts/teste_solucao.hpp"
#include "final2025-i.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    assert(roda("1 1\n1 2\n") == "*\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    int sim = 0;
    for (int rep = 0; rep < 5000; rep++) {
        int n = al(1, 6), m = al(1, 3 * n);
        set<pii> ar;
        while (m--) {
            int s = al(1, 2 * n), t = al(1, 2 * n);
            if (s != t) ar.insert(minmax(s, t));
        }
        if (ar.empty()) continue;
        string e = lin(vi{n, sz(ar)});
        for (auto [s, t] : ar) e += lin(vi{s, t});
        vi c = {1};
        function<bool()> f = [&]() {
            if (c.back() == 2 * n) return true;
            for (auto [s, t] : ar) {
                if (s != c.back()) continue;
                bool ok = true;
                for (int x : c) ok &= x % n != t % n;
                if (!ok) continue;
                c.push_back(t);
                if (f()) return true;
                c.pop_back();
            }
            return false;
        };
        bool ha = f();
        sim += ha;
        string r = roda(e);
        if (!ha) { assert(r == "*\n"); continue; }
        assert(r != "*\n");
        istringstream in(r);
        int k;
        in >> k;
        vi v(k);
        set<int> resto;
        for (int& x : v) in >> x, resto.insert(x % n);
        assert(v[0] == 1 && v[k - 1] == 2 * n && sz(resto) == k);
        for (int i = 1; i < k; i++) assert(ar.count({v[i - 1], v[i]}));
    }
    assert(sim > 500);
}

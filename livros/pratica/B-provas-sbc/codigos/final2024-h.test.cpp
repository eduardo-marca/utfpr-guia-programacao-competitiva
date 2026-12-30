// Contra a recursão direta em cada consulta.
#include "scripts/teste_solucao.hpp"
#include "final2024-h.cpp"
#undef main

template <class T> string lin(const vector<T>& v) {
    string s;
    for (auto& x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    assert(roda("2\n42 10\n2\n2 1\n2 1\n5\nQ 2\nQ 1\nU 2 0\nQ 1\nQ 2\n") ==
           "640\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 300; rep++) {
        int n = al(2, 8), m = al(1, 12), q = 600;  // mais de um bloco
        vll b(n);
        vi ord(n);
        iota(all(ord), 0);
        shuffle(all(ord), rng);
        for (ll& x : b) x = al(0, 1000000000);
        string e = lin(vi{n}) + lin(b) + lin(vi{m});
        vector<vi> c(n);
        while (m--) {
            int i = al(0, n - 2), j = al(i + 1, n - 1);
            c[ord[i]].push_back(ord[j]);
            e += lin(vi{ord[i] + 1, ord[j] + 1});
        }
        function<ll(int)> t = [&](int i) {
            ll s = b[i];
            for (int j : c[i]) s += t(j);
            return s % 1000000007;
        };
        ll r = 0, k = 0;
        e += lin(vi{q + 1});
        for (int z = 0; z <= q; z++) {
            int i = al(0, n - 1);
            if (z < q && al(0, 1)) {
                b[i] = al(0, 1000000000);
                e += "U " + lin(vi{i + 1, (int)b[i]});
            } else {
                e += "Q " + lin(vi{i + 1});
                r = (r + ++k * t(i)) % 1000000007;
            }
        }
        assert(roda(e) == to_string(r) + "\n");
    }
}

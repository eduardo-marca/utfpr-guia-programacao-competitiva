#include "mo.cpp"
#include "mo-atualizacoes.cpp"
int main() {
    mt19937 rng(181);
    for (int t = 0; t < 300; t++) {
        int n = 1 + rng() % 30, q = rng() % 60;
        vi a(n);
        for (int& v : a) v = rng() % n;
        vector<pii> qs;
        vi esp;
        for (int i = 0; i < q; i++) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            qs.push_back({l, r});
            esp.push_back(sz(set<int>(a.begin() + l, a.begin() + r + 1)));
        }
        assert(mo_distintos(a, qs) == esp);
        // com atualizações
        vi b = a;
        vector<array<int, 3>> ops;
        vi esp2;
        for (int i = 0; i < q; i++) {
            if (rng() % 2) {
                int p = rng() % n, x = rng() % n;
                ops.push_back({1, p, x}); b[p] = x;
            } else {
                int l = rng() % n, r = rng() % n;
                if (l > r) swap(l, r);
                ops.push_back({0, l, r});
                esp2.push_back(sz(set<int>(b.begin() + l, b.begin() + r + 1)));
            }
        }
        assert(mo_atualizacoes(a, ops, n) == esp2);
    }
}

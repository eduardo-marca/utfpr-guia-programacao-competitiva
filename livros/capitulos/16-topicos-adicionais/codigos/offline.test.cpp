#include "distintos-offline.cpp"
#include "busca-paralela.cpp"
int main() {
    mt19937 rng(18);
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 30, Q = 1 + rng() % 30;
        vi a(n);
        for (int& x : a) x = rng() % 6;
        vector<pii> q(Q);
        for (auto& [l, r] : q) { l = rng() % n, r = rng() % n; if (l > r) swap(l, r); }
        vi res = distintos_offline(a, q);
        for (int i = 0; i < Q; i++)
            assert(res[i] == sz(set<int>(a.begin() + q[i].first, a.begin() + q[i].second + 1)));
    }
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 10, m = rng() % 15, Q = 1 + rng() % 20;
        vector<pii> e(m), q(Q);
        for (auto& [u, v] : e) u = rng() % n, v = rng() % n;
        for (auto& [u, v] : q) u = rng() % n, v = rng() % n;
        vi res = busca_paralela(n, e, q);
        for (int i = 0; i < Q; i++) {
            int esp = -1;
            for (int k = 0; k <= m && esp == -1; k++) {
                DSU d(n);
                for (int j = 0; j < k; j++) d.unir(e[j].first, e[j].second);
                if (d.mesmo(q[i].first, q[i].second)) esp = k;
            }
            assert(res[i] == esp);
        }
    }
}

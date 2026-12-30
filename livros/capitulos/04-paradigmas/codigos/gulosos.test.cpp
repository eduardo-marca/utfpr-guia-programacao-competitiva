#include "gulosos.cpp"
int main() {
    mt19937 rng(31);
    for (int it = 0; it < 1000; it++) {
        int n = 1 + rng() % 8;
        vector<pll> iv(n), tf(n);
        for (auto& [l, r] : iv) l = rng() % 10, r = l + 1 + rng() % 5;
        for (auto& [d, p] : tf) d = 1 + rng() % 6, p = rng() % 20;
        int best = 0;   // força bruta: todos os subconjuntos de intervalos
        for (int m = 0; m < (1 << n); m++) {
            vector<pll> s;
            for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(iv[i]);
            sort(all(s));
            bool ok = true;
            for (int i = 1; i < sz(s); i++) ok &= s[i].first >= s[i - 1].second;
            if (ok) best = max(best, sz(s));
        }
        assert(max_intervalos_disjuntos(iv) == best);
        vi ord(n);      // força bruta: todas as ordens das tarefas
        iota(all(ord), 0);
        ll bl = LLONG_MIN;
        do {
            ll t = 0, l = 0;
            for (int i : ord) t += tf[i].first, l += tf[i].second - t;
            bl = max(bl, l);
        } while (next_permutation(all(ord)));
        assert(lucro_tarefas(tf) == bl);
    }
    assert(troco_guloso({100, 50, 25, 10, 5, 1}, 289) == 2 + 1 + 1 + 1 + 4);
    assert(troco_guloso({4, 3, 1}, 6) == 3);   // ótimo seria 2 (3 + 3)
}

#include "mcmf.cpp"
#include "hungaro.cpp"
int main() {
    mt19937 rng(10);
    // MCMF contra enumeração de todos os fluxos (DAG, custos negativos)
    for (int t = 0; t < 300; t++) {
        int n = 2 + rng() % 4, m = 1 + rng() % 6;
        vector<array<ll, 4>> ar;
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            if (u == v) continue;
            if (u > v) swap(u, v);                   // DAG: sem ciclos
            ar.push_back({u, v, (ll)(rng() % 3), (ll)(rng() % 11) - 5});
        }
        int s = 0, tt = n - 1;
        // melhor[f] = menor custo para fluxo de valor f
        map<ll, ll> melhor;
        vll f(sz(ar), 0);
        function<void(int)> rec = [&](int i) {
            if (i == sz(ar)) {
                vll bal(n, 0);
                ll c = 0;
                for (int j = 0; j < sz(ar); j++)
                    bal[ar[j][0]] -= f[j], bal[ar[j][1]] += f[j], c += f[j] * ar[j][3];
                for (int v = 0; v < n; v++) if (v != s && v != tt && bal[v]) return;
                ll val = bal[tt];
                if (!melhor.count(val) || c < melhor[val]) melhor[val] = c;
                return;
            }
            for (f[i] = 0; f[i] <= ar[i][2]; f[i]++) rec(i + 1);
        };
        rec(0);
        ll maxf = melhor.rbegin()->first;
        for (ll k = 0; k <= maxf + 1; k++) {
            MCMF mc(n);
            for (auto& a : ar) mc.add(a[0], a[1], a[2], a[3]);
            auto [fl, c] = mc.fluxo(s, tt, k);
            assert(fl == min(k, maxf) && c == melhor[fl]);
        }
    }
    // húngaro contra todas as designações
    for (int t = 0; t < 300; t++) {
        int n = rng() % 6, m = n + rng() % 3;
        vector<vll> a(n, vll(m));
        for (auto& l : a) for (ll& x : l) x = (ll)(rng() % 41) - 20;
        auto [c, resp] = hungaro(a);
        ll e = LLONG_MAX;
        vi perm(m);
        iota(all(perm), 0);
        do {
            ll s = 0;
            for (int i = 0; i < n; i++) s += a[i][perm[i]];
            e = min(e, s);
        } while (next_permutation(all(perm)));
        if (n == 0) e = 0;
        assert(c == e);
        set<int> usadas(all(resp));
        ll s = 0;
        for (int i = 0; i < n; i++) s += a[i][resp[i]];
        assert(sz(usadas) == n && s == c);
    }
}

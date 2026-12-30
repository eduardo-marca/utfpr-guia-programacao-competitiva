#include "demandas.cpp"
int main() {
    mt19937 rng(11);
    for (int t = 0; t < 400; t++) {
        int n = 2 + rng() % 3, m = 1 + rng() % 5;
        vector<array<ll, 4>> ar;                     // u, v, lo, hi
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            if (u == v || v == 0 || u == n - 1) continue;  // nada entra em s
            ll lo = rng() % 3, hi = lo + rng() % 3;
            ar.push_back({u, v, lo, hi});
        }
        int s = 0, tt = n - 1;
        // força bruta: valores possíveis do fluxo s->t e se há circulação
        set<ll> vals;
        bool circ = false;
        vll f(sz(ar));
        function<void(int)> rec = [&](int i) {
            if (i == sz(ar)) {
                vll bal(n, 0);
                for (int j = 0; j < sz(ar); j++) bal[ar[j][0]] -= f[j], bal[ar[j][1]] += f[j];
                bool ok = true, todos = true;
                for (int v = 0; v < n; v++) {
                    if (bal[v]) todos = false;
                    if (v != s && v != tt && bal[v]) ok = false;
                }
                if (ok) vals.insert(bal[tt]);
                if (todos) circ = true;
                return;
            }
            for (f[i] = ar[i][2]; f[i] <= ar[i][3]; f[i]++) rec(i + 1);
        };
        rec(0);
        for (int modo = 0; modo < 3; modo++) {
            FluxoDemandas fd(n);
            for (auto& a : ar) fd.add(a[0], a[1], a[2], a[3]);
            if (modo == 2) { assert(fd.circulacao() == circ); continue; }
            ll r = fd.fluxo(s, tt, modo == 0);
            ll e = vals.empty() ? -1 : (modo == 0 ? *vals.rbegin() : *vals.begin());
            assert(r == e);
            if (r >= 0) {                            // confere as arestas
                vll bal(n, 0);
                for (int i = 0; i < sz(ar); i++) {
                    ll x = fd.fluxo_em(i);
                    assert(ar[i][2] <= x && x <= ar[i][3]);
                    bal[ar[i][0]] -= x, bal[ar[i][1]] += x;
                }
                for (int v = 0; v < n; v++) if (v != s && v != tt) assert(bal[v] == 0);
                assert(bal[tt] == r);
            }
        }
    }
}

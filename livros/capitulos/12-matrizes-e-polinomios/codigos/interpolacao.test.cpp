#include "lagrange.cpp"
#include "kirchhoff.cpp"
const ll P1 = 1'000'000'007, P2 = 998244353;
// força bruta de árvores geradoras: subconjuntos de n-1 arestas sem ciclo
ll bruto_arvores(int n, const vector<pii>& es) {
    int m = sz(es);
    ll c = 0;
    for (int S = 0; S < (1 << m); S++) {
        if (__builtin_popcount(S) != n - 1) continue;
        vi p(n); iota(all(p), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        bool ok = true;
        for (int i = 0; i < m; i++) if (S >> i & 1) {
            int a = f(es[i].first), b = f(es[i].second);
            if (a == b) ok = false; else p[a] = b;
        }
        c += ok;
    }
    return c;
}
ll bruto_arbo(int n, const vector<pii>& arcos, int r) {
    int m = sz(arcos);
    ll c = 0;
    for (int S = 0; S < (1 << m); S++) {
        if (__builtin_popcount(S) != n - 1) continue;
        vi pai(n, -1);
        bool ok = true;
        for (int i = 0; i < m; i++) if (S >> i & 1) {
            auto [u, v] = arcos[i];
            if (v == r || pai[v] != -1 || u == v) ok = false; else pai[v] = u;
        }
        for (int v = 0; v < n && ok; v++) {     // todos sobem até r
            int x = v, passos = 0;
            while (x != r && passos <= n) x = pai[x], passos++;
            if (x != r) ok = false;
        }
        c += ok;
    }
    return c;
}
int main() {
    mt19937_64 rng(1212);
    for (int t = 0; t < 300; t++) {             // Lagrange contra Horner
        int n = 1 + rng() % 12;
        ll P = t % 2 ? P1 : P2;
        vll c(n);
        for (ll& v : c) v = rng() % P;
        auto aval = [&](ll X) {
            ll r = 0;
            X %= P;
            for (int i = n - 1; i >= 0; i--) r = (r * X + c[i]) % P;
            return r;
        };
        set<ll> usados;
        vll x, y, yc;
        while (sz(x) < n) {
            ll v = rng() % 1000;
            if (usados.insert(v).second) x.push_back(v), y.push_back(aval(v));
        }
        for (int i = 0; i < n; i++) yc.push_back(aval(i));
        for (int q = 0; q < 20; q++) {
            ll X = q < 5 ? q : (ll)(rng() % (ll)1e18);
            assert(lagrange(x, y, X, P) == aval(X));
            assert(lagrange_consec(yc, X, P) == aval(X));
        }
    }
    {   // soma das potências k: 1^k + ... + N^k, polinômio de grau k + 1
        int k = 5;
        ll N = 1000;
        vll y(k + 2, 0);
        for (int i = 1; i < k + 2; i++) y[i] = (y[i - 1] + pot_mod(i, k, P1)) % P1;
        ll s = 0;
        for (ll i = 1; i <= N; i++) s = (s + pot_mod(i, k, P1)) % P1;
        assert(lagrange_consec(y, N, P1) == s);
    }
    for (int n = 1; n <= 9; n++) {              // Cayley: K_n tem n^(n-2)
        vector<pii> es;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) es.push_back({i, j});
        ll esp = n == 1 ? 1 : pot_mod(n, n - 2, P1);
        assert(arvores_geradoras(n, es, P1) == esp);
    }
    for (int t = 0; t < 1500; t++) {            // multigrafos com laços
        int n = 1 + rng() % 6, m = rng() % 11;
        vector<pii> es(m);
        for (auto& [a, b] : es) a = rng() % n, b = rng() % n;
        assert(arvores_geradoras(n, es, P1) == bruto_arvores(n, es));
        int r = rng() % n;
        assert(arborescencias(n, es, r, P2) == bruto_arbo(n, es, r));
    }
    puts("ok");
}

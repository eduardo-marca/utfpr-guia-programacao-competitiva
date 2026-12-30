#include "matriz.cpp"
#include "gauss.cpp"
#include "gauss-mod.cpp"
#include "base-xor.cpp"
int main() {
    mt19937_64 rng(269);
    // potência e recorrência
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 4;
        Mat A(n, vll(n));
        for (auto& r : A) for (ll& x : r) x = rng() % MODM;
        int e = rng() % 20;
        Mat R = identidade(n);
        for (int i = 0; i < e; i++) R = mult(R, A);
        assert(pot(A, e) == R);
        int k = 1 + rng() % 4;
        vll c(k), f(k);
        for (ll& x : c) x = (ll)(rng() % 7) - 3;
        for (ll& x : f) x = rng() % 10;
        vll seq = f;
        for (int i = k; i < 60; i++) {
            ll s = 0;
            for (int j = 0; j < k; j++) s = ((s + c[j] * seq[i - 1 - j]) % MODM + MODM) % MODM;
            seq.push_back(s);
        }
        for (int i = 0; i < 60; i++) assert(recorrencia(c, f, i) == seq[i] % MODM);
    }
    assert(recorrencia({1, 1}, {0, 1}, 90) == 2880067194370816120LL % MODM);
    // (min, +): passeio com exatamente k arestas, contra DP
    for (int t = 0; t < 200; t++) {
        int n = 1 + rng() % 5;
        Mat W(n, vll(n, INFM));
        for (auto& r : W) for (ll& x : r) if (rng() % 2) x = rng() % 20;
        int k = rng() % 8;
        Mat R(n, vll(n, INFM));
        for (int i = 0; i < n; i++) R[i][i] = 0;
        for (int i = 0; i < k; i++) R = mult_minplus(R, W);
        vector<vll> d(n, vll(n, INFM));             // DP direta
        for (int s = 0; s < n; s++) {
            vll cur(n, INFM); cur[s] = 0;
            for (int i = 0; i < k; i++) {
                vll nx(n, INFM);
                for (int u = 0; u < n; u++) if (cur[u] < INFM)
                    for (int v = 0; v < n; v++) if (W[u][v] < INFM) nx[v] = min(nx[v], cur[u] + W[u][v]);
                cur = nx;
            }
            d[s] = cur;
        }
        assert(R == d);
    }
    // gauss real: sistemas com solução conhecida e casos degenerados
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 5, m = 1 + rng() % 5;
        vector<vector<ld>> a(n, vector<ld>(m));
        vector<ld> x0(m), b(n);
        for (auto& r : a) for (ld& v : r) v = (ld)((ll)(rng() % 7) - 3);
        if (rng() % 3 == 0 && n > 1) a[n - 1] = a[0];   // linha repetida
        for (ld& v : x0) v = (ld)((ll)(rng() % 11) - 5);
        for (int i = 0; i < n; i++) { b[i] = 0; for (int j = 0; j < m; j++) b[i] += a[i][j] * x0[j]; }
        bool incons = rng() % 4 == 0;
        if (incons) b[0] += 1;
        vector<ld> x;
        int r = gauss(a, b, x);
        // referência: posto com GaussMod (entradas inteiras pequenas)
        GaussMod g(1000000007);
        vector<vll> am(n, vll(m)), aum(n, vll(m + 1));
        for (int i = 0; i < n; i++) for (int j = 0; j <= m; j++) {
            ll v = j < m ? (ll)a[i][j] : (ll)b[i];
            v = (v % 1000000007 + 1000000007) % 1000000007;
            if (j < m) am[i][j] = v;
            aum[i][j] = v;
        }
        int ra = g.posto(am), rb = g.posto(aum);
        int esp = ra < rb ? 0 : (ra == m ? 1 : 2);
        assert(r == esp);
        if (r) for (int i = 0; i < n; i++) {
            ld s = 0; for (int j = 0; j < m; j++) s += a[i][j] * x[j];
            assert(fabsl(s - b[i]) < 1e-6);
        }
    }
    // gauss mod: determinante por permutações, sistema, inversa
    const ll P = 1000000007;
    GaussMod g(P);
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 5;
        vector<vll> a(n, vll(n));
        for (auto& r : a) for (ll& v : r) v = rng() % 4;
        vi p(n); iota(all(p), 0);
        ll det = 0;
        do {
            ll prod = 1; int inv = 0;
            for (int i = 0; i < n; i++) { prod = prod * a[i][p[i]] % P; for (int j = i + 1; j < n; j++) inv += p[i] > p[j]; }
            det = (det + (inv % 2 ? P - prod : prod)) % P;
        } while (next_permutation(all(p)));
        assert(g.determinante(a) == det);
        auto inv = g.inversa(a);
        assert(inv.empty() == (det == 0));
        if (!inv.empty()) {
            for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
                ll s = 0; for (int k = 0; k < n; k++) s = (s + a[i][k] * inv[k][j]) % P;
                assert(s == (i == j));
            }
        }
        int m = 1 + rng() % 5;
        vector<vll> c(n, vll(m));
        for (auto& r : c) for (ll& v : r) v = rng() % 3;
        vll b(n);
        for (ll& v : b) v = rng() % 3;
        vll x;
        int r = g.resolve(c, b, x);
        // força bruta mod 3 não serve (P grande); confere consistência pelo posto
        vector<vll> aum = c;
        for (int i = 0; i < n; i++) aum[i].push_back(b[i]);
        int ra = g.posto(c), rb = g.posto(aum);
        assert(r == (ra < rb ? 0 : (ra == m ? 1 : 2)));
        if (r) for (int i = 0; i < n; i++) {
            ll s = 0; for (int j = 0; j < m; j++) s = (s + c[i][j] * x[j]) % P;
            assert(s == b[i]);
        }
    }
    // base XOR contra força bruta
    for (int t = 0; t < 300; t++) {
        int n = rng() % 10;
        vll v(n);
        for (ll& x : v) x = rng() % 64;
        BaseXor bx;
        for (ll x : v) bx.insere(x);
        set<ll> ger;
        for (int S = 0; S < (1 << n); S++) { ll x = 0; for (int i = 0; i < n; i++) if (S >> i & 1) x ^= v[i]; ger.insert(x); }
        assert(sz(ger) == (1 << bx.tam));
        assert(bx.maximo() == *ger.rbegin());
        for (ll x = 0; x < 64; x++) assert(bx.gera(x) == (bool)ger.count(x));
    }
}

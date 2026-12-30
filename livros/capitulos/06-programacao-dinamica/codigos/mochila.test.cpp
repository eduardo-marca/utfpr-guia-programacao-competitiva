#include "mochila.cpp"
int main() {
    mt19937 rng(79);
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 6, W = rng() % 25;
        vi w(n), q(n);
        vll v(n);
        for (int i = 0; i < n; i++) w[i] = 1 + rng() % 8, v[i] = rng() % 20, q[i] = rng() % 4;
        ll b01 = 0, blim = 0;
        for (int m = 0; m < (1 << n); m++) {
            ll pw = 0, val = 0;
            for (int i = 0; i < n; i++) if (m >> i & 1) pw += w[i], val += v[i];
            if (pw <= W) b01 = max(b01, val);
        }
        vi k(n, 0);                          // todas as quantidades 0..q[i]
        while (true) {
            ll pw = 0, val = 0;
            for (int i = 0; i < n; i++) pw += (ll)k[i] * w[i], val += k[i] * v[i];
            if (pw <= W) blim = max(blim, val);
            int i = 0;
            while (i < n && k[i] == q[i]) k[i++] = 0;
            if (i == n) break;
            k[i]++;
        }
        vll best(W + 1, 0);                  // ilimitada por recursão simples
        for (int c = 0; c <= W; c++)
            for (int i = 0; i < n; i++) if (w[i] <= c) best[c] = max(best[c], best[c - w[i]] + v[i]);
        assert(mochila01(w, v, W) == b01);
        assert(mochila_limitada(w, v, q, W) == blim);
        assert(mochila_ilimitada(w, v, W) == best[W]);
        vi a(n);
        for (int i = 0; i < n; i++) a[i] = rng() % 30;
        auto p = somas_possiveis(a);
        set<int> ss;
        for (int m = 0; m < (1 << n); m++) {
            int s = 0;
            for (int i = 0; i < n; i++) if (m >> i & 1) s += a[i];
            ss.insert(s);
        }
        for (int s = 0; s <= 200; s++) assert(p[s] == (ss.count(s) > 0));
    }
}

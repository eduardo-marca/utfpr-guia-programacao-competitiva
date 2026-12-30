#include "lis.cpp"
int main() {
    mt19937 rng(71);
    for (int t = 0; t < 2000; t++) {
        int n = rng() % 13;
        vll a(n);
        for (ll& v : a) v = rng() % 8;
        int best = 0;
        for (int m = 0; m < (1 << n); m++) {
            ll last = LLONG_MIN;
            bool ok = true;
            for (int i = 0; i < n; i++) if (m >> i & 1) ok &= a[i] > last, last = max(last, a[i]);
            if (ok) best = max(best, __builtin_popcount(m));
        }
        assert(lis_quadratica(a) == best);
        vi r = lis(a);
        assert(sz(r) == best);
        for (int i = 1; i < sz(r); i++) assert(r[i - 1] < r[i] && a[r[i - 1]] < a[r[i]]);
    }
}

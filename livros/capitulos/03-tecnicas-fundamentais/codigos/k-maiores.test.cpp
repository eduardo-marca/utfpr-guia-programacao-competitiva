#include "k-maiores.cpp"
int main() {
    // exemplo do texto
    assert((k_maiores_janela({4, 1, 7, 3, 5}, 3, 2) == vll{11, 10, 12}));
    // exemplo do CSES Sliding Window Median
    assert((medianas_janela({2, 4, 3, 5, 8, 1, 2, 1}, 3) == vll{3, 4, 5, 5, 2, 1}));
    mt19937 rng(3);
    for (int t = 0; t < 5000; t++) {
        int n = rng() % 12 + 1, w = rng() % n + 1, k = rng() % (w + 1);
        vll a(n);
        for (ll& x : a) x = (int)(rng() % 15) - 5;
        vll s = k_maiores_janela(a, w, k), m = medianas_janela(a, w);
        assert(sz(s) == n - w + 1 && sz(m) == n - w + 1);
        for (int i = 0; i + w <= n; i++) {
            vll b(a.begin() + i, a.begin() + i + w);
            sort(all(b));
            assert(m[i] == b[(w - 1) / 2]);
            assert(s[i] == accumulate(b.end() - k, b.end(), 0LL));
        }
    }
}

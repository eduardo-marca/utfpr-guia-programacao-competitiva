#include "monotonica.cpp"
int main() {
    mt19937 rng(43);
    for (int t = 0; t < 3000; t++) {
        int n = 1 + rng() % 15, k = 1 + rng() % n;
        vll a(n);
        for (ll& v : a) v = rng() % 8;
        vi ant = menor_anterior(a);
        for (int i = 0; i < n; i++) {
            int e = -1;
            for (int j = i - 1; j >= 0; j--) if (a[j] < a[i]) { e = j; break; }
            assert(ant[i] == e);
        }
        ll best = 0;
        for (int l = 0; l < n; l++) {
            ll mn = LLONG_MAX;
            for (int r = l; r < n; r++) mn = min(mn, a[r]), best = max(best, mn * (r - l + 1));
        }
        assert(maior_retangulo(a) == best);
        vll mins;
        for (int i = 0; i + k <= n; i++) mins.push_back(*min_element(a.begin() + i, a.begin() + i + k));
        assert(minimos_janela(a, k) == mins);
    }
}

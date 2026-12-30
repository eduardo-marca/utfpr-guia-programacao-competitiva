#include "janela.cpp"
int main() {
    mt19937 rng(17);
    for (int t = 0; t < 2000; t++) {
        int n = 1 + rng() % 15, k = 1 + rng() % n;
        vll a(n);
        for (ll& v : a) v = (ll)(rng() % 21) - 10;
        ll best = LLONG_MIN;
        vll mins;
        for (int i = 0; i + k <= n; i++) {
            best = max(best, accumulate(a.begin() + i, a.begin() + i + k, 0LL));
            mins.push_back(*min_element(a.begin() + i, a.begin() + i + k));
        }
        assert(maior_soma_janela(a, k) == best && minimos_janela(a, k) == mins);
        vi b(n);
        for (int& v : b) v = rng() % 4;
        int m = 0;
        for (int l = 0; l < n; l++)
            for (int r = l; r < n; r++)
                if ((int)set<int>(b.begin() + l, b.begin() + r + 1).size() <= k) m = max(m, r - l + 1);
        assert(maior_com_k_distintos(b, k) == m);
    }
}

#include "par-proximo.cpp"
int main() {
    mt19937 rng(281);
    for (int t = 0; t < 2000; t++) {
        int n = 2 + rng() % 40, R = 1 + rng() % 1000;
        vector<Pt<ll>> p(n);
        for (auto& q : p) q = Pt<ll>((ll)(rng() % (2 * R + 1)) - R, (ll)(rng() % (2 * R + 1)) - R);
        ll d = LLONG_MAX;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) d = min(d, (p[i] - p[j]).norm2());
        auto [b, i, j] = par_proximo(p);
        assert(b == d && i != j && (p[i] - p[j]).norm2() == d);
    }
}

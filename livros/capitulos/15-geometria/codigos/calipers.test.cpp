#include "calipers.cpp"
int main() {
    mt19937 rng(277);
    for (int t = 0; t < 2000; t++) {
        int n = 1 + rng() % 12, R = 1 + rng() % 20;
        vector<Pt<ll>> p(n);
        for (auto& q : p) q = Pt<ll>((ll)(rng() % (2 * R + 1)) - R, (ll)(rng() % (2 * R + 1)) - R);
        ll d = 0;
        for (auto& a : p) for (auto& b : p) d = max(d, (a - b).norm2());
        assert(diametro2(p) == d);
        // largura: mínimo sobre direções das arestas do fecho, por força bruta
        auto h = fecho(p);
        ld w = sz(h) <= 2 ? 0 : 1e30L;
        if (sz(h) > 2)
            for (int i = 0; i < sz(h); i++) {
                Pt<ll> a = h[i], b = h[(i + 1) % sz(h)];
                ld mx = 0;
                for (auto& q : p) mx = max(mx, (ld)llabs(cross(b - a, q - a)) / (b - a).len());
                w = min(w, mx);
            }
        assert(fabsl(largura_minima(p) - w) < 1e-9);
    }
}

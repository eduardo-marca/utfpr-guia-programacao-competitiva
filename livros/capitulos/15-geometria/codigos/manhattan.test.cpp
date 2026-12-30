#include "manhattan.cpp"
int main() {
    auto dist = [](pll a, pll b) {
        return llabs(a.first - b.first) + llabs(a.second - b.second);
    };
    assert(maior_manhattan({{1, 1}, {3, 2}, {2, 4}, {2, 1}, {4, 5}}) == 7);   // CSES 3410
    mt19937 rng(12);
    int extra = 0;
    for (int t = 0; t < 5000; t++) {
        int n = rng() % 6 + 1;
        vector<pll> p(n);
        for (auto& [x, y] : p) x = (int)(rng() % 9) - 4, y = (int)(rng() % 9) - 4;
        ll m = 0;
        for (auto a : p) {
            assert(desgira45(gira45(a)) == a);
            for (auto b : p) {
                m = max(m, dist(a, b));
                auto [u, v] = gira45(a);
                auto [s, w] = gira45(b);
                assert(max(llabs(u - s), llabs(v - w)) == dist(a, b));
            }
        }
        assert(maior_manhattan(p) == m);
        ll best = LLONG_MAX;
        for (ll x = -10; x <= 10; x++) for (ll y = -10; y <= 10; y++) {
            ll d = 0;
            for (auto a : p) d = max(d, dist(a, {x, y}));
            best = min(best, d);
        }
        auto [D, c] = centro_manhattan(p);
        ll d = 0;
        for (auto a : p) d = max(d, dist(a, c));
        assert(D == best && d <= D);
        extra += D > (m + 1) / 2;
    }
    assert(extra > 0);           // a paridade às vezes custa 1
}

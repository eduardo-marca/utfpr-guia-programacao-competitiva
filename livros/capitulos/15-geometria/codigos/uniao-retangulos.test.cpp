#include "uniao-retangulos.cpp"
int main() {
    mt19937 rng(17);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 8;
        vector<array<ll, 4>> r(n);
        for (auto& q : r) {
            ll x1 = rng() % 20, y1 = rng() % 20, x2 = x1 + 1 + rng() % 8, y2 = y1 + 1 + rng() % 8;
            q = {x1, y1, x2, y2};
        }
        ll e = 0;
        for (int x = 0; x < 30; x++) for (int y = 0; y < 30; y++) {
            bool c = false;
            for (auto& q : r) if (q[0] <= x && x < q[2] && q[1] <= y && y < q[3]) c = true;
            e += c;
        }
        assert(area_uniao(r) == e);
    }
    assert(area_uniao({{0, 0, 1000000000, 1000000000}}) == 1000000000000000000LL);
}

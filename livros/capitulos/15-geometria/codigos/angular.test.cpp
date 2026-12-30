#include "angular.cpp"
int main() {
    mt19937 rng(283);
    for (int t = 0; t < 1000; t++) {
        int n = 1 + rng() % 30;
        vector<Pt<ll>> v;
        while (sz(v) < n) {
            Pt<ll> q((ll)(rng() % 11) - 5, (ll)(rng() % 11) - 5);
            if (q.x || q.y) v.push_back(q);
        }
        ordena_angular(v);
        auto ang = [](Pt<ll> q) { ld a = atan2l((ld)q.y, (ld)q.x); return a < 0 ? a + 2 * acosl(-1) : a; };
        for (int i = 0; i + 1 < n; i++) assert(ang(v[i]) <= ang(v[i + 1]) + 1e-12);
    }
}

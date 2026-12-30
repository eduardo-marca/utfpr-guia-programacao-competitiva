#include "intersecao-segmentos.cpp"
int main() {
    mt19937 rng(293);
    for (int t = 0; t < 20000; t++) {
        int n = 1 + rng() % 8, R = 1 + rng() % 8;
        vector<pair<Pt<ll>, Pt<ll>>> s(n);
        for (auto& [a, b] : s) {
            a = Pt<ll>(rng() % (R + 1), rng() % (R + 1));
            b = Pt<ll>(rng() % (R + 1), rng() % (R + 1));
        }
        bool existe = false;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
            if (intersectam(s[i].first, s[i].second, s[j].first, s[j].second)) existe = true;
        auto [i, j] = algum_cruzamento(s);
        assert((i != -1) == existe);
        if (i != -1) assert(i != j && intersectam(s[i].first, s[i].second, s[j].first, s[j].second));
    }
}

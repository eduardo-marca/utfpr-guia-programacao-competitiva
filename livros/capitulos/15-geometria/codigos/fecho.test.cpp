#include "fecho.cpp"
int main() {
    mt19937 rng(157);
    for (int t = 0; t < 2000; t++) {
        int n = 1 + rng() % 12, k = 1 + rng() % 5;
        vector<Pt<ll>> p(n);
        for (auto& v : p) v = Pt<ll>((ll)(rng() % (2 * k + 1)) - k, (ll)(rng() % (2 * k + 1)) - k);
        if (t % 7 == 0) for (auto& v : p) v.y = 2 * v.x + 1;   // todos colineares
        vector<Pt<ll>> h = fecho(p);
        // vértices esperados: pontos extremos (não estão em segmento/triângulo de outros)
        vector<Pt<ll>> u = p;
        sort(all(u)); u.erase(unique(all(u)), u.end());
        set<pair<ll, ll>> esperado;
        for (auto q : u) {
            bool extremo = true;
            for (auto a : u) for (auto b : u) for (auto c : u) {
                if (q == a || q == b || q == c) continue;
                // q em triângulo abc (inclusive borda) => não é vértice
                int s1 = ccw(a, b, q), s2 = ccw(b, c, q), s3 = ccw(c, a, q);
                bool neg = s1 < 0 || s2 < 0 || s3 < 0, pos = s1 > 0 || s2 > 0 || s3 > 0;
                bool degen = ccw(a, b, c) == 0;
                if (!degen && !(neg && pos)) extremo = false;
                if (degen && a.x == b.x && a.y == b.y) continue;
                // q no segmento ab
                if (ccw(a, b, q) == 0 && dot(a - q, b - q) < 0) extremo = false;
            }
            if (extremo) esperado.insert({q.x, q.y});
        }
        set<pair<ll, ll>> obtido;
        for (auto v : h) obtido.insert({v.x, v.y});
        assert(sz(obtido) == sz(h) && obtido == esperado);
        if (sz(h) >= 3)
            for (int i = 0; i < sz(h); i++)
                assert(ccw(h[i], h[(i + 1) % sz(h)], h[(i + 2) % sz(h)]) > 0);
        if (!h.empty()) assert(h[0] == *min_element(all(p)));
    }
}

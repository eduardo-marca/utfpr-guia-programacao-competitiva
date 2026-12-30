#include "mediana.cpp"
int main() {
    assert(melhor_encontro({1, 2, 9, 10, 30}) == pll(9, 37));  // texto
    auto soma = [](const vll& a, ll x) {
        ll s = 0;
        for (ll v : a) s += llabs(v - x);
        return s;
    };
    assert(soma({1, 1, 1, 1, 10}, 1) == 9 && soma({1, 1, 1, 1, 10}, 3) == 15);
    // cadeiras consecutivas: 2, 2, 3, 10 -> melhor começo pela mediana de a[i]-i
    mt19937 rng(4);
    for (int t = 0; t < 5000; t++) {
        int n = rng() % 9 + 1;
        vll a(n), w(n);
        vector<pll> p;
        for (int i = 0; i < n; i++)
            a[i] = (int)(rng() % 21) - 10, w[i] = rng() % 5 + 1, p.push_back({a[i], w[i]});
        ll best = LLONG_MAX, bw = LLONG_MAX;
        auto pond = [&](ll x) {
            ll s = 0;
            for (auto [v, k] : p) s += k * llabs(v - x);
            return s;
        };
        for (ll x = -12; x <= 12; x++) best = min(best, soma(a, x)), bw = min(bw, pond(x));
        auto [x, s] = melhor_encontro(a);
        assert(s == best && soma(a, x) == best);
        assert(pond(mediana_ponderada(p)) == bw);
        sort(all(a));
        SomaDistancias sd(a);
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r <= n; r++)
                assert(sd.custo(l, r) == melhor_encontro(vll(a.begin() + l, a.begin() + r)).second);
        // posições finais consecutivas (x, x+1, ...), na ordem ordenada
        ll cons = LLONG_MAX;
        for (ll x0 = -25; x0 <= 15; x0++) {
            ll c = 0;
            for (int i = 0; i < n; i++) c += llabs(a[i] - (x0 + i));
            cons = min(cons, c);
        }
        vll b(n);
        for (int i = 0; i < n; i++) b[i] = a[i] - i;
        assert(melhor_encontro(b).second == cons);
    }
}

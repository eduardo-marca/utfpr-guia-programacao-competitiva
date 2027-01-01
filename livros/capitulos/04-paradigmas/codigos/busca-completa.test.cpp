#include "busca-completa.cpp"

int main() {
    assert(menor_diferenca({3, 2, 7}) == 2);
    assert(menor_diferenca_rec({3, 2, 7}, 0, 0, 0) == 2);
    assert(menor_diferenca({5}) == 5);
    mt19937 rng(1);
    for (int it = 0; it < 300; it++) {
        int n = rng() % 9 + 1;
        vll p(n);
        for (ll& x : p) x = rng() % 50 + 1;
        // conferência: conjunto de somas alcançáveis
        set<ll> s = {0};
        ll total = 0, melhor = LLONG_MAX;
        for (ll x : p) {
            set<ll> t = s;
            for (ll y : s) t.insert(y + x);
            s = t, total += x;
        }
        for (ll y : s) melhor = min(melhor, llabs(total - 2 * y));
        assert(menor_diferenca(p) == melhor);
        assert(menor_diferenca_rec(p, 0, 0, 0) == melhor);
    }
    // exemplo do texto: A, B e C
    vector<vll> d = {{0, 2, 9}, {2, 0, 6}, {9, 6, 0}};
    assert(menor_passeio(d) == 8);
    // pontos numa reta: o menor passeio vai de uma ponta à outra
    for (int it = 0; it < 50; it++) {
        int n = rng() % 6 + 1;
        vll x(n);
        for (ll& v : x) v = rng() % 100;
        vector<vll> e(n, vll(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) e[i][j] = llabs(x[i] - x[j]);
        assert(menor_passeio(e) ==
               *max_element(all(x)) - *min_element(all(x)));
    }
}

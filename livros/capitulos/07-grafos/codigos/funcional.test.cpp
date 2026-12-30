#include "funcional.cpp"
int main() {
    mt19937 rng(229);
    for (int t = 0; t < 500; t++) {
        int n = 1 + rng() % 30;
        vi f(n);
        for (int& x : f) x = rng() % n;
        int x0 = rng() % n;
        map<int, int> visto;
        int x = x0, passo = 0;
        while (!visto.count(x)) visto[x] = passo++, x = f[x];
        auto [mu, lambda] = floyd_ciclo(f, x0);
        assert(mu == visto[x] && lambda == passo - visto[x]);
        ll maxk = rng() % 1000;
        Lifting L(f, maxk);
        for (int q = 0; q < 20; q++) {
            int v = rng() % n;
            ll k = maxk ? rng() % (maxk + 1) : 0;
            int w = v;
            for (ll i = 0; i < k; i++) w = f[w];
            assert(L.kth(v, k) == w);
        }
    }
}

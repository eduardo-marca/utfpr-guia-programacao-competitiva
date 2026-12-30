#include "crivo.cpp"
#include "crivo-segmentado.cpp"
bool primo_bruto(ll x) {
    if (x < 2) return false;
    for (ll d = 2; d * d <= x; d++) if (x % d == 0) return false;
    return true;
}
int main() {
    int N = 200000;
    auto e = crivo(N);
    CrivoLinear c(N);
    int cnt = 0;
    for (int i = 0; i <= N; i++) {
        assert(e[i] == primo_bruto(i));
        cnt += e[i];
        if (i >= 2) {
            int d = 2;
            while (d * d <= i && i % d) d++;
            if (d * d > i) d = i;            // i é primo
            assert(c.spf[i] == d);
        }
    }
    assert(cnt == sz(c.primos) && crivo(1).size() == 2 && !crivo(0)[0]);
    auto grande = crivo(1000000);
    assert(sz(grande) == 1000001 && count(all(grande), true) == 78498);
    mt19937_64 rng(127);
    for (int t = 0; t < 30; t++) {
        ll L = rng() % 10000000000LL, R = L + rng() % 3000;
        if (t < 5) L = rng() % 10, R = L + rng() % 100;
        vll p = primos_intervalo(L, R), q;
        for (ll x = L; x <= R; x++) if (primo_bruto(x)) q.push_back(x);
        assert(p == q);
    }
}

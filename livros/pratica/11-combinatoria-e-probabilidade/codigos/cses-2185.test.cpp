// Compara com a contagem direta (n pequeno) e testa o estouro.
#include "scripts/teste_solucao.hpp"
#include "cses-2185.cpp"
#undef main

int main() {
    assert(roda("20 2\n2 5\n") == "12\n");
    vll pr = {2, 3, 5, 7, 11, 13, 17, 19, 23};
    mt19937 rng(2185);
    for (int t = 0; t < 300; t++) {
        ll n = rng() % 3000 + 1;
        vll a = pr;
        shuffle(all(a), rng);
        a.resize(rng() % 5 + 1);
        string in = to_string(n) + " " + to_string(sz(a)) + "\n";
        for (ll x : a) in += to_string(x) + " ";
        ll c = 0;
        for (ll x = 1; x <= n; x++) {
            bool d = false;
            for (ll p : a) d |= x % p == 0;
            c += d;
        }
        assert(roda(in + "\n") == to_string(c) + "\n");
    }
    // produtos que passam de 1e18: primos grandes, n = 1e18
    ll n = 1000000000000000000LL;
    string r = roda("1000000000000000000 3\n999999937 999999929 999999893\n");
    ll esp = n / 999999937 + n / 999999929 + n / 999999893;
    esp -= n / (999999937LL * 999999929) + n / (999999937LL * 999999893) +
           n / (999999929LL * 999999893);
    assert(r == to_string(esp) + "\n");
}

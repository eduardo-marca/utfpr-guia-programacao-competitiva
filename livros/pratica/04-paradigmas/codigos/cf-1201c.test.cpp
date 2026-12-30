// Compara com a força bruta: gasta as operações uma a uma, sempre no
// menor elemento da metade de cima (e confere esse guloso com todas as
// distribuições em casos minúsculos).
#include "scripts/teste_solucao.hpp"
#include "cf-1201c.cpp"
#undef main

ll mediana(vll a) {
    sort(all(a));
    return a[sz(a) / 2];
}

ll todas(vll& a, int i, ll k) {  // distribui k operações de todo jeito
    if (i == sz(a)) return mediana(a);
    ll r = 0;
    for (ll u = 0; u <= k; u++) {
        a[i] += u;
        r = max(r, todas(a, i + 1, k - u));
        a[i] -= u;
    }
    return r;
}

int main() {
    // exemplo do texto: ordenado 1 2 4 5 6, k = 7; levar 4 5 6 a 7 custa
    // 3 + 2 + 1 = 6, e a 8 custaria 4 + 3 + 2 = 9
    assert(roda("5 7\n4 1 6 2 5\n") == "7\n");
    mt19937 rng(1201);
    for (int t = 0; t < 1500; t++) {
        int n = 2 * (rng() % 3) + 1;
        ll k = rng() % 6;
        vll a(n);
        string in = to_string(n) + " " + to_string(k) + "\n";
        for (ll& v : a) v = rng() % 6 + 1, in += to_string(v) + " ";
        vll b = a;
        assert(roda(in + "\n") == to_string(todas(b, 0, k)) + "\n");
    }
    for (int t = 0; t < 1500; t++) {
        int n = 2 * (rng() % 5) + 1;
        ll k = rng() % 40;
        vll a(n);
        string in = to_string(n) + " " + to_string(k) + "\n";
        for (ll& v : a) v = rng() % 20 + 1, in += to_string(v) + " ";
        sort(all(a));
        for (ll op = 0; op < k; op++) {
            int j = n / 2;
            for (int i = n / 2; i < n; i++)
                if (a[i] < a[j]) j = i;
            a[j]++;
        }
        assert(roda(in + "\n") == to_string(mediana(a)) + "\n");
    }
    // extremos: n = 1, k = 1e9, a = 1e9 -> 2e9 (não cabe em int)
    assert(roda("1 1000000000\n1000000000\n") == "2000000000\n");
}

// Compara com a força bruta (todas as somas de subconjuntos).
#include "scripts/teste_solucao.hpp"
#include "cses-2183.cpp"
#undef main

ll bruta(const vll& x) {
    set<ll> somas;
    int n = sz(x);
    for (int m = 1; m < (1 << n); m++) {
        ll s = 0;
        for (int i = 0; i < n; i++)
            if (m >> i & 1) s += x[i];
        somas.insert(s);
    }
    ll r = 1;
    while (somas.count(r)) r++;
    return r;
}

int main() {
    // exemplo do texto: 1 1 3 4 9 25 -> s = 2, 3, 6, 10, 19, e 25 > 19
    assert(roda("6\n1 1 3 9 4 25\n") == "19\n");
    assert(bruta({1, 1, 3, 9, 4, 25}) == 19);
    // sem a moeda 1, a resposta é 1
    assert(roda("3\n2 3 4\n") == "1\n");
    mt19937 rng(2183);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 10 + 1;
        vll x(n);
        string in = to_string(n) + "\n";
        for (ll& v : x) v = rng() % 12 + 1, in += to_string(v) + " ";
        assert(roda(in + "\n") == to_string(bruta(x)) + "\n");
    }
    // máximo: 2e5 moedas de 1e9 não formam a soma 1
    // e 2e5 moedas de 1 formam tudo até 2e5
    string in = "200000\n";
    for (int i = 0; i < 200000; i++) in += "1 ";
    assert(roda(in + "\n") == "200001\n");
}

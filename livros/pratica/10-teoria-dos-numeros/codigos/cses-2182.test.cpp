// Compara com a enumeração dos divisores de N pequeno.
#include "scripts/teste_solucao.hpp"
#include "cses-2182.cpp"
#undef main

int main() {
    assert(roda("2\n2 2\n3 1\n") == "6 28 1728\n");
    const ll P = 1000000007;
    mt19937 rng(2182);
    vi primos = {2, 3, 5, 7, 11, 13};
    for (int t = 0; t < 500; t++) {
        vi ps = primos;
        shuffle(all(ps), rng);
        int n = rng() % 3 + 1;
        string in = to_string(n) + "\n";
        vll divs = {1};                 // todos os divisores, gerados
        for (int i = 0; i < n; i++) {
            int k = rng() % 4 + 1;
            in += to_string(ps[i]) + " " + to_string(k) + "\n";
            vll nov;
            for (ll d : divs)
                for (ll q = 1, j = 0; j <= k; j++, q *= ps[i]) nov.push_back(d * q);
            divs = nov;
        }
        ll c = sz(divs), s = 0, pr = 1;
        for (ll d : divs) s += d, pr = pr * (d % P) % P;
        assert(roda(in) == to_string(c % P) + " " + to_string(s % P) + " " +
                               to_string(pr) + "\n");
    }
    // expoentes enormes: só não pode transbordar nem travar
    string r = roda("2\n999983 1000000000\n2 999999999\n");
    assert(r.find(' ') != string::npos);
}

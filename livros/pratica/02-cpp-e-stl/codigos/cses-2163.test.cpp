// Compara com a simulação em vetor O(n^2).
#include "scripts/teste_solucao.hpp"
#include "cses-2163.cpp"
#undef main

int main() {
    assert(roda("6 3\n") == "4 2 1 3 6 5\n");
    for (int n = 1; n <= 12; n++)
        for (ll k : {0LL, 1LL, 2LL, 3LL, 5LL, 11LL, 1000000000LL}) {
            vi v(n);
            iota(all(v), 1);
            string esp;
            ll p = 0;
            while (!v.empty()) {
                p = (p + k) % sz(v);
                esp += to_string(v[p]) + (sz(v) > 1 ? " " : "\n");
                v.erase(v.begin() + p);
            }
            assert(roda(to_string(n) + " " + to_string(k) + "\n") == esp);
        }
    string s = roda("200000 1000000000\n");  // o maior caso roda rápido
    assert(count(all(s), ' ') == 199999);
}

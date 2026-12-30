// Compara com o produto repetido.
#include "scripts/teste_solucao.hpp"
#include "cses-1095.cpp"
#undef main

int main() {
    assert(roda("3\n3 4\n2 8\n123 123\n") == "81\n256\n921450052\n");
    const ll P = 1000000007;
    string in, esp;
    int c = 0;
    for (ll a : {0LL, 1LL, 2LL, 999999999LL, 1000000000LL})
        for (ll b = 0; b <= 40; b++) {
            ll r = 1;
            for (int i = 0; i < b; i++) r = r * (a % P) % P;
            in += to_string(a) + " " + to_string(b) + "\n";
            esp += to_string(r) + "\n", c++;
        }
    assert(roda(to_string(c) + "\n" + in) == esp);
    // 2^(p-1) = 1 (Fermat), usado no texto
    assert(roda("1\n2 1000000006\n") == "1\n");
}

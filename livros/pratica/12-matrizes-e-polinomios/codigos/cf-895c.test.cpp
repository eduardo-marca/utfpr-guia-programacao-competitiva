// Compara com testar todos os subconjuntos (n pequeno).
#include "scripts/teste_solucao.hpp"
#include "cf-895c.cpp"
#undef main

int main() {
    assert(roda("4\n1 1 1 1\n") == "15\n");
    assert(roda("4\n2 2 2 2\n") == "7\n");
    assert(roda("5\n1 2 4 5 8\n") == "7\n");
    mt19937 rng(895);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 12 + 1;
        vi a(n);
        string in = to_string(n) + "\n";
        for (int& x : a) x = rng() % 70 + 1, in += to_string(x) + " ";
        ll cnt = 0;
        for (int S = 1; S < (1 << n); S++) {
            map<int, int> e;                // expoentes do produto
            for (int i = 0; i < n; i++)
                if (S >> i & 1) {
                    int x = a[i];
                    for (int p = 2; p <= x; p++)
                        while (x % p == 0) x /= p, e[p]++;
                }
            bool q = true;
            for (auto [p, c] : e) q &= c % 2 == 0;
            cnt += q;
        }
        assert(roda(in + "\n") == to_string(cnt) + "\n");
    }
}

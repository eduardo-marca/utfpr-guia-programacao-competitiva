// Contra todos os trechos.
#include "scripts/teste_solucao.hpp"
#include "final2023-c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 3000; rep++) {
        int n = rng() % 14 + 1, k = rng() % 4 + 1, r = 0;
        vi a(n);
        string e = to_string(n) + " " + to_string(k) + "\n";
        for (int& x : a) x = rng() % k, e += to_string(x + 1) + " ";
        for (int i = 0; i < n; i++) {
            vi c(k, 0);
            for (int j = i; j < n; j++) {
                c[a[j]]++;
                if (count(all(c), c[0]) == k) r = max(r, j - i + 1);
            }
        }
        assert(roda(e) == to_string(r) + "\n");
    }
}

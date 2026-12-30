// Compara a solução com a força bruta (todos os vetores) em casos pequenos.
#include "scripts/teste_solucao.hpp"
#include "cses-1746.cpp"
#undef main

ll bruta(int n, int m, const vi& x) {
    ll total = 0;
    vi a(n, 1);
    while (true) {
        bool ok = true;
        for (int i = 0; i < n; i++)
            if ((x[i] && a[i] != x[i]) || (i && abs(a[i] - a[i - 1]) > 1))
                ok = false;
        total += ok;
        int i = 0;                      // próximo vetor (contador em base m)
        while (i < n && a[i] == m) a[i++] = 1;
        if (i == n) break;
        a[i]++;
    }
    return total;
}

int main() {
    mt19937 rng(1746);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 6 + 1, m = rng() % 5 + 1;
        vi x(n);
        string e = to_string(n) + " " + to_string(m) + "\n";
        for (int& v : x) {
            v = rng() % 2 ? 0 : (int)(rng() % m + 1);
            e += to_string(v) + " ";
        }
        assert(roda(e) == to_string(bruta(n, m, x)) + "\n");
    }
}

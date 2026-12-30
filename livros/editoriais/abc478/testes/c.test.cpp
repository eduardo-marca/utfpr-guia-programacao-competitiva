// Problema C: todas as sequências com N <= 6 e valores até min(N, 4), com todo
// K, contra a definição. Depois, N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    for (int n = 2; n <= 6; n++) {
        int base = min(n, 4), total = 1;
        for (int i = 0; i < n; i++) total *= base;
        for (int m = 0; m < total; m++)
            for (int k = 1; k < n; k++) {
                vector<int> a;
                for (int i = 0, t = m; i < n; i++, t /= base)
                    a.push_back(t % base + 1);
                bool certo = false;
                for (int i = 0; i + k <= n; i++) {
                    vector<int> b = a;
                    sort(b.begin() + i, b.begin() + i + k);
                    if (is_sorted(b.begin(), b.end())) certo = true;
                }
                string e = to_string(n) + " " + to_string(k) + "\n";
                for (int v : a) e += to_string(v) + " ";
                assert(roda(e + "\n") == (certo ? "Yes\n" : "No\n"));
            }
    }

    // 2, 3, ..., N, 1: tudo muda de lugar, e K = N - 1 não basta.
    int n = 200000;
    string e = to_string(n) + " " + to_string(n - 1) + "\n";
    for (int i = 2; i <= n; i++) e += to_string(i) + " ";
    assert(roda(e + "1\n") == "No\n");
}

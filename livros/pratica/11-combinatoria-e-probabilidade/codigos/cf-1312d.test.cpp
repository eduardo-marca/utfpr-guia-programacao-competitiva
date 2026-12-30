// Compara com a enumeração de todos os vetores (n, m pequenos).
#include "scripts/teste_solucao.hpp"
#include "cf-1312d.cpp"
#undef main

int main() {
    for (int n = 2; n <= 6; n++)
        for (int m = 1; m <= 7; m++) {
            ll c = 0;
            vi a(n, 1);
            while (true) {
                map<int, int> f;
                for (int x : a) f[x]++;
                int pares = 0;
                bool ok = true;
                for (auto [v, k] : f) {
                    if (k == 2) pares++;
                    if (k > 2) ok = false;
                }
                int pico = max_element(all(a)) - a.begin();
                for (int i = 0; i < pico; i++) ok &= a[i] < a[i + 1];
                for (int i = pico; i + 1 < n; i++) ok &= a[i] > a[i + 1];
                c += ok && pares == 1;
                int i = 0;
                while (i < n && a[i] == m) a[i++] = 1;
                if (i == n) break;
                a[i]++;
            }
            string in = to_string(n) + " " + to_string(m) + "\n";
            assert(roda(in) == to_string(c) + "\n");
        }
    assert(roda("3 4\n") == "6\n");   // exemplo do texto
}

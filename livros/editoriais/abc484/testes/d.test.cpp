// Problema D: contra o conjunto de todas as listas obtidas. Todas as listas
// com N <= 6 e valores até min(N, 4); depois, N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

int main() {
    for (int n = 1; n <= 6; n++) {
        int k = min(n, 4), total = 1;
        for (int i = 0; i < n; i++) total *= k;
        for (int m = 0; m < total; m++) {
            vector<int> a;
            for (int i = 0, t = m; i < n; i++, t /= k) a.push_back(t % k + 1);
            set<vector<int>> listas;
            for (int i = 0; i < n; i++)
                for (int j = 0; j <= i; j++) {
                    vector<int> x = a;
                    x.erase(x.begin() + i);
                    x.insert(x.begin() + j, a[i]);
                    listas.insert(x);
                }
            string e = to_string(n) + "\n";
            for (int v : a) e += to_string(v) + " ";
            assert(roda(e + "\n") == to_string(listas.size()) + "\n");
        }
    }

    // Valores distintos: 1 + N(N - 1)/2, que não cabe em int.
    int n = 200000;
    string e = to_string(n) + "\n";
    for (int i = 1; i <= n; i++) e += to_string(i) + " ";
    assert(roda(e + "\n") == "19999900001\n");
}

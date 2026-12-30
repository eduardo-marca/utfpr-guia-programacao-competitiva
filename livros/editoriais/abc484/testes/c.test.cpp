// Problema C: todos os pares de listas com N <= 5 e valores até min(N, 3),
// contra todas as operações possíveis; depois, N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

string texto(const vector<int>& v) {
    string s;
    for (int x : v) s += to_string(x) + " ";
    return s + "\n";
}

int main() {
    for (int n = 1; n <= 5; n++) {
        int k = min(n, 3), total = 1;
        for (int i = 0; i < n; i++) total *= k;
        vector<vector<int>> listas;
        for (int m = 0; m < total; m++) {
            vector<int> v;
            for (int i = 0, t = m; i < n; i++, t /= k) v.push_back(t % k + 1);
            listas.push_back(v);
        }
        for (auto& a : listas) {
            set<vector<int>> alcanca;
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) {
                    vector<int> x = a;
                    x.erase(x.begin() + i);
                    x.insert(x.begin() + j, a[i]);
                    alcanca.insert(x);
                }
            for (auto& b : listas)
                assert(roda(to_string(n) + "\n" + texto(a) + texto(b)) ==
                       (alcanca.count(b) ? "Yes\n" : "No\n"));
        }
    }

    // O contraexemplo do texto: mesmos elementos, mas são duas trocas.
    assert(roda("4\n1 2 3 4\n2 1 4 3\n") == "No\n");

    int n = 200000;
    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    vector<int> b = a;
    rotate(b.begin(), b.begin() + 1, b.end());
    string p = to_string(n) + "\n";
    assert(roda(p + texto(a) + texto(b)) == "Yes\n");
    assert(roda(p + texto(b) + texto(a)) == "Yes\n");
    swap(b[0], b[1]);
    assert(roda(p + texto(a) + texto(b)) == "No\n");
}

// Problema F: contra a varredura do trecho em cada consulta; depois, N e Q
// máximos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 12 + 1, q = 30;
        auto valor = [&]() {
            int v = rng() % 5;
            return v < 3 ? -1 : v == 3 ? 1 : 1000000;
        };
        vector<int> a(n);
        string e = to_string(n) + " " + to_string(q) + "\n", certo;
        for (int& v : a) e += to_string(v = valor()) + " ";
        e += "\n";
        while (q--) {
            if (rng() % 2) {
                int i = rng() % n, x = valor();
                a[i] = x;
                e += "1 " + to_string(i + 1) + " " + to_string(x) + "\n";
            } else {
                int l = rng() % n, r = rng() % n;
                if (l > r) swap(l, r);
                set<int> s(a.begin() + l, a.begin() + r + 1);
                s.erase(-1);
                certo += s.size() <= 1 ? "Yes\n" : "No\n";
                e += "2 " + to_string(l + 1) + " " + to_string(r + 1) + "\n";
            }
        }
        assert(roda(e) == certo);
    }

    // Só coringas, menos as pontas: alterna a última entre 7 e 8.
    int n = 300000, q = 300000;
    string e = to_string(n) + " " + to_string(q) + "\n7 ", certo;
    for (int i = 1; i < n; i++) e += "-1 ";
    e += "\n";
    for (int i = 0; i < q / 2; i++) {
        e += "1 " + to_string(n) + (i % 2 ? " 7\n" : " 8\n");
        e += "2 1 " + to_string(n) + "\n";
        certo += i % 2 ? "Yes\n" : "No\n";
    }
    assert(roda(e) == certo);
}

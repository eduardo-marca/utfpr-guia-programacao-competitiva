// Problema D: casos aleatórios com N <= 8 contra a simulação que
// reconstrói a inversa, e um caso com N = Q = 5 * 10^5.
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

string texto(const vector<int>& p) {
    string s;
    for (size_t i = 0; i < p.size(); i++)
        s += (i ? " " : "") + to_string(p[i] + 1);
    return s + "\n";
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 10000; caso++) {
        int n = rng() % 7 + 2, q = rng() % 20 + 1;
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin(), p.end(), rng);
        string ent = to_string(n) + " " + to_string(q) + "\n" + texto(p);
        for (int i = 0; i < q; i++) {
            if (rng() % 3) {
                int x = rng() % n, y = rng() % n;
                while (x == y) y = rng() % n;
                if (x > y) swap(x, y);
                swap(p[x], p[y]);
                ent += "1 " + to_string(x + 1) + " " + to_string(y + 1) + "\n";
            } else {
                vector<int> nova(n);
                for (int j = 0; j < n; j++) nova[p[j]] = j;
                p = nova;
                ent += "2\n";
            }
        }
        assert(roda(ent) == texto(p));
    }

    // Deslocamento circular de 1 e um número ímpar de inversões: sobra o
    // deslocamento no outro sentido.
    const int n = 500000;
    vector<int> ida(n), volta(n);
    for (int i = 0; i < n; i++) {
        ida[i] = (i + 1) % n;
        volta[i] = (i + n - 1) % n;
    }
    string ent = to_string(n) + " " + to_string(n - 1) + "\n" + texto(ida);
    for (int i = 0; i < n - 1; i++) ent += "2\n";
    assert(roda(ent) == texto(volta));
}

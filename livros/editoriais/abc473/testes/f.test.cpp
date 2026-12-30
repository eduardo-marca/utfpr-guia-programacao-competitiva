// Problema F: gera, pelas inserções do enunciado, todas as strings de
// tamanho até 10 que podem ser obtidas, e compara as respostas.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    const int MAX = 10;
    vector<set<string>> boas(MAX + 1);
    boas[0].insert("");
    for (int t = 0; t < MAX; t++)
        for (const string& s : boas[t])
            for (int i = 0; i <= t; i++) {
                boas[t + 1].insert(s.substr(0, i) + "A" + s.substr(i));
                if (t + 2 <= MAX)
                    boas[t + 2].insert(s.substr(0, i) + "AB" + s.substr(i));
            }
    // Todas as strings de cada tamanho, inteiras.
    for (int t = 1; t <= MAX; t++)
        for (int m = 0; m < 1 << t; m++) {
            string s;
            for (int i = 0; i < t; i++) s += m >> i & 1 ? 'A' : 'B';
            string r = roda(to_string(t) + "\n" + s + "\n1\n2 1 " +
                            to_string(t) + "\n");
            assert(r == (boas[t].count(s) ? "Yes\n" : "No\n"));
        }
    // Trocas e consultas em trechos quaisquer.
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = 1 + rng() % MAX, q = 1 + rng() % 30;
        string s, esperado;
        for (int i = 0; i < n; i++) s += rng() % 3 ? 'A' : 'B';
        string ent = to_string(n) + "\n" + s + "\n" + to_string(q) + "\n";
        while (q--) {
            if (rng() % 2) {
                int i = rng() % n;
                s[i] = rng() % 3 ? 'A' : 'B';
                ent += "1 " + to_string(i + 1) + " " + s[i] + "\n";
            } else {
                int l = rng() % n, r = rng() % n;
                if (l > r) swap(l, r);
                ent += "2 " + to_string(l + 1) + " " + to_string(r + 1) + "\n";
                bool ok = boas[r - l + 1].count(s.substr(l, r - l + 1));
                esperado += ok ? "Yes\n" : "No\n";
            }
        }
        assert(roda(ent) == esperado);
    }
    // Casos grandes, contra uma varredura do trecho.
    for (int caso = 0; caso < 20; caso++) {
        int n = 3000, q = 3000;
        string s, esperado;
        for (int i = 0; i < n; i++) s += rng() % 100 < 52 ? 'A' : 'B';
        string ent = to_string(n) + "\n" + s + "\n" + to_string(q) + "\n";
        while (q--) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            if (rng() % 2) {
                s[l] = rng() % 100 < 52 ? 'A' : 'B';
                ent += "1 " + to_string(l + 1) + " " + s[l] + "\n";
            } else {
                ent += "2 " + to_string(l + 1) + " " + to_string(r + 1) + "\n";
                int saldo = 0;
                bool ok = true;
                for (int i = l; i <= r; i++) {
                    saldo += s[i] == 'A' ? 1 : -1;
                    if (saldo < 0) ok = false;
                }
                esperado += ok ? "Yes\n" : "No\n";
            }
        }
        assert(roda(ent) == esperado);
    }
}

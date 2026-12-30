// Confere as cores letra a letra, em palavras de um alfabeto pequeno.
#include "scripts/teste_solucao.hpp"
#include "final2023-d.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 1000; rep++) {
        int n = rng() % 20 + 1, g = rng() % 5 + 1;
        set<string> s;
        while (sz(s) < n) {
            string a = "abcdefg";
            shuffle(all(a), rng);
            s.insert(a.substr(0, 5));
        }
        vector<string> p(all(s));
        shuffle(all(p), rng);
        auto cor = [&](const string& a) {
            string r(5, 'X');
            for (int i = 0; i < 5; i++)
                for (int j = 0; j < 5; j++)
                    if (a[i] == p[0][j]) r[i] = i == j ? '*' : '!';
            return r;
        };
        string e = to_string(n) + "\n", r;
        for (auto& x : p) e += x + "\n";
        e += to_string(g) + "\n";
        while (g--) {
            string c = cor(p[rng() % n]);
            int q = 0;
            for (auto& x : p) q += cor(x) == c;
            e += c + "\n", r += to_string(q) + "\n";
        }
        assert(roda(e) == r);
    }
}

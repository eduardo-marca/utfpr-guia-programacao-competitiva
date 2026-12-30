// Contra a busca direta de cada gene no trecho.
#include "scripts/teste_solucao.hpp"
#include "sbc2026-g.cpp"
#undef main

int main() {
    assert(roda("ACGT\n2\nACGT\nGT\n2\n1 3\n2 4\n") == "-1\n2\n");
    mt19937 rng(2026);
    auto al = [&](int a, int b) { return int(rng() % (b - a + 1)) + a; };
    for (int rep = 0; rep < 1500; rep++) {
        int n = al(1, 12), k = al(1, 4);
        if (rep < 10) n = 700;                     // mais de um bloco
        auto palavra = [&](int t) {
            string s;
            while (t--) s += "ACGT"[al(0, k - 1)];
            return s;
        };
        string t = palavra(n), r;
        vector<string> genes;
        for (int i = al(1, 8); i--;) {
            string s = palavra(al(rep < 10 ? 4 : 1, rep < 10 ? 9 : 5));
            if (!count(all(genes), s)) genes.push_back(s);
        }
        string e = t + "\n" + to_string(sz(genes)) + "\n";
        for (auto& s : genes) e += s + "\n";
        e += "30\n";
        for (int q = 0; q < 30; q++) {
            int l = al(1, n), d = al(1, n), res = -1;
            if (l > d) swap(l, d);
            e += to_string(l) + " " + to_string(d) + "\n";
            string s = t.substr(l - 1, d - l + 1);
            for (int i = sz(genes) - 1; i >= 0; i--)
                if (s.find(genes[i]) != string::npos) res = i + 1;
            r += to_string(res) + "\n";
        }
        assert(roda(e) == r);
    }
}

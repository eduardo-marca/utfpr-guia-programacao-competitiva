// Contra a simulação com a lista completa de mensagens.
#include "scripts/teste_solucao.hpp"
#include "final2026-g.cpp"
#undef main

int main() {
    assert(roda("3 4\n1 2 3 1") == "2 1 1\n" && roda("2 3\n2 2 2") == "3 0\n");
    mt19937 rng(1);
    for (int rep = 0; rep < 2000; rep++) {
        int n = rng() % 5 + 2, m = rng() % 12 + 1;
        vector<pii> msg;
        string e = to_string(n) + " " + to_string(m) + "\n", r;
        for (int i = 0; i < m; i++) {
            int s = rng() % n + 1, d = s == n ? 1 : s + 1;
            for (auto [de, para] : msg) if (para == s) d = de;
            msg.push_back({s, d});
            e += to_string(s) + " ";
        }
        for (int p = 1; p <= n; p++) {
            int c = 0;
            for (auto [de, para] : msg) c += para == p;
            r += to_string(c) + (p < n ? " " : "\n");
        }
        assert(roda(e) == r);
    }
}

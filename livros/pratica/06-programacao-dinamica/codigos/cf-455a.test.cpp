// Compara com a simulação do jogo original (todas as escolhas possíveis).
#include "scripts/teste_solucao.hpp"
#include "cf-455a.cpp"
#undef main

ll joga(multiset<int> s) {
    ll melhor = 0;
    for (int v : set<int>(all(s))) {
        multiset<int> t = s;
        t.erase(t.find(v));
        t.erase(v - 1);
        t.erase(v + 1);
        melhor = max(melhor, v + joga(t));
    }
    return melhor;
}

int main() {
    mt19937 rng(455);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 7 + 1;
        multiset<int> s;
        string e = to_string(n) + "\n";
        for (int i = 0; i < n; i++) {
            int x = rng() % 6 + 1;
            s.insert(x);
            e += to_string(x) + " ";
        }
        assert(roda(e) == to_string(joga(s)) + "\n");
    }
    // pontuação acima de int: 10^5 elementos iguais a 10^5
    string e = "100000\n";
    for (int i = 0; i < 100000; i++) e += "100000 ";
    assert(roda(e) == "10000000000\n");
}

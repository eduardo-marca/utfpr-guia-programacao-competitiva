// Problema E: todas as permutações com N <= 6 e operações aleatórias, e casos
// aleatórios com N <= 50, contra a simulação direta; e N = M = 2 * 10^5 com
// todas as operações no intervalo inteiro, em que o resultado é conhecido.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

string texto(const vector<int>& p) {
    string s;
    for (size_t i = 0; i < p.size(); i++)
        s += to_string(p[i]) + (i + 1 == p.size() ? "\n" : " ");
    return s;
}

string entrada(const vector<int>& p, const vector<pair<int, int>>& ops) {
    string ent = to_string(p.size()) + " " + to_string(ops.size()) + "\n";
    ent += texto(p);
    for (auto [l, r] : ops) ent += to_string(l) + " " + to_string(r) + "\n";
    return ent;
}

void testa(vector<int> p, int m, mt19937& rng) {
    int n = p.size();
    vector<pair<int, int>> ops(m);
    for (auto& [l, r] : ops) {
        do {
            l = 1 + rng() % n;
            r = 1 + rng() % n;
        } while (l >= r);
    }
    string ent = entrada(p, ops);
    for (auto [l, r] : ops)
        iter_swap(min_element(p.begin() + l - 1, p.begin() + r),
                  max_element(p.begin() + l - 1, p.begin() + r));
    assert(roda(ent) == texto(p));
}

int main() {
    mt19937 rng(1);
    for (int n = 2; n <= 6; n++) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 1);
        do {
            for (int m : {1, 2, 10}) testa(p, m, rng);
        } while (next_permutation(p.begin(), p.end()));
    }
    for (int caso = 0; caso < 3000; caso++) {
        vector<int> p(2 + rng() % 49);
        iota(p.begin(), p.end(), 1);
        shuffle(p.begin(), p.end(), rng);
        testa(p, 1 + rng() % 60, rng);
    }

    // No intervalo inteiro, 1 e N trocam de lugar a cada operação.
    const int n = 200000;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    for (int m : {n, n - 1}) {
        vector<int> esperado = p;
        if (m % 2 == 1) swap(esperado[0], esperado[n - 1]);
        assert(roda(entrada(p, vector<pair<int, int>>(m, {1, n}))) ==
               texto(esperado));
    }
}

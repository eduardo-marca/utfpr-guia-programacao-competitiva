// Problema F: contra a soma direta.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    const int X = 500000;
    auto confere = [&](const vector<pair<int, int>>& t, const vector<int>& q) {
        string e = to_string(t.size()) + "\n", s;
        for (auto [a, b] : t) e += to_string(a) + " " + to_string(b) + "\n";
        e += to_string(q.size()) + "\n";
        for (int x : q) {
            e += to_string(x) + "\n";
            long long soma = 0;
            for (auto [a, b] : t) soma += (x + a) % b;
            s += to_string(soma) + "\n";
        }
        assert(roda(e) == s);
    };

    for (int caso = 0; caso < 400; caso++) {
        int n = rng() % 10 + 1, lim = caso % 2 ? 6 : X;
        vector<pair<int, int>> t(n);
        for (auto& [a, b] : t) b = rng() % lim + 1, a = rng() % b;
        vector<int> q = {0, X};
        for (int i = 0; i < 30; i++)
            q.push_back(rng() % (caso % 4 < 2 ? 30 : X + 1));
        confere(t, q);
    }

    // Pior caso: todos os pares (A, B) distintos com B pequeno, N máximo.
    vector<pair<int, int>> t;
    for (int b = 1; t.size() < 500000; b++)
        for (int a = 0; a < b && t.size() < 500000; a++) t.push_back({a, b});
    confere(t, {0, 1, 999, 123456, X - 1, X});
    // Todos os termos iguais, com B = 1 e com o maior B.
    confere(vector<pair<int, int>>(500000, {0, 1}), {0, 7, X});
    confere(vector<pair<int, int>>(500000, {0, X}), {0, X - 1, X});
}

// Problema C: põe Takahashi em cada turma e reconta todos os alunos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int n = 1 + rng() % 12, k = 1 + rng() % n;
        vector<int> a(n);
        string ent = to_string(n) + " " + to_string(k) + "\n";
        for (int& x : a) x = 1 + rng() % k, ent += to_string(x) + " ";
        int felizes = 0;
        for (int t = 1; t <= k; t++) {
            vector<int> b = a;
            b.push_back(t);
            auto conta = [&](int u) { return count(b.begin(), b.end(), u); };
            bool feliz = true;
            for (int u = 1; u <= k; u++)
                if (conta(u) > conta(t)) feliz = false;
            felizes += feliz;
        }
        assert(roda(ent) == to_string(felizes) + "\n");
    }
}

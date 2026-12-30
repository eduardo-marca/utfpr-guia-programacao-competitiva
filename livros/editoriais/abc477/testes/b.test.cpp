// Problema B: casos aleatórios contra uma solução que ordena as pessoas e
// olha só os vizinhos na ordem.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 20000; caso++) {
        int n = caso % 20 ? 2 + rng() % 7 : 100;
        int maximo = caso % 3 ? 1 + rng() % 30 : 1000000000;
        int d = 1 + rng() % (caso % 2 ? max(1, maximo / n) : maximo);
        vector<pair<int, int>> p(n);
        string ent = to_string(n) + " " + to_string(d) + "\n";
        for (int i = 0; i < n; i++) {
            p[i] = {int(1 + rng() % maximo), i + 1};
            ent += to_string(p[i].first) + " ";
        }
        sort(p.begin(), p.end());
        vector<int> certos;
        for (int i = 0; i < n; i++)
            if ((i == 0 || p[i].first - p[i - 1].first >= d) &&
                (i == n - 1 || p[i + 1].first - p[i].first >= d))
                certos.push_back(p[i].second);
        sort(certos.begin(), certos.end());
        string esperado = to_string(certos.size()) + "\n";
        for (size_t k = 0; k < certos.size(); k++)
            esperado += (k ? " " : "") + to_string(certos[k]);
        assert(roda(ent + "\n") == esperado + "\n");
    }
}

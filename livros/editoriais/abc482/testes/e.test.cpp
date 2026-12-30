// Problema E: contra as distâncias entre todos os pares; depois, árvores
// grandes.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

string entrada(const vector<pair<int, int>>& ar, const vector<int>& cor) {
    ostringstream e;
    e << cor.size() << '\n';
    for (auto [u, v] : ar) e << u + 1 << ' ' << v + 1 << '\n';
    for (int c : cor) e << c << ' ';
    e << '\n';
    return e.str();
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = rng() % 11 + 2, largura = caso % 2 ? n : 3;
        int cores = rng() % min(n, 3) + 1;
        vector<int> rot(n), cor(n);
        iota(rot.begin(), rot.end(), 0);
        shuffle(rot.begin(), rot.end(), rng);
        for (int& c : cor) c = rng() % cores + 1;
        vector<pair<int, int>> ar;
        vector<vector<int>> d(n, vector<int>(n, n));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (int i = 1; i < n; i++) {
            int u = rot[i], v = rot[i - 1 - rng() % min(i, largura)];
            ar.push_back({u, v});
            d[u][v] = d[v][u] = 1;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        int diam = 0, total = 0;
        for (auto& l : d) diam = max(diam, *max_element(l.begin(), l.end()));
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                total += d[i][j] == diam && cor[i] == cor[j];
        assert(roda(entrada(ar, cor)) == to_string(total) + "\n");
    }

    long long n = 200000;
    // Estrela com uma cor só: todo par de folhas serve (não cabe em int).
    vector<pair<int, int>> ar;
    for (int i = 1; i < n; i++) ar.push_back({0, i});
    long long folhas = n - 1, pares = folhas * (folhas - 1) / 2;
    assert(pares == 19999700001);  // citado no editorial
    assert(roda(entrada(ar, vector<int>(n, 1))) == to_string(pares) + "\n");
    // Caminho: um único par, com cores iguais ou diferentes.
    ar.clear();
    for (int i = 1; i < n; i++) ar.push_back({i - 1, i});
    vector<int> cor(n, 1);
    assert(roda(entrada(ar, cor)) == "1\n");
    cor[0] = 2;
    assert(roda(entrada(ar, cor)) == "0\n");
}

// Problema F: contra a enumeração de todos os destinos possíveis.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

// Escolhe o destino de x[i], x[i+1], ... gastando no máximo m.
int forca(const vector<int>& x, int i, int m, int usados) {
    if (i == (int)x.size()) return __builtin_popcount(usados);
    int r = 0;
    for (int d = 0; d <= m; d++)
        r = max(r, forca(x, i + 1, m - d, usados | 1 << (x[i] + d)));
    return r;
}

int main() {
    mt19937 rng(1);
    string e, certo;
    int casos = 6000;
    for (int caso = 0; caso < casos; caso++) {
        int total = rng() % 6 + 1, maxa = rng() % 8 + 1, m = rng() % 13;
        map<int, int> qtd;
        vector<int> x;
        for (int i = 0; i < total; i++) {
            x.push_back(rng() % maxa + 1);
            qtd[x.back()]++;
        }
        vector<pair<int, int>> v(qtd.begin(), qtd.end());
        shuffle(v.begin(), v.end(), rng);
        e += to_string(v.size()) + " " + to_string(m) + "\n";
        for (auto [a, b] : v) e += to_string(a) + " " + to_string(b) + "\n";
        certo += to_string(forca(x, 0, m, 0)) + "\n";
    }
    assert(roda(to_string(casos) + "\n" + e) == certo);

    // Caso grande: 200000 valores vizinhos, muitas cópias, m máximo.
    // Todas as sobras vão para depois do fim; os custos são os menores
    // possíveis: 1 a b-1 a partir do último, e assim por diante.
    int n = 200000, b = 1000000000;
    e = "1\n" + to_string(n) + " 1000000000000000000\n";
    for (int i = 1; i <= n; i++)
        e += to_string(i) + " " + to_string(b) + "\n";
    // O último valor sozinho cobre 1 + 2 + ... + (b - 1) < 10^18; o
    // seguinte entra com custos b + 1, b + 2, ...
    __int128 resto = (__int128)1000000000000000000 - (__int128)b * (b - 1) / 2;
    long long r = n + b - 1;
    for (long long c = b + 1; resto >= c; c++) resto -= c, r++;
    assert(roda(e) == to_string(r) + "\n");
}

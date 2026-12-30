// Problema E: contra a enumeração de todos os passeios crescentes.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int melhor_a_partir(const vector<array<int, 3>>& e, int v, int ultimo) {
    int r = 0;
    for (auto [a, b, c] : e)
        if (c > ultimo && (a == v || b == v))
            r = max(r, c + melhor_a_partir(e, a + b - v, c));
    return r;
}

int main() {
    mt19937 rng(1);
    string e, certo;
    int casos = 5000;
    for (int caso = 0; caso < casos; caso++) {
        int n = rng() % 5 + 2, maxc = rng() % 10 + 1;
        vector<array<int, 3>> pares;
        for (int a = 1; a <= n; a++)
            for (int b = a + 1; b <= n; b++)
                pares.push_back({a, b, int(rng() % maxc + 1)});
        shuffle(pares.begin(), pares.end(), rng);
        pares.resize(rng() % min<int>(pares.size(), 9) + 1);
        e += to_string(n) + " " + to_string(pares.size()) + "\n";
        for (auto [a, b, c] : pares)
            e += to_string(a) + " " + to_string(b) + " " + to_string(c) + "\n";
        int r = 0;
        for (int v = 1; v <= n; v++) r = max(r, melhor_a_partir(pares, v, 0));
        certo += to_string(r) + "\n";
    }
    assert(roda(to_string(casos) + "\n" + e) == certo);

    // Caso grande: um caminho com pesos crescentes, usado inteiro.
    int n = 200000;
    long long soma = 0;
    e = "1\n" + to_string(n) + " " + to_string(n - 1) + "\n";
    for (int i = 1; i < n; i++) {
        int c = 1000000000 - n + i;
        soma += c;
        e += to_string(i) + " " + to_string(i + 1) + " " + to_string(c) + "\n";
    }
    assert(roda(e) == to_string(soma) + "\n");
}

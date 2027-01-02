// Problema B: contra a definição, comparando cada par de lances.
#include "scripts/teste_solucao.hpp"
#include "../codigos/b.cpp"
#undef main

string forca_bruta(const vector<int>& a) {
    int n = a.size(), lance = 0, quem = -1;
    for (int i = 0; i < n; i++) {
        bool unico = true;
        for (int j = 0; j < n; j++) unico &= i == j || a[i] != a[j];
        if (unico && a[i] > lance) lance = a[i], quem = i + 1;
    }
    return to_string(quem) + "\n";
}

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = caso % 2 ? rng() % 8 + 1 : rng() % 100 + 1;
        int teto = caso % 2 ? 5 : 100;
        vector<int> a(n);
        string e = to_string(n) + "\n";
        for (int& x : a) x = rng() % teto + 1, e += to_string(x) + " ";
        assert(roda(e + "\n") == forca_bruta(a));
    }
}

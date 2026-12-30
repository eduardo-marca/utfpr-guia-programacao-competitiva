// Compara com uma força bruta exata: a fraqueza é o máximo de funções
// |S - x L| (S, L: soma e tamanho de um subvetor), e o mínimo do máximo
// fica num cruzamento S1 - x L1 = -(S2 - x L2), x = (S1 + S2) / (L1 + L2).
#include "scripts/teste_solucao.hpp"
#include "cf-578c.cpp"
#undef main

double fr(const vector<int>& a, double x) {
    double r = 0;
    for (int l = 0; l < sz(a); l++) {
        double s = 0;
        for (int k = l; k < sz(a); k++) s += a[k] - x, r = max(r, fabs(s));
    }
    return r;
}

int main() {
    assert(fabs(stod(roda("4\n1 -3 4 0\n")) - 3.5) < 1e-6);  // exemplo
    mt19937 rng(578);
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 6 + 1;
        vector<int> a(n);
        string in = to_string(n) + "\n";
        for (int& v : a) v = (int)(rng() % 21) - 10, in += to_string(v) + " ";
        vector<pll> seg;  // (soma, tamanho) de cada subvetor
        for (int l = 0; l < n; l++) {
            ll s = 0;
            for (int k = l; k < n; k++) s += a[k], seg.push_back({s, k - l + 1});
        }
        double melhor = 1e18;
        for (auto [s1, l1] : seg)
            for (auto [s2, l2] : seg)
                melhor = min(melhor, fr(a, double(s1 + s2) / (l1 + l2)));
        double saida = stod(roda(in + "\n"));
        assert(fabs(saida - melhor) <= 1e-6 * max(1.0, melhor));
    }
    // o maior caso: 2e5 valores alternando +1e4 e -1e4
    string in = "200000\n";
    for (int i = 0; i < 200000; i++) in += (i % 2 ? "-10000 " : "10000 ");
    assert(fabs(stod(roda(in + "\n")) - 10000) < 1e-6);
}

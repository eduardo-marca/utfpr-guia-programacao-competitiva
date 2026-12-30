// Problema E: contra a ordenação de todas as médias, comparadas como
// frações exatas; depois, casos extremos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 3000; caso++) {
        int n = rng() % 8 + 1;
        long long teto = caso % 3 == 0 ? 1000000000 : caso % 3 == 1 ? 10 : 2;
        vector<long long> a(n);
        for (auto& x : a) x = rng() % teto + 1;

        vector<pair<long long, long long>> medias;  // (soma, tamanho)
        for (int l = 0; l < n; l++) {
            long long s = 0;
            for (int r = l; r < n; r++) {
                s += a[r];
                medias.push_back({s, r - l + 1});
            }
        }
        sort(medias.begin(), medias.end(), [](auto x, auto y) {
            return x.first * y.second < y.first * x.second;
        });
        size_t k = rng() % medias.size();
        string e = to_string(n) + " " + to_string(k + 1) + "\n";
        for (auto x : a) e += to_string(x) + " ";
        long long certo = medias[k].first / medias[k].second;
        assert(roda(e) == to_string(certo) + "\n");
    }

    // n máximo, todos iguais a 10^9: a resposta é 10^9 para todo k.
    int n = 100000;
    string v;
    for (int i = 0; i < n; i++) v += " 1000000000";
    for (long long k : {1LL, n * (n + 1LL) / 2})
        assert(roda(to_string(n) + " " + to_string(k) + "\n" + v) ==
               "1000000000\n");
}

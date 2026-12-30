// Problema G: todos os intervalos com R <= 48 contra uma cobertura mínima por
// cadeias, feita com emparelhamento a partir da definição; todos com
// R <= 600 contra a maior subsequência não crescente dos popcounts; e
// intervalos [1, 2^k - 1], em que a resposta é um binomial.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

// Números com o mesmo A formam uma cadeia, e o problema pede o menor número
// de cadeias: quantidade de números menos o emparelhamento máximo.
int cadeias(int l, int r) {
    vector<int> par(r + 1, 0);  // par[j]: quem vem antes de j na cadeia
    vector<char> visto;
    function<bool(int)> tenta = [&](int i) {
        for (int j = i + 1; j <= r; j++) {
            if (visto[j] || __builtin_popcount(i) >= __builtin_popcount(j))
                continue;
            visto[j] = 1;
            if (par[j] == 0 || tenta(par[j])) {
                par[j] = i;
                return true;
            }
        }
        return false;
    };
    int total = r - l + 1;
    for (int i = l; i <= r; i++) {
        visto.assign(r + 1, 0);
        total -= tenta(i);
    }
    return total;
}

int main() {
    string ent, esperado;
    int casos = 0;
    auto pergunta = [&](long long l, long long r, long long resp) {
        ent += to_string(l) + " " + to_string(r) + "\n";
        esperado += to_string(resp) + "\n";
        casos++;
    };
    for (int l = 1; l <= 48; l++)
        for (int r = l; r <= 48; r++) pergunta(l, r, cadeias(l, r));
    for (int l = 1; l <= 600; l++) {
        // maior[p]: maior subsequência não crescente que termina em p.
        vector<int> maior(12, 0);
        for (int r = l; r <= 600; r++) {
            int p = __builtin_popcount(r);
            maior[p] = 1 + *max_element(maior.begin() + p, maior.end());
            pergunta(l, r, *max_element(maior.begin(), maior.end()));
        }
    }
    long long central = 1;  // binomial(k, piso(k / 2))
    for (int k = 1; k <= 59; k++) {
        // De k - 1 para k, com k - 1 par ou ímpar.
        central = k % 2 == 1 ? central * k / ((k + 1) / 2) : central * 2;
        pergunta(1, (1LL << k) - 1, central);
    }
    assert(roda(to_string(casos) + "\n" + ent) == esperado);

    // Exemplos do texto em que um único popcount não basta.
    assert(roda("2\n3 4\n7 12\n") == "2\n4\n");
}

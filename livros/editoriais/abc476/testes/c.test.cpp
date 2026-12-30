// Problema C: todas as sequências de 1 a 4 com N <= 6 e sequências aleatórias
// com N <= 40 contra a ordenação de cada prefixo; e N = 5 * 10^5 em ordem
// crescente, em ordem decrescente e com valores iguais.
#include "scripts/teste_solucao.hpp"
#include "../codigos/c.cpp"
#undef main

string entrada(const vector<int>& a) {
    string ent = to_string(a.size()) + "\n";
    for (int x : a) ent += to_string(x) + " ";
    return ent + "\n";
}

void testa(const vector<int>& a) {
    string esperado;
    for (size_t k = 3; k <= a.size(); k++) {
        vector<int> b(a.begin(), a.begin() + k);
        sort(b.rbegin(), b.rend());
        esperado += to_string(b[2]) + "\n";
    }
    assert(roda(entrada(a)) == esperado);
}

int main() {
    for (int n = 3; n <= 6; n++)
        for (int e = 0; e < 1 << (2 * n); e++) {
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = (e >> (2 * i)) % 4 + 1;
            testa(a);
        }
    mt19937 rng(1);
    for (int caso = 0; caso < 2000; caso++) {
        vector<int> a(3 + rng() % 38);
        int lim = caso % 2 ? 10 : 1000000000;
        for (int& x : a) x = 1 + rng() % lim;
        testa(a);
    }

    const int n = 500000;
    vector<int> sobe(n), desce(n), igual(n, 1000000000);
    string esp_sobe, esp_desce, esp_igual;
    for (int i = 0; i < n; i++) {
        sobe[i] = i + 1;
        desce[i] = n - i;
        if (i < 2) continue;
        esp_sobe += to_string(i - 1) + "\n";
        esp_desce += to_string(n - 2) + "\n";
        esp_igual += "1000000000\n";
    }
    assert(roda(entrada(sobe)) == esp_sobe);
    assert(roda(entrada(desce)) == esp_desce);
    assert(roda(entrada(igual)) == esp_igual);
}

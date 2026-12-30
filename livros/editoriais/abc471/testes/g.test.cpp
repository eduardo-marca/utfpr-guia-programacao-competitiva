// Problema G: contra a contagem direta para cada deslocamento, e casos com N
// e K máximos, conferidos em alguns deslocamentos.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

vector<int> gera(int n, int k, u64 estado, const vector<int>& b) {
    vector<int> a = b;
    while ((int)a.size() < n) {
        const u64 x = (((estado >> 18) ^ estado) >> 27) % (1ULL << 32);
        const u64 r = estado >> 59;
        const u64 y = ((x >> r) + (x << (32 - r))) % (1ULL << 32);
        a.push_back(y % k);
        estado = estado * 6364136223846793005ULL + 2026081520260815ULL;
    }
    return a;
}

int silabas(const vector<int>& a, const vector<int>& v, int desl) {
    int total = 0, antes = 0;
    for (int x : a) {
        const int agora = v[(x + desl) % v.size()];
        total += agora && !antes;
        antes = agora;
    }
    return total;
}

void testa(mt19937_64& rng, int n, int k, int m, int chance, int salto) {
    const u64 semente = rng() >> 4;
    vector<int> b(m), v(k);
    string e = to_string(n) + " " + to_string(k) + " " + to_string(semente) +
               " " + to_string(m) + "\n";
    for (int& x : b) e += to_string(x = rng() % k) + " ";
    e += "\n";
    for (int& x : v) e += to_string(x = int(rng() % 100) < chance) + " ";
    istringstream saida(roda(e + "\n"));
    const vector<int> a = gera(n, k, semente, b);
    for (int d = 0; d < k; d++) {
        int r;
        assert(saida >> r);
        if (d % salto == 0) assert(r == silabas(a, v, d));
    }
}

int main() {
    mt19937_64 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        const int n = 1 + rng() % 30, k = 1 + rng() % 12;
        testa(rng, n, k, 1 + rng() % n, 50, 1);
    }
    for (int k : {255, 256, 257, 512, 513})
        testa(rng, 20000, k, 1000, 50, 1);
    testa(rng, 7000000, 2300, 100000, 50, 100);
    testa(rng, 7000000, 2300, 1, 100, 100);  // só vogais
}

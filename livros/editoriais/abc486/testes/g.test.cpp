// Problema G: contra uma busca em largura nos estados (vértice, conjunto
// de arestas já percorridas), e três casos com n = 2000.
#include "scripts/teste_solucao.hpp"
#include "../codigos/g.cpp"
#undef main

int forca(const vector<array<int, 2>>& prox) {
    int n = prox.size(), cheio = (1 << 2 * n) - 1;
    vector<int> dist(n << 2 * n, -1), fila = {0};  // estado: v << 2n | mask
    dist[0] = 0;
    for (int i = 0; i < (int)fila.size(); i++) {
        int x = fila[i], v = x >> 2 * n, mask = x & cheio;
        if (mask == cheio) return dist[x];
        for (int c = 0; c < 2; c++) {
            int y = prox[v][c] << 2 * n | mask | 1 << (2 * v + c);
            if (dist[y] < 0) dist[y] = dist[x] + 1, fila.push_back(y);
        }
    }
    return -1;
}

int main() {
    mt19937 rng(1);
    int casos = 5000, possiveis = 0;
    string e = to_string(casos) + "\n", certo;
    for (int caso = 0; caso < casos; caso++) {
        int n = rng() % 5 + 1;
        vector<array<int, 2>> prox(n);
        e += to_string(n) + "\n";
        for (int i = 0; i < n; i++) {
            // Em metade dos casos, i -> i + 1 existe: tudo é alcançável.
            for (int& v : prox[i]) v = rng() % n;
            if (caso % 2 && i + 1 < n) prox[i][rng() % 2] = i + 1;
            e += to_string(prox[i][0] + 1) + " " + to_string(prox[i][1] + 1) +
                 "\n";
        }
        int r = forca(prox);
        possiveis += r >= 0;
        certo += to_string(r) + "\n";
    }
    assert(possiveis > 1000 && possiveis < 4000);
    assert(roda(e) == certo);

    // Casos grandes. Em "volta", i -> i + 1 e i -> 1: cada aresta de
    // volta i -> 1 obriga a andar de 1 até i. O passeio faz as voltas de
    // tamanho 1, ..., n e ainda a de n, que tem duas arestas para 1.
    int n = 2000;
    e = "1\n" + to_string(n) + "\n";
    for (int i = 1; i <= n; i++)
        e += to_string(i % n + 1) + " 1\n";
    assert(roda(e) == to_string(n * (n + 1) / 2 + n) + "\n");
    // Aleatórios: basta terminar dentro do tempo.
    for (int caso = 0; caso < 2; caso++) {
        e = "1\n" + to_string(n) + "\n";
        for (int i = 1; i <= n; i++)
            e += to_string(i % n + 1) + " " +
                 to_string(caso ? rng() % n + 1 : rng() % 40 + 1) + "\n";
        assert(stoi(roda(e)) >= 2 * n);
    }
}

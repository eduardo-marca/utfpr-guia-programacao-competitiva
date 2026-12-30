// Problema F: casos pequenos contra uma BFS em todas as configurações, com
// folga de duas casas para cada lado, e um caso extremo de conta conhecida.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 1500; caso++) {
        int n = 1 + rng() % 4, c = 7;  // coordenadas de 0 a 6
        int base = c + 4;
        auto sorteia = [&] {
            vector<int> p(c);
            iota(p.begin(), p.end(), 0);
            shuffle(p.begin(), p.end(), rng);
            p.resize(n);
            return p;
        };
        vector<int> s = sorteia(), t = sorteia();
        auto codigo = [&](const vector<int>& p) {
            int x = 0;
            for (int v : p) x = x * base + v + 2;
            return x;
        };
        vector<int> dist(pow(base, n) + 0.5, -1);
        queue<vector<int>> fila;
        dist[codigo(s)] = 0;
        fila.push(s);
        while (dist[codigo(t)] < 0) {
            vector<int> p = fila.front();
            fila.pop();
            int d = dist[codigo(p)];
            for (int i = 0; i < n; i++)
                for (int passo : {-1, 1}) {
                    vector<int> z = p;
                    z[i] += passo;
                    if (z[i] < -2 || z[i] > c + 1) continue;
                    for (int j = 0; j < n; j++)
                        if (j != i && p[j] == z[i]) z[j] = p[i];
                    if (dist[codigo(z)] >= 0) continue;
                    dist[codigo(z)] = d + 1;
                    fila.push(z);
                }
        }
        string ent = to_string(n) + "\n";
        for (int v : s) ent += to_string(v) + " ";
        for (int v : t) ent += to_string(v) + " ";
        assert(roda(ent + "\n") == to_string(dist[codigo(t)]) + "\n");
    }

    // N pessoas vão de 0..N-1 para 1e9, 1e9-1, ..., em ordem invertida:
    // cada uma passa por 1e9-N+1 buracos e todos os pares se invertem.
    long long n = 200000, m = 1000000000;
    string ent = to_string(n) + "\n";
    for (int i = 0; i < n; i++) ent += to_string(i) + " ";
    for (int i = 0; i < n; i++) ent += to_string(m - i) + " ";
    assert(roda(ent + "\n") ==
           to_string(n * (m - n + 1) + n * (n - 1) / 2) + "\n");
}

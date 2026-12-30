// Problema E: árvores aleatórias contra a simulação (remove a aresta e
// percorre), e o maior caminho possível contra a fórmula direta.
#include "scripts/teste_solucao.hpp"
#include "../codigos/e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int caso = 0; caso < 5000; caso++) {
        int n = 3 + 2 * (rng() % 10);
        int janela = 1 + rng() % n;  // 1 dá um caminho; n, árvore rasa
        vector<int> rot(n);
        iota(rot.begin(), rot.end(), 1);
        shuffle(rot.begin(), rot.end(), rng);
        vector<pair<int, int>> ar;
        for (int i = 1; i < n; i++) {
            int p = i - 1 - rng() % min(i, janela);
            ar.push_back(minmax({rot[i], rot[p]}));
        }
        shuffle(ar.begin(), ar.end(), rng);
        string ent = to_string(n) + "\n";
        for (auto [a, b] : ar) ent += to_string(a) + " " + to_string(b) + "\n";

        vector<long long> x(n + 1, 0);
        for (int i = 0; i < n - 1; i++) {
            vector<int> lado(n + 1, 0);
            lado[1] = 1;
            for (int rep = 0; rep < n; rep++)
                for (int j = 0; j < n - 1; j++)
                    if (j != i && (lado[ar[j].first] || lado[ar[j].second]))
                        lado[ar[j].first] = lado[ar[j].second] = 1;
            int com = accumulate(lado.begin(), lado.end(), 0);
            for (int v = 1; v <= n; v++)
                if (lado[v] == (com > n - com)) x[v] += i + 1;
        }
        string esperado;
        for (int v = 1; v <= n; v++)
            esperado += to_string(x[v]) + (v == n ? "\n" : " ");
        assert(roda(ent) == esperado);
    }

    // Caminho 1-2-...-N: a aresta i separa {1..i} de {i+1..N}.
    int n = 199999, m = n / 2;
    string ent = to_string(n) + "\n";
    for (int i = 1; i < n; i++)
        ent += to_string(i) + " " + to_string(i + 1) + "\n";
    istringstream saida(roda(ent));
    vector<long long> x(n + 2, 0);  // diferenças
    for (int i = 1; i < n; i++) {
        if (i > m) x[1] += i, x[i + 1] -= i;
        else x[i + 1] += i;
    }
    for (int v = 1; v <= n; v++) {
        x[v] += x[v - 1];
        long long y;
        saida >> y;
        assert(x[v] == y);
    }
}

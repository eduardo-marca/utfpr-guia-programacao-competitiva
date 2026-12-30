// Problema F: para N <= 7, executa a busca em todas as árvores rotuladas e
// compara a contagem de todas as permutações com Q_1 = 1. Depois, N máximo.
#include "scripts/teste_solucao.hpp"
#include "../codigos/f.cpp"
#undef main

vector<int> busca(int n, const vector<vector<int>>& adj) {
    vector<int> p;
    vector<bool> saiu(n + 1, false);
    set<int> s = {1};
    while (!s.empty()) {
        int x = *s.begin();
        s.erase(s.begin());
        saiu[x] = true;
        p.push_back(x);
        for (int v : adj[x])
            if (!saiu[v]) s.insert(v);
    }
    return p;
}

int main() {
    for (int n = 1; n <= 7; n++) {
        // Cada árvore corresponde a um código de Prüfer de tamanho n - 2.
        map<vector<int>, int> vezes;
        int tam = max(0, n - 2), total = 1;
        for (int i = 0; i < tam; i++) total *= n;
        for (int m = 0; m < total; m++) {
            vector<int> cod, grau(n + 1, 1);
            for (int i = 0, t = m; i < tam; i++, t /= n)
                cod.push_back(t % n + 1), grau[t % n + 1]++;
            if (n >= 2) cod.push_back(n);  // a última aresta chega em n
            vector<vector<int>> adj(n + 1);
            for (int v : cod) {
                int folha = 1;
                while (grau[folha] != 1) folha++;
                adj[folha].push_back(v), adj[v].push_back(folha);
                grau[folha]--, grau[v]--;
            }
            vector<int> p = busca(n, adj);
            assert((int)p.size() == n);
            vezes[p]++;
        }
        vector<int> q(n);
        iota(q.begin(), q.end(), 1);
        do {
            string e = to_string(n) + "\n";
            for (int v : q) e += to_string(v) + " ";
            assert(roda(e + "\n") == to_string(vezes[q]) + "\n");
        } while (next_permutation(q.begin() + 1, q.end()));
    }

    // Identidade: (N - 1)!. Decrescente depois do 1: só uma árvore.
    int n = 200000;
    long long fat = 1;
    string cresce = to_string(n) + "\n", desce = cresce + "1 ";
    for (int i = 1; i <= n; i++) {
        cresce += to_string(i) + " ";
        if (i < n) fat = fat * i % 998244353;
        if (i > 1) desce += to_string(n + 2 - i) + " ";
    }
    assert(roda(cresce + "\n") == to_string(fat) + "\n");
    assert(roda(desce + "\n") == "1\n");
}

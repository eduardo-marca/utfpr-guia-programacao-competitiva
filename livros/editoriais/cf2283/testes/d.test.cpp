// Problema D: há várias respostas. Simulamos as operações para todo k e
// conferimos se o k impresso alcança o melhor par (pretos, cinzas).
#include "scripts/teste_solucao.hpp"
#include "../codigos/d.cpp"
#undef main

using Arestas = vector<pair<int, int>>;

pair<int, int> simula(const vector<vector<int>>& adj, int k) {
    int n = (int)adj.size() - 1;
    vector<int> cor(n + 1, 0);  // 0 branco, 1 cinza, 2 preto
    for (int i = 1; i <= n; i++) {
        int j = k - i;
        if (j < 1 || j > n || j == i) continue;
        cor[i] = cor[j] = 2;
        function<bool(int, int)> anda = [&](int u, int pai) {
            bool acha = u == j;
            for (int w : adj[u])
                if (w != pai && anda(w, u)) acha = true;
            if (acha && cor[u] == 0) cor[u] = 1;
            return acha;
        };
        anda(i, 0);
    }
    return {count(cor.begin() + 1, cor.end(), 2),
            count(cor.begin() + 1, cor.end(), 1)};
}

void confere(const vector<pair<int, Arestas>>& casos) {
    string e = to_string(casos.size()) + "\n";
    for (auto& [n, ar] : casos) {
        e += to_string(n) + "\n";
        for (auto [u, v] : ar)
            e += to_string(u) + " " + to_string(v) + "\n";
    }
    istringstream saida(roda(e));
    for (auto& [n, ar] : casos) {
        vector<vector<int>> adj(n + 1);
        for (auto [u, v] : ar) adj[u].push_back(v), adj[v].push_back(u);
        int k;
        assert(saida >> k && k >= 1 && k <= 2 * n);
        pair<int, int> melhor = {0, 0};
        for (int j = 1; j <= 2 * n; j++) melhor = max(melhor, simula(adj, j));
        assert(simula(adj, k) == melhor);
    }
}

int main() {
    // Todas as árvores com até 6 vértices (subconjuntos de n - 1 arestas).
    vector<pair<int, Arestas>> casos;
    for (int n = 3; n <= 6; n++) {
        Arestas todas;
        for (int u = 1; u <= n; u++)
            for (int v = u + 1; v <= n; v++) todas.push_back({u, v});
        for (int m = 0; m < 1 << todas.size(); m++) {
            if (__builtin_popcount(m) != n - 1) continue;
            vector<int> pai(n + 1);
            iota(pai.begin(), pai.end(), 0);
            function<int(int)> f = [&](int x) {
                return pai[x] == x ? x : pai[x] = f(pai[x]);
            };
            Arestas ar;
            bool ok = true;
            for (int i = 0; i < (int)todas.size(); i++) {
                if (!(m >> i & 1)) continue;
                auto [u, v] = todas[i];
                if (f(u) == f(v)) ok = false;
                pai[f(u)] = f(v);
                ar.push_back(todas[i]);
            }
            if (ok) casos.push_back({n, ar});
        }
    }
    assert(casos.size() == 3 + 16 + 125 + 1296);  // fórmula de Cayley
    confere(casos);

    // Árvores aleatórias com até 15 vértices.
    mt19937 rng(1);
    casos.clear();
    for (int caso = 0; caso < 2000; caso++) {
        int n = rng() % 13 + 3, perto = rng() % 3 + 1;
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin() + 1, p.end(), rng);
        Arestas ar;
        for (int i = 2; i <= n; i++) {
            int menor = perto == 1 ? 1 : max(1, i - perto);
            ar.push_back({p[i], p[menor + rng() % (i - menor)]});
        }
        casos.push_back({n, ar});
    }
    confere(casos);

    // Caminho com o tamanho máximo ímpar, para ver o tempo e a pilha.
    int n = 299999;
    string e = "1\n" + to_string(n) + "\n";
    for (int i = 1; i < n; i++)
        e += to_string(i) + " " + to_string(i + 1) + "\n";
    assert(roda(e) == to_string(n + 1) + "\n");
}

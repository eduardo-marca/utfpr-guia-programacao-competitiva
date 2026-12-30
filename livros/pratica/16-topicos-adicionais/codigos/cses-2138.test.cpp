// Compara com uma BFS a partir de cada vértice (DAGs aleatórios, com
// mais de 64 vértices para passar por vários blocos).
#include "scripts/teste_solucao.hpp"
#include "cses-2138.cpp"
#undef main

int main() {
    assert(roda("5 6\n1 2\n1 3\n1 4\n2 3\n3 5\n4 5\n") == "5 3 2 2 1\n");
    // texto: somar os sucessores contaria o 4 duas vezes (5 em vez de 4)
    assert(roda("4 4\n1 2\n1 3\n2 4\n3 4\n") == "4 2 2 1\n");
    assert(1 + 2 + 2 == 5);
    mt19937 rng(2138);
    for (int t = 0; t < 60; t++) {
        int n = rng() % 150 + 1, m = rng() % 300;
        vi rot(n);
        iota(all(rot), 1);
        shuffle(all(rot), rng);         // a ordem topológica fica escondida
        vector<vi> adj(n + 1);
        string in = to_string(n) + " " + to_string(m) + "\n";
        int cnt = 0;
        string ar;
        for (int i = 0; i < m && n > 1; i++) {
            int x = rng() % n, y = rng() % n;
            if (x == y) continue;
            if (x > y) swap(x, y);
            adj[rot[x]].push_back(rot[y]), cnt++;
            ar += to_string(rot[x]) + " " + to_string(rot[y]) + "\n";
        }
        in = to_string(n) + " " + to_string(cnt) + "\n" + ar;
        string esp;
        for (int s = 1; s <= n; s++) {
            vector<bool> vis(n + 1, false);
            vi fila = {s};
            vis[s] = true;
            for (int i = 0; i < sz(fila); i++)
                for (int v : adj[fila[i]])
                    if (!vis[v]) vis[v] = true, fila.push_back(v);
            esp += to_string(sz(fila)) + (s == n ? "\n" : " ");
        }
        assert(roda(in) == esp);
    }
}

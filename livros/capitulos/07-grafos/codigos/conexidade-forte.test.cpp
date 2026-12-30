#include "conexidade-forte.cpp"
bool forte(int n, const vector<int>& m) {        // m[u] = máscara de vizinhos
    for (int s = 0; s < n; s++) {
        int v = 1 << s;
        for (int k = 0; k < n; k++)
            for (int u = 0; u < n; u++) if (v >> u & 1) v |= m[u];
        if (v != (1 << n) - 1) return false;
    }
    return true;
}
int main() {
    assert(sz(torna_fortemente_conexo({{1, 2}, {}, {}, {}})) == 3);  // texto
    auto testa = [](int n, vector<pii> e) {
        vector<vi> adj(n);
        for (auto [a, b] : e) adj[a - 1].push_back(b - 1);
        return sz(torna_fortemente_conexo(adj));
    };
    // exemplos da prova de 2022 (Habilitando a Movimentação)
    assert(testa(7, {{1,2},{2,3},{3,1},{6,1},{6,4},{4,5},{7,6}}) == 2);
    assert(testa(2, {}) == 2 && testa(2, {{1,2}}) == 1 && testa(3, {{1,2},{2,3},{3,1}}) == 0);
    assert(testa(6, {{1,2},{1,3},{4,6},{5,6}}) == 3);
    mt19937 rng(9);
    for (int t = 0; t < 1500; t++) {
        int n = rng() % 5 + 1, q = rng() % 7;
        vector<vi> adj(n);
        vi m(n, 0);
        for (int i = 0; i < q; i++) {
            int a = rng() % n, b = rng() % n;
            adj[a].push_back(b), m[a] |= 1 << b;
        }
        auto r = torna_fortemente_conexo(adj);
        // menor número de arestas por BFS em profundidade crescente
        function<bool(int, int)> da = [&](int ini, int k) {
            if (forte(n, m)) return true;
            if (k == 0) return false;
            for (int e = ini; e < n * n; e++) {
                int a = e / n, b = e % n;
                if (a == b || m[a] >> b & 1) continue;
                m[a] |= 1 << b;
                bool ok = da(e + 1, k - 1);
                m[a] ^= 1 << b;
                if (ok) return true;
            }
            return false;
        };
        int k = 0;
        while (!da(0, k)) k++;
        assert(sz(r) == k);
        for (auto [a, b] : r) m[a] |= 1 << b;
        assert(forte(n, m));
    }
    for (int t = 0; t < 3000; t++) {             // maiores: só a validade
        int n = rng() % 25 + 1, q = rng() % 30;
        vector<vi> adj(n);
        vi m(n, 0);
        for (int i = 0; i < q; i++) {
            int a = rng() % n, b = rng() % n;
            adj[a].push_back(b), m[a] |= 1 << b;
        }
        for (auto [a, b] : torna_fortemente_conexo(adj)) m[a] |= 1 << b;
        assert(forte(n, m));
    }
}

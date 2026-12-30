// Contra todas as ordens válidas de visita.
#include "scripts/teste_solucao.hpp"
#include "final2023-e.cpp"
#undef main

int main() {
    mt19937 rng(1);
    for (int rep = 0; rep < 1500; rep++) {
        int n = rng() % 7 + 1, r = rng() % n + 1;
        vector<vi> adj(n + 1);
        string e = to_string(n) + " " + to_string(r) + "\n";
        vi rot(n);
        iota(all(rot), 1);
        shuffle(all(rot), rng);
        for (int i = 1; i < n; i++) {
            int u = rot[i], v = rot[rng() % i];
            adj[u].push_back(v), adj[v].push_back(u);
            e += to_string(u) + " " + to_string(v) + "\n";
        }
        ll melhor = 0;
        function<void(int, int, ll)> f = [&](int vis, int t, ll s) {
            if (t > n) { melhor = max(melhor, s); return; }
            for (int v = 1; v <= n; v++) {
                if (vis >> v & 1) continue;
                bool ok = false;
                for (int u : adj[v]) ok |= vis >> u & 1;
                if (ok) f(vis | 1 << v, t + 1, s + (ll)t * v);
            }
        };
        f(1 << r, 2, r);
        assert(roda(e) == to_string(melhor) + "\n");
    }
}

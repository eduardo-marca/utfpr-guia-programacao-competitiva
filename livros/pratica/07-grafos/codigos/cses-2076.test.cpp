// Compara com a força bruta: tira cada estrada e testa a conexidade.
#include "scripts/teste_solucao.hpp"
#include "cses-2076.cpp"
#undef main

int main() {
    mt19937 rng(2076);
    for (int t = 0; t < 3000; t++) {
        int n = rng() % 7 + 2;
        set<pii> es;
        for (int i = 1; i < n; i++) {           // árvore aleatória: conexo
            int j = rng() % i;
            es.insert({j, i});
        }
        int extra = rng() % 5;
        while (extra--) {
            int a = rng() % n, b = rng() % n;
            if (a != b) es.insert({min(a, b), max(a, b)});
        }
        vector<pii> ev(all(es));
        shuffle(all(ev), rng);
        string in = to_string(n) + " " + to_string(sz(ev)) + "\n";
        for (auto [a, b] : ev) in += to_string(a + 1) + " " + to_string(b + 1) + "\n";
        set<pii> esp;
        for (int x = 0; x < sz(ev); x++) {
            vector<vi> adj(n);
            for (int i = 0; i < sz(ev); i++)
                if (i != x) adj[ev[i].first].push_back(ev[i].second),
                            adj[ev[i].second].push_back(ev[i].first);
            vector<bool> vis(n, false);
            vi st = {0};
            vis[0] = true;
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                for (int v : adj[u]) if (!vis[v]) vis[v] = true, st.push_back(v);
            }
            if (count(all(vis), false)) esp.insert(ev[x]);
        }
        istringstream is(roda(in));
        int k;
        is >> k;
        set<pii> got;
        for (int i = 0; i < k; i++) {
            int a, b;
            is >> a >> b;
            got.insert({min(a, b) - 1, max(a, b) - 1});
        }
        assert(k == sz(esp) && got == esp);
    }
}

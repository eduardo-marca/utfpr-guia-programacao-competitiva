#include "bitset.cpp"
int main() {
    mt19937 g(331);
    for (int t = 0; t < 200; t++) {
        int n = g() % 12;
        vi a(n);
        for (auto& v : a) v = g() % 20;
        auto b = somas_subconjuntos(a);
        for (int s = 0; s < 250; s++) {
            bool ok = false;
            for (int m = 0; m < (1 << n) && !ok; m++) {
                int x = 0;
                for (int i = 0; i < n; i++) if (m >> i & 1) x += a[i];
                ok = x == s;
            }
            assert(b[s] == ok);
        }
    }
    for (int t = 0; t < 200; t++) {
        int n = 1 + g() % 150;
        vi perm(n);
        iota(all(perm), 0), shuffle(all(perm), g);
        vector<vi> adj(n);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (g() % 10 == 0) adj[perm[i]].push_back(perm[j]);
        vi alc = alcancaveis(n, adj);
        for (int v = 0; v < n; v++) {
            vector<bool> vis(n);
            vector<int> st = {v};
            vis[v] = true;
            int c = 0;
            while (!st.empty()) { int x = st.back(); st.pop_back(); c++; for (int u : adj[x]) if (!vis[u]) vis[u] = true, st.push_back(u); }
            assert(alc[v] == c);
        }
    }
}

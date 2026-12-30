#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// SBC 2026 G (Genes): menor índice de gene dentro de T[L..R]. Aho-Corasick
// dá as ocorrências; varredura em R, com mínimos em blocos na posição
// inicial. O(|T| sqrt S + Q sqrt |T|).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string t;
    int g, q;
    cin >> t >> g;
    const int INF = 1e9, B = 320;
    auto cod = [](char c) { return (int)string("ACGT").find(c); };
    vector<array<int, 4>> go(1, {0, 0, 0, 0});     // 0 = sem filho
    vi id(1, INF), tam(1, 0);
    for (int i = 1; i <= g; i++) {
        string s;
        cin >> s;
        int v = 0;
        for (char ch : s) {
            int c = cod(ch);
            if (!go[v][c]) {
                int novo = sz(go);
                go[v][c] = novo;
                go.push_back({0, 0, 0, 0});
                id.push_back(INF), tam.push_back(0);
            }
            v = go[v][c];
        }
        id[v] = i, tam[v] = sz(s);
    }
    // link: maior sufixo na trie; dic: maior sufixo próprio que é gene
    vi link(sz(go), 0), dic(sz(go), 0), fila = {0};
    for (int i = 0; i < sz(fila); i++) {
        int v = fila[i];
        if (v) dic[v] = tam[link[v]] ? link[v] : dic[link[v]];
        for (int c = 0; c < 4; c++) {
            int& u = go[v][c];
            int f = v ? go[link[v]][c] : 0;
            if (u) link[u] = f, fila.push_back(u);
            else u = f;
        }
    }
    int n = sz(t);
    cin >> q;
    vector<vector<pii>> cons(n);                   // cons[R]: (L, consulta)
    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        cons[r - 1].push_back({l - 1, i});
    }
    vi pos(n, INF), bloco(n / B + 1, INF), res(q);
    int v = 0;
    for (int r = 0; r < n; r++) {
        v = go[v][cod(t[r])];
        for (int u = tam[v] ? v : dic[v]; u; u = dic[u]) {
            int l = r - tam[u] + 1;                // ocorrência em [l, r]
            pos[l] = min(pos[l], id[u]);
            bloco[l / B] = min(bloco[l / B], id[u]);
        }
        for (auto [l, i] : cons[r]) {              // mínimo em pos[l..r]
            int m = INF, x = l;
            for (; x <= r && x % B; x++) m = min(m, pos[x]);
            for (; x <= r; x += B) m = min(m, bloco[x / B]);
            res[i] = m;
        }
    }
    for (int x : res) cout << (x == INF ? -1 : x) << '\n';
}

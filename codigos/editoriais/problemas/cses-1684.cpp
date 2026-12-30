#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj, inv;  // inv: as setas ao contrário
vector<int> ordem;             // vértices na ordem em que terminam
vector<int> comp;              // componente de cada vértice; 0 = sem
vector<bool> visto;

void dfs1(int u) {
    visto[u] = true;
    for (int v : adj[u])
        if (!visto[v]) dfs1(v);
    ordem.push_back(u);
}

void dfs2(int u, int c) {
    comp[u] = c;
    for (int v : inv[u])
        if (comp[v] == 0) dfs2(v, c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    // Vértice 2i: a cobertura i entra. Vértice 2i + 1: não entra.
    // O contrário de um vértice v é v ^ 1.
    int total = 2 * m;
    adj.resize(total);
    inv.resize(total);
    auto implica = [&](int u, int v) {
        adj[u].push_back(v);
        inv[v].push_back(u);
    };
    for (int i = 0; i < n; i++) {
        char s, t;
        int x, y;
        cin >> s >> x >> t >> y;
        int a = 2 * (x - 1) + (s == '-');
        int b = 2 * (y - 1) + (t == '-');
        implica(a ^ 1, b);  // se o primeiro desejo falha, vale o segundo
        implica(b ^ 1, a);
    }

    visto.assign(total, false);
    comp.assign(total, 0);
    for (int v = 0; v < total; v++)
        if (!visto[v]) dfs1(v);
    int c = 0;
    for (int i = total - 1; i >= 0; i--)
        if (comp[ordem[i]] == 0) dfs2(ordem[i], ++c);

    string pizza;
    for (int i = 0; i < m; i++) {
        if (comp[2 * i] == comp[2 * i + 1]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        // Vale o que está mais adiante no sentido das setas.
        pizza += comp[2 * i] > comp[2 * i + 1] ? "+ " : "- ";
    }
    cout << pizza << '\n';
}

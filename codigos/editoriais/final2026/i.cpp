#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2026 I (Imprecise Location): uma varredura acha a menor região que
// contém cada canto; a resposta é o LCA de dois cantos opostos na árvore de
// regiões, com o plano inteiro como raiz (0). O((N + Q) log N).

// LCA (menor ancestral comum) com binary lifting. Árvore 0..n-1 com raiz
// r. up[j][v] = ancestral 2^j de v (a raiz é pai de si mesma).
// Pré-processamento O(n log n); kth, lca e dist em O(log n).
struct LCA {
    int LOG = 1;
    vi prof;
    vector<vi> up;
    LCA(const vector<vi>& adj, int r = 0) : prof(sz(adj), 0) {
        int n = sz(adj);
        while ((1 << LOG) < n) LOG++;
        up.assign(LOG, vi(n, r));
        vi fila = {r};
        vector<bool> vis(n, false);
        vis[r] = true;
        for (int i = 0; i < sz(fila); i++)      // BFS: pais e profundidades
            for (int v : adj[fila[i]])
                if (!vis[v]) {
                    vis[v] = true, up[0][v] = fila[i];
                    prof[v] = prof[fila[i]] + 1, fila.push_back(v);
                }
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++) up[j][v] = up[j - 1][up[j - 1][v]];
    }
    int kth(int v, int k) {                     // k-ésimo ancestral (k <= prof)
        for (int j = 0; j < LOG; j++)
            if (k >> j & 1) v = up[j][v];
        return v;
    }
    int lca(int a, int b) {
        if (prof[a] < prof[b]) swap(a, b);
        a = kth(a, prof[a] - prof[b]);          // iguala as profundidades
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; j--)      // sobe enquanto diferentes
            if (up[j][a] != up[j][b]) a = up[j][a], b = up[j][b];
        return up[0][a];
    }
    int dist(int a, int b) { return prof[a] + prof[b] - 2 * prof[lca(a, b)]; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    vector<array<ll, 4>> ret(n + 1);
    // Eventos em x: 0 = consulta; 1 = região sai; 2 = região entra.
    vector<array<ll, 3>> ev;
    for (int i = 1; i <= n; i++) {
        for (ll& v : ret[i]) cin >> v;
        ev.push_back({ret[i][0], 2, i});
        ev.push_back({ret[i][2], 1, i});
    }
    cin >> q;
    vector<pll> canto(2 * q);
    for (int i = 0; i < q; i++) {
        ll x, y, r;
        cin >> x >> y >> r;
        canto[2 * i] = {x - r, y - r}, canto[2 * i + 1] = {x + r, y + r};
    }
    for (int i = 0; i < 2 * q; i++) ev.push_back({canto[i].first, 0, i});
    sort(all(ev));
    vi pai(n + 1, 0), dono(2 * q);
    // Lados horizontais das regiões ativas: y -> região logo acima dele.
    map<ll, int> lado;
    auto acha = [&](ll y) {
        auto it = lado.lower_bound(y);
        return it == lado.begin() ? 0 : prev(it)->second;
    };
    vector<vi> adj(n + 1);
    for (auto [x, tipo, i] : ev) {
        if (tipo == 0) {
            dono[i] = acha(canto[i].second);
        } else if (tipo == 1) {
            lado.erase(ret[i][1]), lado.erase(ret[i][3]);
        } else {
            pai[i] = acha(ret[i][1]);
            adj[pai[i]].push_back(i);
            lado[ret[i][1]] = i, lado[ret[i][3]] = pai[i];
        }
    }
    LCA lca(adj);
    for (int i = 0; i < q; i++) {
        int r = lca.lca(dono[2 * i], dono[2 * i + 1]);
        if (r) cout << r << "\n";
        else cout << "*\n";
    }
}

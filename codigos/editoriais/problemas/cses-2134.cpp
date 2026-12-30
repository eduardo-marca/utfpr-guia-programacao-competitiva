#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> valor(n + 1);
    for (int v = 1; v <= n; v++) cin >> valor[v];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Ordem de uma BFS a partir de 1: cada pai vem antes dos filhos.
    vector<int> pai(n + 1, 0), ordem = {1};
    for (int i = 0; i < n; i++)
        for (int v : adj[ordem[i]])
            if (v != pai[ordem[i]]) {
                pai[v] = ordem[i];
                ordem.push_back(v);
            }
    // tam: tamanho da subárvore; pesado: filho com a maior subárvore
    vector<int> tam(n + 1, 1), pesado(n + 1, 0);
    for (int i = n - 1; i > 0; i--) {
        int v = ordem[i], p = pai[v];
        tam[p] += tam[v];
        if (pesado[p] == 0 || tam[v] > tam[pesado[p]]) pesado[p] = v;
    }
    // Cada cadeia ocupa posições seguidas; topo: vértice mais alto dela.
    vector<int> topo(n + 1), pos(n + 1);
    int livre = 0;
    for (int v : ordem) {
        if (v != 1 && pesado[pai[v]] == v) continue;  // não começa cadeia
        for (int u = v; u != 0; u = pesado[u]) {
            topo[u] = v;
            pos[u] = livre++;
        }
    }

    // Segment tree de máximo; as folhas ficam em n, ..., 2n - 1.
    vector<int> arv(2 * n, 0);
    for (int v = 1; v <= n; v++) arv[n + pos[v]] = valor[v];
    for (int i = n - 1; i > 0; i--) arv[i] = max(arv[2 * i], arv[2 * i + 1]);
    auto maximo = [&](int l, int r) {  // posições l a r, inclusive
        int m = 0;
        for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) m = max(m, arv[l++]);
            if (r & 1) m = max(m, arv[--r]);
        }
        return m;
    };

    while (q--) {
        int tipo, a, b;
        cin >> tipo >> a >> b;
        if (tipo == 1) {
            int i = n + pos[a];
            arv[i] = b;
            for (i /= 2; i > 0; i /= 2)
                arv[i] = max(arv[2 * i], arv[2 * i + 1]);
            continue;
        }
        int resposta = 0;
        while (topo[a] != topo[b]) {
            // Sobe quem está na cadeia com topo de menor subárvore: ela
            // não contém o outro vértice.
            if (tam[topo[a]] > tam[topo[b]]) swap(a, b);
            resposta = max(resposta, maximo(pos[topo[a]], pos[a]));
            a = pai[topo[a]];
        }
        if (pos[a] > pos[b]) swap(a, b);
        resposta = max(resposta, maximo(pos[a], pos[b]));
        cout << resposta << ' ';
    }
    cout << '\n';
}

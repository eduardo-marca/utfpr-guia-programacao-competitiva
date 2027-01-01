#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    // Ordem em que cada pai aparece antes dos filhos.
    vector<int> pai(n + 1), ordem = {1};
    for (int i = 0; i < (int)ordem.size(); i++) {
        int v = ordem[i];
        for (int u : adj[v]) {
            if (u != pai[v]) {
                pai[u] = v;
                ordem.push_back(u);
            }
        }
    }
    // baixo[v]: maneiras na subárvore de v, com v preto.
    vector<long long> baixo(n + 1, 1 % m), cima(n + 1, 1 % m);
    for (int i = n - 1; i > 0; i--) {
        int v = ordem[i];
        baixo[pai[v]] = baixo[pai[v]] * (baixo[v] + 1) % m;
    }
    // cima[v]: fator que vem do lado do pai de v (1 na raiz).
    for (int v : ordem) {
        int k = adj[v].size();
        // suf[i]: produto dos filhos da posição i em diante
        vector<long long> suf(k + 1, 1 % m);
        for (int i = k - 1; i >= 0; i--) {
            int u = adj[v][i];
            suf[i] = suf[i + 1];
            if (u != pai[v]) suf[i] = suf[i] * (baixo[u] + 1) % m;
        }
        long long pre = cima[v];  // lado do pai e filhos já vistos
        for (int i = 0; i < k; i++) {
            int u = adj[v][i];
            if (u == pai[v]) continue;
            cima[u] = (pre * suf[i + 1] + 1) % m;
            pre = pre * (baixo[u] + 1) % m;
        }
    }
    for (int v = 1; v <= n; v++) cout << baixo[v] * cima[v] % m << '\n';
}

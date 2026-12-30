#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> para, cap;    // a volta da aresta i é a i ^ 1
vector<vector<int>> adj;  // índices das arestas que saem de cada vértice
vector<bool> visto;

void liga(int a, int b, int cIda, int cVolta) {
    adj[a].push_back(para.size());
    para.push_back(b);
    cap.push_back(cIda);
    adj[b].push_back(para.size());
    para.push_back(a);
    cap.push_back(cVolta);
}

// Procura um caminho de u até n com espaço e passa 1 unidade por ele.
bool aumenta(int u) {
    if (u == n) return true;
    visto[u] = true;
    for (int i : adj[u])
        if (cap[i] > 0 && !visto[para[i]] && aumenta(para[i])) {
            cap[i]--;
            cap[i ^ 1]++;
            return true;
        }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    adj.resize(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        liga(a, b, 1, 0);
    }
    int dias = 0;
    while (visto.assign(n + 1, false), aumenta(1)) dias++;

    cout << dias << '\n';
    for (int d = 0; d < dias; d++) {
        // Segue teletransportes usados, gastando cada um.
        vector<int> rota = {1};
        while (rota.back() != n)
            for (int i : adj[rota.back()])
                if (i % 2 == 0 && cap[i] == 0) {
                    cap[i] = 1;
                    rota.push_back(para[i]);
                    break;
                }
        cout << rota.size() << '\n';
        for (int v : rota) cout << v << ' ';
        cout << '\n';
    }
}

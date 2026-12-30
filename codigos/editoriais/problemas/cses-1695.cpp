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
        liga(a, b, 1, 1);  // rua de mão dupla
    }
    int ruas = 0;
    while (visto.assign(n + 1, false), aumenta(1)) ruas++;

    // A última busca falhou: visto marca o lado do banco.
    cout << ruas << '\n';
    for (int i = 0; i < 2 * m; i += 2) {
        int a = para[i ^ 1], b = para[i];
        if (visto[a] != visto[b]) cout << a << ' ' << b << '\n';
    }
}

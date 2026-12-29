#include <bits/stdc++.h>
using namespace std;

int n1, n2;
vector<int> g[101], filhos[101];  // g: árvore T1; filhos: T2 com raiz 1
int memo[101][101][101];          // 0: não calculado, 1: não, 2: sim

bool cabe(int u, int p, int v);

// Procura um vizinho de u para o filho c, mudando os outros se preciso.
bool tentar(int u, int p, int c, vector<int>& dono, vector<bool>& visto) {
    for (int w : g[u]) {
        if (w == p || visto[w] || !cabe(w, u, c)) continue;
        visto[w] = true;
        if (dono[w] == 0 || tentar(u, p, dono[w], dono, visto)) {
            dono[w] = c;
            return true;
        }
    }
    return false;
}

// A subárvore de v (em T2) cabe em T1 com v em cima de u, sem usar p?
bool cabe(int u, int p, int v) {
    int& m = memo[u][p][v];
    if (m) return m == 2;
    vector<int> dono(n1 + 1, 0);  // filho de v que ocupa cada vizinho de u
    for (int c : filhos[v]) {
        vector<bool> visto(n1 + 1, false);
        if (!tentar(u, p, c, dono, visto)) {
            m = 1;
            return false;
        }
    }
    m = 2;
    return true;
}

int main() {
    cin >> n1;
    for (int i = 1; i < n1; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cin >> n2;
    vector<vector<int>> t2(n2 + 1);
    for (int i = 1; i < n2; i++) {
        int a, b;
        cin >> a >> b;
        t2[a].push_back(b);
        t2[b].push_back(a);
    }
    vector<int> pai(n2 + 1, 0), ordem = {1};  // enraíza T2 no vértice 1
    for (int i = 0; i < (int)ordem.size(); i++) {
        int v = ordem[i];
        for (int c : t2[v]) {
            if (c == pai[v]) continue;
            pai[c] = v;
            filhos[v].push_back(c);
            ordem.push_back(c);
        }
    }

    bool achou = false;
    for (int u = 1; u <= n1; u++) achou = achou || cabe(u, 0, 1);
    cout << (achou ? "Y" : "N") << '\n';
}

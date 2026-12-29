#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> estado;  // 0 = não visitada, 1 = no caminho atual, 2 = encerrada
vector<int> pai;
int inicio = 0, fim = 0;  // o voo fim -> inicio fecha o ciclo

bool dfs(int u) {
    estado[u] = 1;
    for (int v : adj[u]) {
        if (estado[v] == 1) {  // v está no caminho atual: ciclo
            inicio = v;
            fim = u;
            return true;
        }
        if (estado[v] == 0) {
            pai[v] = u;
            if (dfs(v)) return true;
        }
    }
    estado[u] = 2;  // nada que sai de u leva a um ciclo
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    adj.resize(n + 1);
    estado.assign(n + 1, 0);
    pai.assign(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    for (int s = 1; s <= n; s++) {
        if (estado[s] != 0 || !dfs(s)) continue;
        vector<int> rota = {inicio};
        for (int v = fim; v != inicio; v = pai[v]) rota.push_back(v);
        rota.push_back(inicio);
        reverse(rota.begin(), rota.end());
        cout << rota.size() << '\n';
        for (int v : rota) cout << v << ' ';
        cout << '\n';
        return 0;
    }
    cout << "IMPOSSIBLE\n";
}

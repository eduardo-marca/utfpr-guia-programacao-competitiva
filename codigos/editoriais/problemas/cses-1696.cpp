#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;  // meninas que aceitam dançar com cada menino
vector<int> par;          // menino de cada menina; 0 = sem par
vector<bool> visto;       // meninas já testadas nesta tentativa

// Tenta arrumar um par para o menino a, trocando outros se for preciso.
bool tenta(int a) {
    for (int b : adj[a]) {
        if (visto[b]) continue;
        visto[b] = true;
        if (par[b] == 0 || tenta(par[b])) {
            par[b] = a;
            return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    adj.resize(n + 1);
    while (k--) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    par.assign(m + 1, 0);
    int pares = 0;
    for (int a = 1; a <= n; a++) {
        visto.assign(m + 1, false);
        if (tenta(a)) pares++;
    }
    cout << pares << '\n';
    for (int b = 1; b <= m; b++)
        if (par[b] != 0) cout << par[b] << ' ' << b << '\n';
}

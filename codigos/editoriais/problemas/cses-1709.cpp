#include <bits/stdc++.h>
using namespace std;

int n;
vector<string> g;
vector<int> da_linha, da_coluna;  // par de cada linha e coluna, ou -1
vector<bool> vis_linha, vis_coluna;

bool tenta(int i) {  // procura um par para a linha i
    vis_linha[i] = true;
    for (int j = 0; j < n; j++) {
        if (g[i][j] != 'o' || vis_coluna[j]) continue;
        vis_coluna[j] = true;
        if (da_coluna[j] == -1 || tenta(da_coluna[j])) {
            da_linha[i] = j;
            da_coluna[j] = i;
            return true;
        }
    }
    return false;
}

int main() {
    cin >> n;
    g.resize(n);
    for (string& s : g) cin >> s;
    da_linha.assign(n, -1);
    da_coluna.assign(n, -1);
    for (int i = 0; i < n; i++) {
        vis_linha.assign(n, false);
        vis_coluna.assign(n, false);
        tenta(i);
    }

    // Marca o que é alcançado a partir das linhas sem par.
    vis_linha.assign(n, false);
    vis_coluna.assign(n, false);
    for (int i = 0; i < n; i++) {
        if (da_linha[i] == -1) tenta(i);  // não acha par: só marca
    }
    vector<pair<int, int>> jogadas;
    for (int i = 0; i < n; i++) {
        if (!vis_linha[i]) jogadas.push_back({1, i + 1});
        if (vis_coluna[i]) jogadas.push_back({2, i + 1});
    }
    cout << jogadas.size() << '\n';
    for (auto [tipo, x] : jogadas) cout << tipo << ' ' << x << '\n';
}

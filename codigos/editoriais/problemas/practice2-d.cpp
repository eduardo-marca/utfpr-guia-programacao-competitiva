#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<string> s;
vector<int> par;       // par[c]: casa que divide a peça com c, ou -1
vector<char> visitada;

// Tenta achar um par para a casa c, mudando outros se for preciso.
bool tenta(int c) {
    if (visitada[c]) return false;
    visitada[c] = 1;
    const int dl[] = {0, 0, 1, -1}, dc[] = {1, -1, 0, 0};
    for (int k = 0; k < 4; k++) {
        int l = c / m + dl[k], q = c % m + dc[k];
        if (l < 0 || l >= n || q < 0 || q >= m || s[l][q] == '#') continue;
        int u = l * m + q;
        if (par[u] == -1 || tenta(par[u])) {
            par[u] = c;
            par[c] = u;
            return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    s.resize(n);
    for (auto& linha : s) cin >> linha;
    par.assign(n * m, -1);

    int pecas = 0;
    bool mudou = true;
    while (mudou) {  // repete enquanto uma passada inteira ajudar
        mudou = false;
        visitada.assign(n * m, 0);
        for (int c = 0; c < n * m; c++) {
            int l = c / m, q = c % m;
            if ((l + q) % 2 == 1 || s[l][q] == '#' || par[c] != -1) continue;
            if (tenta(c)) {
                pecas++;
                mudou = true;
            }
        }
    }

    for (int c = 0; c < n * m; c++) {
        int u = par[c];
        if (u == c + 1 && m > 1) {
            s[c / m][c % m] = '>';
            s[u / m][u % m] = '<';
        } else if (u > c) {
            s[c / m][c % m] = 'v';
            s[u / m][u % m] = '^';
        }
    }
    cout << pecas << '\n';
    for (auto& linha : s) cout << linha << '\n';
}

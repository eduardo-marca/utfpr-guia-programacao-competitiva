#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1'000'000'007;
    int n;
    cin >> n;
    vector<string> mapa(n);
    for (string& linha : mapa) cin >> linha;

    // caminhos[l][c]: de quantas maneiras se chega à casa (l, c)
    vector<vector<int>> caminhos(n, vector<int>(n, 0));
    for (int l = 0; l < n; l++)
        for (int c = 0; c < n; c++) {
            if (mapa[l][c] == '*') continue;  // armadilha: continua 0
            if (l == 0 && c == 0) {
                caminhos[l][c] = 1;
                continue;
            }
            int cima = l > 0 ? caminhos[l - 1][c] : 0;
            int esquerda = c > 0 ? caminhos[l][c - 1] : 0;
            caminhos[l][c] = (cima + esquerda) % MOD;
        }
    cout << caminhos[n - 1][n - 1] << '\n';
}

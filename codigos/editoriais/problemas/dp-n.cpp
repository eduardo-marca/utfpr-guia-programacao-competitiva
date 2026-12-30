#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> soma(n + 1, 0);  // somas de prefixos
    for (int i = 0; i < n; i++) {
        cin >> soma[i + 1];
        soma[i + 1] += soma[i];
    }

    // custo[l][r]: menor custo para juntar os slimes de l a r
    vector<vector<long long>> custo(n, vector<long long>(n, 0));
    for (int l = n - 1; l >= 0; l--)
        for (int r = l + 1; r < n; r++) {
            long long melhor = LLONG_MAX;
            for (int m = l; m < r; m++)  // última junção: [l, m] e [m + 1, r]
                melhor = min(melhor, custo[l][m] + custo[m + 1][r]);
            custo[l][r] = melhor + soma[r + 1] - soma[l];
        }
    cout << custo[0][n - 1] << '\n';
}

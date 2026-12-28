#include <bits/stdc++.h>
using namespace std;

const int MAX = 505;
int preta[MAX][MAX], branca[MAX][MAX];

// Quantas pedras há no quadrado de lado k cujo canto inferior direito é (i, j).
int conta(int s[MAX][MAX], int i, int j, int k) {
    return s[i][j] - s[i - k][j] - s[i][j - k] + s[i - k][j - k];
}

int main() {
    int n, p;
    cin >> n >> p;
    for (int i = 0; i < 2 * p; i++) {
        int l, c;
        cin >> l >> c;
        if (i < p) preta[l][c] = 1;  // as P primeiras pedras são pretas
        else branca[l][c] = 1;
    }
    // Transforma cada matriz na sua matriz de prefixos.
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            preta[i][j] += preta[i - 1][j] + preta[i][j - 1] - preta[i - 1][j - 1];
            branca[i][j] += branca[i - 1][j] + branca[i][j - 1] - branca[i - 1][j - 1];
        }

    long long das_pretas = 0, das_brancas = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            for (int k = 1; k <= min(i, j); k++) {
                bool tem_preta = conta(preta, i, j, k) > 0;
                bool tem_branca = conta(branca, i, j, k) > 0;
                if (tem_preta && !tem_branca) das_pretas++;
                if (tem_branca && !tem_preta) das_brancas++;
            }
    cout << das_pretas << ' ' << das_brancas << '\n';
}

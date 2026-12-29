#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long potencia(long long b, long long e) {
    long long r = 1;
    for (; e > 0; e /= 2) {
        if (e % 2) r = r * b % MOD;
        b = b * b % MOD;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<long long>> a(n, vector<long long>(m + 1));
    for (auto& linha : a)
        for (long long& x : linha) cin >> x;

    vector<int> dona(m, -1);  // dona[c] = linha que tem o pivô da coluna c
    int linha = 0;            // próxima linha sem pivô
    for (int c = 0; c < m && linha < n; c++) {
        int p = linha;
        while (p < n && a[p][c] == 0) p++;
        if (p == n) continue;  // sem pivô: a variável c é livre
        swap(a[p], a[linha]);

        // Divide a linha pelo pivô, que passa a valer 1.
        long long inverso = potencia(a[linha][c], MOD - 2);
        for (int j = c; j <= m; j++) a[linha][j] = a[linha][j] * inverso % MOD;

        // Zera a coluna c em todas as outras linhas.
        for (int i = 0; i < n; i++) {
            if (i == linha || a[i][c] == 0) continue;
            long long fator = MOD - a[i][c];
            for (int j = c; j <= m; j++)
                a[i][j] = (a[i][j] + fator * a[linha][j]) % MOD;
        }
        dona[c] = linha++;
    }

    // As linhas que sobraram têm só zeros à esquerda: 0 = b.
    for (int i = linha; i < n; i++)
        if (a[i][m] != 0) {
            cout << -1 << '\n';
            return 0;
        }
    // Variáveis livres valem 0, e cada outra é lida direto da sua linha.
    for (int c = 0; c < m; c++)
        cout << (dona[c] == -1 ? 0 : a[dona[c]][m]) << ' ';
    cout << '\n';
}

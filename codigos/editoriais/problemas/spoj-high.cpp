#include <bits/stdc++.h>
using namespace std;
using ld = long double;

ld determinante(vector<vector<ld>> a) {
    int n = a.size();
    ld det = 1;
    for (int c = 0; c < n; c++) {
        int p = c;  // linha com o maior valor na coluna c
        for (int i = c + 1; i < n; i++)
            if (fabsl(a[i][c]) > fabsl(a[p][c])) p = i;
        if (fabsl(a[p][c]) < 1e-9) return 0;
        if (p != c) {
            swap(a[p], a[c]);
            det = -det;
        }
        det *= a[c][c];
        for (int i = c + 1; i < n; i++) {
            ld fator = a[i][c] / a[c][c];
            for (int j = c; j < n; j++) a[i][j] -= fator * a[c][j];
        }
    }
    return det;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<vector<ld>> lap(n, vector<ld>(n, 0));
        while (m--) {
            int a, b;
            cin >> a >> b;
            a--, b--;
            lap[a][a]++;
            lap[b][b]++;
            lap[a][b]--;
            lap[b][a]--;
        }
        // apaga a última linha e a última coluna
        lap.pop_back();
        for (auto& linha : lap) linha.pop_back();
        cout << llroundl(determinante(lap)) << '\n';
    }
}

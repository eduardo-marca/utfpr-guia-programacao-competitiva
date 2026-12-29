#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<vector<double>> a(n, vector<double>(n));
    for (auto& linha : a)
        for (double& p : linha) cin >> p;

    // prob[mask]: chance de o lago passar pelo conjunto mask de vivos
    vector<double> prob(1 << n, 0.0);
    prob[(1 << n) - 1] = 1.0;
    for (int mask = (1 << n) - 1; mask > 0; mask--) {
        int vivos = __builtin_popcount(mask);
        if (vivos == 1) continue;
        double porPar = prob[mask] / (vivos * (vivos - 1) / 2);
        for (int j = 0; j < n; j++) {  // j morre
            if (!(mask >> j & 1)) continue;
            double morre = 0;
            for (int i = 0; i < n; i++)
                if (mask >> i & 1) morre += a[i][j];  // a[j][j] = 0
            prob[mask ^ (1 << j)] += porPar * morre;
        }
    }
    cout << fixed << setprecision(9);
    for (int i = 0; i < n; i++) cout << prob[1 << i] << " \n"[i == n - 1];
}

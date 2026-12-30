#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    const int NIVEIS = 30;  // 2^30 > 10^9
    // salto[j][v]: aonde se chega a partir de v com 2^j teletransportes
    vector<vector<int>> salto(NIVEIS, vector<int>(n + 1));
    for (int v = 1; v <= n; v++) cin >> salto[0][v];
    for (int j = 1; j < NIVEIS; j++)
        for (int v = 1; v <= n; v++)
            salto[j][v] = salto[j - 1][salto[j - 1][v]];

    while (q--) {
        int x, k;
        cin >> x >> k;
        for (int j = 0; j < NIVEIS; j++)
            if (k >> j & 1) x = salto[j][x];
        cout << x << '\n';
    }
}
